// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright (C) 2026 Rene Triebenstein
#pragma once

#include <cstdint>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>

namespace keycue {
using Millis = std::int64_t;
enum Modifier : unsigned { Control = 1, Shift = 2, Alt = 4, Super = 8, AltGr = 16 };

struct Combination {
	unsigned modifiers = 0;
	std::vector<std::uint16_t> keys;
	void canonicalize();
	bool valid() const;
	std::string id() const;
	bool operator==(const Combination &other) const;
};

struct Program {
	std::string id;
	std::string name;
	std::string executable;
};

struct Entry {
	std::string program;
	Combination combination;
	std::string note;
	bool enabled = false;
};

struct Catalog {
	std::vector<Program> programs;
	std::vector<Entry> entries;
	std::string validate() const;
	const Program *program(const std::string &id) const;
	const Entry *find(const std::string &program, const Combination &combination) const;
	std::set<std::string> availablePrograms() const;
};

// Monotonic millisecond timestamps are provided by the caller, allowing deterministic tests.
class Recognizer {
public:
	explicit Recognizer(Millis window = 50) : window_(window) {}
	std::vector<Combination> input(std::uint16_t key, bool down, Millis now);
	std::optional<Combination> poll(Millis now);
	void reset();
	static unsigned modifier(std::uint16_t key);

private:
	Millis window_;
	std::set<std::uint16_t> held_;
	Combination pending_;
	std::optional<Millis> deadline_;
	unsigned modifiers() const;
};

struct Message {
	Combination combination;
	std::string note;
	std::string program;
	Millis expires = 0;
};

class Overlay {
public:
	std::set<std::string> selected;
	Millis duration = 6000;
	void focus(const std::string &program);
	bool trigger(const Catalog &catalog, const std::string &program,
		     const Combination &combination, Millis now);
	std::optional<Message> message(Millis now);
	void clear();

private:
	std::string foreground_;
	std::optional<Message> message_;
};

class Learning {
public:
	void start(std::string program);
	void observe(const std::string &program, const Combination &combination);
	Catalog merged(const Catalog &original) const;
	void cancel();
	bool active() const { return !program_.empty(); }
	const std::string &target() const { return program_; }
	const std::map<std::string, std::pair<Combination, unsigned>> &counts() const { return counts_; }

private:
	std::string program_;
	std::map<std::string, std::pair<Combination, unsigned>> counts_;
};
} // namespace keycue
