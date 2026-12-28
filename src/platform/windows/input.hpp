// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include "core/keycue.hpp"
#include <atomic>
#include <functional>
#include <string>
#include <thread>

namespace keycue::windows {
Millis now();
std::string normalizedPath(const std::wstring &path);
std::string foregroundExecutable();

// No events or text are persisted. Callbacks run on the adapter thread.
class Input {
public:
	using Event = std::function<void(std::uint16_t, bool, const std::string &, Millis)>;
	using Focus = std::function<void(const std::string &)>;
	using Status = std::function<void(const std::string &)>;
	Input(Event event, Focus focus, Status status);
	~Input();
	Input(const Input &) = delete;
	Input &operator=(const Input &) = delete;
	void setActive(bool active) { active_.store(active); }
	void emitKey(std::uint16_t key, bool down);
	void checkFocus();
	bool active() const { return active_.load(); }

private:
	void run();
	Event event_;
	Focus focus_;
	Status status_;
	std::atomic<bool> active_{false};
	std::atomic<unsigned long> threadId_{0};
	std::thread thread_;
	std::string foreground_;
	bool wasActive_ = false;
	bool suppressUntilRelease_ = false;
};
} // namespace keycue::windows
