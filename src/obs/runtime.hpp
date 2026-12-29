// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once
#include "core/keycue.hpp"
#include "platform/windows/input.hpp"
#include <obs.h>
#include <QString>
#include <memory>
#include <mutex>

namespace keycue {
struct SourceState {
	obs_source_t *source = nullptr;
	Overlay overlay;
	bool shown = false;
};

class Runtime {
public:
	explicit Runtime(QString catalogPath);
	~Runtime();
	void startInput();
	void stopInput();
	Catalog catalog() const;
	void replaceCatalog(const Catalog &candidate);
	QString error() const;
	QString catalogPath() const { return path_; }
	std::vector<Program> availablePrograms() const;
	void add(SourceState *source, obs_data_t *settings);
	void remove(SourceState *source);
	void update(SourceState *source, obs_data_t *settings);
	void visible(SourceState *source, bool shown);
	std::optional<Message> message(SourceState *source);

private:
	void demand();
	void key(std::uint16_t key, bool down, const std::string &exe, Millis now);
	void focus(const std::string &exe);
	void tick(Millis now);
	void dispatch(const Combination &combination, Millis now);
	std::string programFor(const std::string &exe) const;
	void updateLocked(SourceState *source, obs_data_t *settings);
	mutable std::mutex mutex_;
	QString path_;
	QString error_;
	Catalog catalog_;
	Recognizer recognizer_;
	std::string foreground_;
	std::vector<SourceState *> sources_;
	std::unique_ptr<windows::Input> input_;
};

extern std::unique_ptr<Runtime> runtime;
void registerSource();
} // namespace keycue
