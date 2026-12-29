// SPDX-License-Identifier: GPL-2.0-or-later
#include "runtime.hpp"
#include "storage/catalog.hpp"
#include <plugin-support.h>
#include <algorithm>
#include <cmath>
#include <QFile>
#include <QUuid>

namespace keycue {
std::unique_ptr<Runtime> runtime;
Runtime::Runtime(QString path) : path_(std::move(path))
{
	try { catalog_ = CatalogFile::load(path_); }
	catch (const std::exception &exception) { error_ = QString::fromUtf8(exception.what()); }
}
Runtime::~Runtime() { stopInput(); }
void Runtime::startInput()
{
	input_ = std::make_unique<windows::Input>(
		[this](auto keyCode, auto down, const auto &exe, auto time) { key(keyCode, down, exe, time); },
		[this](const auto &exe) { focus(exe); },
		[](const auto &status) { obs_log(LOG_INFO, "%s", status.c_str()); }, false,
		[this](auto time) { tick(time); });
}
void Runtime::stopInput()
{
	std::unique_ptr<windows::Input> stopped;
	{
		std::lock_guard<std::mutex> lock(mutex_);
		stopped = std::move(input_);
		if (stopped) stopped->setActive(false);
	}
	stopped.reset(); // Join outside the state mutex: a callback may be finishing.
}
Catalog Runtime::catalog() const { std::lock_guard<std::mutex> lock(mutex_); return catalog_; }
QString Runtime::error() const { std::lock_guard<std::mutex> lock(mutex_); return error_; }
std::vector<Program> Runtime::availablePrograms() const
{
	std::lock_guard<std::mutex> lock(mutex_);
	const auto effective = effectiveCatalog();
	std::vector<Program> result;
	for (const auto &id : effective.availablePrograms())
		if (const auto *program = effective.program(id)) result.push_back(*program);
	return result;
}
void Runtime::replaceCatalog(const Catalog &candidate)
{
	{
		std::lock_guard<std::mutex> lock(mutex_);
		if (learning_.active()) throw std::runtime_error("Bitte zuerst den Lernlauf beenden oder verwerfen.");
	}
	CatalogFile::serialize(candidate);
	if (!error().isEmpty() && QFile::exists(path_)) {
		const auto backup = path_ + ".invalid-" + QUuid::createUuid().toString(QUuid::WithoutBraces);
		if (!QFile::copy(path_, backup)) throw std::runtime_error("Ungueltige Originaldatei konnte nicht gesichert werden.");
	}
	CatalogFile::save(path_, candidate); // Validate and commit before publishing in memory.
	{
		std::lock_guard<std::mutex> lock(mutex_);
		catalog_ = candidate;
		error_.clear();
		recognizer_.reset();
		++revision_;
		for (auto *source : sources_) source->overlay.clear();
	}
	refreshProperties();
}
void Runtime::refreshProperties()
{
	std::vector<obs_source_t *> retained;
	{
		std::lock_guard<std::mutex> lock(mutex_);
		for (auto *source : sources_)
			if (auto *reference = obs_source_get_ref(source->source)) retained.push_back(reference);
	}
	for (auto *source : retained) {
		auto *settings = obs_source_get_settings(source);
		{
			std::lock_guard<std::mutex> lock(mutex_);
			for (auto *state : sources_) if (state->source == source) updateLocked(state, settings);
		}
		obs_data_release(settings);
		obs_source_update_properties(source);
		obs_source_release(source);
	}
}
std::string Runtime::programFor(const std::string &exe) const
{
	if (pendingProgram_ && pendingProgram_->executable == exe) return pendingProgram_->id;
	for (const auto &program : catalog_.programs)
		if (program.executable == exe) return program.id;
	return {};
}
void Runtime::demand()
{
	if (input_) input_->setActive(std::any_of(sources_.begin(), sources_.end(), [](auto *source) {
		return source->shown && !source->overlay.selected.empty();
	}) || learning_.active());
}
void Runtime::updateLocked(SourceState *source, obs_data_t *settings)
{
	source->overlay.selected.clear();
	for (const auto &id : effectiveCatalog().availablePrograms())
		if (obs_data_get_bool(settings, ("program." + id).c_str())) source->overlay.selected.insert(id);
	const double seconds = obs_data_has_user_value(settings, "duration_seconds")
		? obs_data_get_double(settings, "duration_seconds")
		: (obs_data_has_user_value(settings, "duration_ms") ? obs_data_get_int(settings, "duration_ms") / 1000.0 : 6.0);
	source->overlay.duration = static_cast<Millis>(std::clamp(std::isfinite(seconds) ? seconds : 6.0, 0.25, 60.0) * 1000);
	source->overlay.clear();
	demand();
}
void Runtime::add(SourceState *source, obs_data_t *settings)
{
	std::lock_guard<std::mutex> lock(mutex_);
	sources_.push_back(source);
	updateLocked(source, settings);
}
void Runtime::remove(SourceState *source)
{
	std::lock_guard<std::mutex> lock(mutex_);
	sources_.erase(std::remove(sources_.begin(), sources_.end(), source), sources_.end());
	demand();
}
void Runtime::update(SourceState *source, obs_data_t *settings)
{
	std::lock_guard<std::mutex> lock(mutex_);
	updateLocked(source, settings);
	recognizer_.reset();
	if (input_) input_->resetState();
}
void Runtime::visible(SourceState *source, bool shown)
{
	std::lock_guard<std::mutex> lock(mutex_);
	source->shown = shown;
	if (!shown) source->overlay.clear();
	demand();
}
std::optional<Message> Runtime::message(SourceState *source)
{
	std::lock_guard<std::mutex> lock(mutex_);
	return source->overlay.message(windows::now());
}
void Runtime::focus(const std::string &exe)
{
	std::lock_guard<std::mutex> lock(mutex_);
	foreground_ = exe;
	recognizer_.reset();
	for (auto *source : sources_) source->overlay.clear();
}
void Runtime::dispatch(const Combination &combination, Millis now)
{
	const auto program = programFor(foreground_);
	if (learning_.active()) {
		if (!learningFrozen_ && program == learning_.target()) {
			learning_.observe(program, combination);
			++revision_;
		}
		return;
	}
	for (auto *source : sources_)
		if (source->shown) source->overlay.trigger(catalog_, program, combination, now);
}
void Runtime::key(std::uint16_t keyCode, bool down, const std::string &exe, Millis now)
{
	std::lock_guard<std::mutex> lock(mutex_);
	if (exe != foreground_) return;
	const auto program = programFor(exe);
	if (program.empty() || (learning_.active() && (learningFrozen_ || program != learning_.target()))) { recognizer_.reset(); return; }
	for (const auto &combination : recognizer_.input(keyCode, down, now)) dispatch(combination, now);
}
void Runtime::tick(Millis now)
{
	std::lock_guard<std::mutex> lock(mutex_);
	if (auto combination = recognizer_.poll(now)) dispatch(*combination, now);
}

std::uint64_t Runtime::revision() const { std::lock_guard<std::mutex> lock(mutex_); return revision_; }
Catalog Runtime::effectiveCatalog() const
{
	if (!learning_.active()) return catalog_;
	auto base = catalog_;
	if (pendingProgram_ && !base.program(pendingProgram_->id)) base.programs.push_back(*pendingProgram_);
	return learning_.merged(base);
}
CatalogView Runtime::view() const
{
	std::lock_guard<std::mutex> lock(mutex_);
	CatalogView result;
	result.catalog = effectiveCatalog(); result.learning = learning_.active(); result.target = learning_.target(); result.error = error_;
	if (result.learning) {
		for (const auto &[id, count] : learning_.counts()) result.counts[learning_.target() + '\t' + id] = count.second;
	} else result.counts = lastCounts_;
	return result;
}
void Runtime::beginLearning(const Program &program)
{
	std::lock_guard<std::mutex> lock(mutex_);
	if (learning_.active()) throw std::runtime_error("Ein Lernlauf ist bereits aktiv.");
	if (!error_.isEmpty()) throw std::runtime_error("Bitte zuerst den Katalogfehler beheben.");
	Program target = program;
	if (const auto *existing = catalog_.program(target.id)) target = *existing;
	for (const auto &existing : catalog_.programs)
		if (existing.executable == target.executable) { target = existing; break; }
	auto candidate = catalog_;
	if (!candidate.program(target.id)) candidate.programs.push_back(target);
	CatalogFile::serialize(candidate);
	pendingProgram_ = target;
	learning_.start(target.id); learningFrozen_ = false; lastCounts_.clear(); recognizer_.reset();
	for (auto *source : sources_) source->overlay.clear();
	++revision_;
	if (input_) input_->resetState();
	demand();
}
void Runtime::finishLearning(bool accept)
{
	Catalog candidate;
	std::map<std::string, unsigned> counts;
	{
		std::lock_guard<std::mutex> lock(mutex_);
		if (!learning_.active()) return;
		learningFrozen_ = true;
		candidate = effectiveCatalog();
		for (const auto &[id, count] : learning_.counts()) counts[learning_.target() + '\t' + id] = count.second;
	}
	try { if (accept) CatalogFile::save(path_, candidate); }
	catch (...) { std::lock_guard<std::mutex> lock(mutex_); learningFrozen_ = false; throw; }
	{
		std::lock_guard<std::mutex> lock(mutex_);
		if (accept) { catalog_ = candidate; lastCounts_ = std::move(counts); }
		else lastCounts_.clear();
		learning_.cancel(); pendingProgram_.reset(); learningFrozen_ = false; recognizer_.reset();
		for (auto *source : sources_) source->overlay.clear();
		++revision_;
		if (input_) input_->resetState();
		demand();
	}
	refreshProperties();
}
void Runtime::preview(const Entry &entry)
{
	std::lock_guard<std::mutex> lock(mutex_);
	if (learning_.active()) throw std::runtime_error("Im Lernlauf sind keine Vorschauen erlaubt.");
	const auto *stored = catalog_.find(entry.program, entry.combination);
	if (!stored) throw std::runtime_error("Katalogeintrag nicht mehr vorhanden.");
	auto previewCatalog = catalog_;
	for (auto &item : previewCatalog.entries)
		if (entryIdentity(item) == entryIdentity(entry)) item.enabled = true;
	bool shown = false;
	for (auto *source : sources_) if (source->shown && source->overlay.selected.count(entry.program)) {
		source->overlay.trigger(previewCatalog, entry.program, entry.combination, windows::now()); shown = true;
	}
	if (!shown) throw std::runtime_error("Keine sichtbare Quelle hat dieses Programm ausgewaehlt.");
}
} // namespace keycue
