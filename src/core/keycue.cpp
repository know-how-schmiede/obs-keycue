// SPDX-License-Identifier: GPL-2.0-or-later
#include "keycue.hpp"
#include <algorithm>
#include <sstream>
#include <utility>

namespace keycue {
void Combination::canonicalize()
{
	std::sort(keys.begin(), keys.end());
	keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
	if (modifiers & AltGr)
		modifiers &= ~(Control | Alt);
}

bool Combination::valid() const
{
	if (keys.empty() || keys.size() > 8 || modifiers > 31 ||
	    ((modifiers & AltGr) && (modifiers & (Control | Alt))))
		return false;
	std::uint16_t previous = 0;
	for (auto key : keys) {
		if (key <= previous || key > 254 || Recognizer::modifier(key))
			return false;
		previous = key;
	}
	return true;
}

std::string Combination::id() const
{
	std::ostringstream out;
	out << modifiers;
	for (auto key : keys)
		out << ':' << key;
	return out.str();
}

bool Combination::operator==(const Combination &other) const
{
	return modifiers == other.modifiers && keys == other.keys;
}

const Program *Catalog::program(const std::string &id) const
{
	for (const auto &item : programs)
		if (item.id == id)
			return &item;
	return nullptr;
}

const Entry *Catalog::find(const std::string &id, const Combination &combination) const
{
	for (const auto &entry : entries)
		if (entry.program == id && entry.combination == combination)
			return &entry;
	return nullptr;
}

std::set<std::string> Catalog::availablePrograms() const
{
	std::set<std::string> result;
	for (const auto &entry : entries)
		result.insert(entry.program);
	return result;
}

std::string Catalog::validate() const
{
	if (programs.size() > 500 || entries.size() > 10000)
		return "Katalog ist zu gross (maximal 500 Programme / 10000 Eintraege).";
	std::set<std::string> ids, paths, uniqueEntries;
	for (const auto &p : programs) {
		if (p.id.empty() || p.id.size() > 128 || p.name.empty() || p.name.size() > 256 ||
		    p.executable.empty() || p.executable.size() > 32768)
			return "Ungueltige Programmangabe.";
		if (!ids.insert(p.id).second || !paths.insert(p.executable).second)
			return "Doppelte Programm-ID oder EXE-Zuordnung.";
	}
	for (const auto &e : entries) {
		if (!program(e.program) || !e.combination.valid() || e.note.size() > 2048)
			return "Ungueltiger Katalogeintrag oder fehlende Programmzuordnung.";
		// Length-prefix prevents ambiguous program/combination concatenation.
		const auto unique = std::to_string(e.program.size()) + ':' + e.program + e.combination.id();
		if (!uniqueEntries.insert(unique).second)
			return "Doppelte Kombination innerhalb eines Programms.";
	}
	return {};
}

unsigned Recognizer::modifier(std::uint16_t key)
{
	switch (key) {
	case 0x10: case 0xa0: case 0xa1: return Shift;
	case 0x11: case 0xa2: case 0xa3: return Control;
	case 0x12: case 0xa4: return Alt;
	case 0xa5: return AltGr;
	case 0x5b: case 0x5c: return Super;
	default: return 0;
	}
}

unsigned Recognizer::modifiers() const
{
	unsigned result = 0;
	for (auto key : held_)
		result |= modifier(key);
	if (result & AltGr)
		result &= ~(Control | Alt);
	return result;
}

void Recognizer::reset()
{
	held_.clear();
	pending_ = {};
	deadline_.reset();
}

std::optional<Combination> Recognizer::poll(Millis now)
{
	if (!deadline_ || now < *deadline_)
		return std::nullopt;
	deadline_.reset();
	auto result = pending_;
	pending_ = {};
	return result.valid() ? std::optional<Combination>(result) : std::nullopt;
}

std::vector<Combination> Recognizer::input(std::uint16_t key, bool down, Millis now)
{
	std::vector<Combination> output;
	if (auto ready = poll(now))
		output.push_back(*ready);
	if (!down) {
		held_.erase(key);
		return output;
	}
	if (!held_.insert(key).second)
		return output; // Autorepeat.
	if (modifier(key)) {
		if (deadline_) {
			pending_.modifiers |= modifiers();
			pending_.canonicalize();
		}
		return output;
	}
	std::vector<std::uint16_t> normals;
	for (auto held : held_)
		if (!modifier(held))
			normals.push_back(held);
	if (deadline_ && normals.size() == 1) {
		// Sequential taps are separate shortcuts, even inside the recognition window.
		if (pending_.valid())
			output.push_back(pending_);
		deadline_.reset();
	}
	if (!deadline_) {
		pending_ = {modifiers(), normals};
		deadline_ = now + window_;
	} else {
		pending_.keys.insert(pending_.keys.end(), normals.begin(), normals.end());
		pending_.modifiers |= modifiers();
		pending_.canonicalize();
	}
	return output;
}

void Overlay::focus(const std::string &program)
{
	if (foreground_ != program) {
		foreground_ = program;
		clear();
	}
}

void Overlay::clear() { message_.reset(); }

bool Overlay::trigger(const Catalog &catalog, const std::string &program,
		      const Combination &combination, Millis now)
{
	focus(program);
	if (program.empty() || !selected.count(program))
		return false;
	const auto *entry = catalog.find(program, combination);
	if (!entry || !entry->enabled)
		return false;
	message_ = Message{combination, entry->note, program, now + duration};
	return true;
}

std::optional<Message> Overlay::message(Millis now)
{
	if (message_ && now >= message_->expires)
		clear();
	return message_;
}

void Learning::start(std::string program)
{
	program_ = std::move(program);
	counts_.clear();
}

void Learning::observe(const std::string &program, const Combination &combination)
{
	if (!active() || program != program_ || !combination.valid())
		return;
	auto &item = counts_[combination.id()];
	item.first = combination;
	++item.second;
}

Catalog Learning::merged(const Catalog &original) const
{
	Catalog result = original;
	if (active() && original.program(program_))
		for (const auto &[id, item] : counts_)
			if (!result.find(program_, item.first))
				result.entries.push_back({program_, item.first, {}, false});
	return result;
}

void Learning::cancel()
{
	program_.clear();
	counts_.clear();
}
} // namespace keycue
