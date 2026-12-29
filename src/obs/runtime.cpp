// SPDX-License-Identifier: GPL-2.0-or-later
#include "runtime.hpp"
#include "storage/catalog.hpp"
#include <plugin-support.h>
#include <algorithm>
#include <cmath>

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
	std::vector<Program> result;
	for (const auto &id : catalog_.availablePrograms())
		if (const auto *program = catalog_.program(id)) result.push_back(*program);
	return result;
}
void Runtime::replaceCatalog(const Catalog &candidate)
{
	CatalogFile::save(path_, candidate); // Validate and commit before publishing in memory.
	std::vector<obs_source_t *> retained;
	{
		std::lock_guard<std::mutex> lock(mutex_);
		catalog_ = candidate;
		error_.clear();
		recognizer_.reset();
		for (auto *source : sources_) {
			source->overlay.clear();
			if (auto *reference = obs_source_get_ref(source->source)) retained.push_back(reference);
		}
	}
	for (auto *source : retained) {
		auto *settings = obs_source_get_settings(source);
		obs_source_update(source, settings);
		obs_data_release(settings);
		obs_source_update_properties(source);
		obs_source_release(source);
	}
}
std::string Runtime::programFor(const std::string &exe) const
{
	for (const auto &program : catalog_.programs)
		if (program.executable == exe) return program.id;
	return {};
}
void Runtime::demand()
{
	if (input_) input_->setActive(std::any_of(sources_.begin(), sources_.end(), [](auto *source) {
		return source->shown && !source->overlay.selected.empty();
	}));
}
void Runtime::updateLocked(SourceState *source, obs_data_t *settings)
{
	source->overlay.selected.clear();
	for (const auto &id : catalog_.availablePrograms())
		if (obs_data_get_bool(settings, ("program." + id).c_str())) source->overlay.selected.insert(id);
	const double seconds = obs_data_has_user_value(settings, "duration_seconds")
		? obs_data_get_double(settings, "duration_seconds")
		: (obs_data_has_user_value(settings, "duration_ms") ? obs_data_get_int(settings, "duration_ms") / 1000.0 : 6.0);
	source->overlay.duration = static_cast<Millis>(std::clamp(std::isfinite(seconds) ? seconds : 6.0, 0.25, 60.0) * 1000);
	source->overlay.clear();
	recognizer_.reset();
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
	for (auto *source : sources_)
		if (source->shown) source->overlay.trigger(catalog_, program, combination, now);
}
void Runtime::key(std::uint16_t keyCode, bool down, const std::string &exe, Millis now)
{
	std::lock_guard<std::mutex> lock(mutex_);
	if (exe != foreground_) return;
	const auto program = programFor(exe);
	if (program.empty()) { recognizer_.reset(); return; }
	for (const auto &combination : recognizer_.input(keyCode, down, now)) dispatch(combination, now);
}
void Runtime::tick(Millis now)
{
	std::lock_guard<std::mutex> lock(mutex_);
	if (auto combination = recognizer_.poll(now)) dispatch(*combination, now);
}
} // namespace keycue
