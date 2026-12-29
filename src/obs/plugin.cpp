// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright (C) 2026 Rene Triebenstein
// Windows feasibility source. The shared catalog and dock are subsequent milestones.
#include <obs-module.h>
#include <plugin-support.h>
#include "core/keycue.hpp"
#include "platform/windows/input.hpp"
#include <QImage>
#include <QPainter>
#include <QString>
#include <algorithm>
#include <memory>
#include <mutex>
#include <sstream>
#include <vector>

OBS_DECLARE_MODULE()
OBS_MODULE_USE_DEFAULT_LOCALE("obs-keycue", "de-DE")
OBS_MODULE_AUTHOR("Rene Triebenstein")
MODULE_EXPORT const char *obs_module_name(void) { return "KeyCue OBS"; }
MODULE_EXPORT const char *obs_module_description(void) { return "Anwendungsbezogenes Tastenkürzel-Overlay"; }

namespace {
std::mutex stateMutex;
keycue::Recognizer recognizer;
std::string foreground;
std::unique_ptr<keycue::windows::Input> adapter;
std::uint64_t eligibleEvents = 0;
std::uint64_t recognized = 0;
std::uint64_t matches = 0;

struct Source {
	obs_source_t *source = nullptr;
	keycue::Catalog catalog;
	keycue::Overlay overlay;
	bool shown = false;
	gs_texture_t *texture = nullptr;
	std::string rendered;
};
std::vector<Source *> sources;

std::string programFor(const Source &source, const std::string &exe)
{
	for (const auto &program : source.catalog.programs)
		if (program.executable == exe)
			return program.id;
	return {};
}

void updateDemand()
{
	if (adapter)
		adapter->setActive(std::any_of(sources.begin(), sources.end(), [](const Source *s) {
			return s->shown && !s->overlay.selected.empty();
		}));
}

void trigger(const keycue::Combination &combination, keycue::Millis now)
{
	++recognized;
	for (auto *source : sources)
		if (source->shown)
			if (source->overlay.trigger(source->catalog, programFor(*source, foreground), combination, now))
				++matches;
}

void focusChanged(const std::string &exe)
{
	std::lock_guard<std::mutex> lock(stateMutex);
	foreground = exe;
	recognizer.reset();
	for (auto *source : sources)
		source->overlay.clear();
}

void keyEvent(std::uint16_t key, bool down, const std::string &exe, keycue::Millis now)
{
	std::lock_guard<std::mutex> lock(stateMutex);
	if (exe != foreground)
		return;
	const bool eligible = std::any_of(sources.begin(), sources.end(), [&](const Source *s) {
		return s->shown && !programFor(*s, exe).empty();
	});
	if (!eligible) {
		recognizer.reset();
		return;
	}
	++eligibleEvents;
	for (const auto &combination : recognizer.input(key, down, now))
		trigger(combination, now);
}

void update(void *data, obs_data_t *settings)
{
	auto *source = static_cast<Source *>(data);
	std::lock_guard<std::mutex> lock(stateMutex);
	source->catalog = {};
	source->overlay.selected.clear();
	for (const auto &id : {"program_a", "program_b"}) {
		const auto path = QString::fromUtf8(obs_data_get_string(settings, id));
		if (path.isEmpty())
			continue;
		const auto executable = keycue::windows::normalizedPath(path.toStdWString());
		source->catalog.programs.push_back({id, id, executable});
		const auto noteKey = std::string(id) + "_note";
		source->catalog.entries.push_back({id, {keycue::Control | keycue::Shift, {0x77}},
					  obs_data_get_string(settings, noteKey.c_str()), true});
		source->overlay.selected.insert(id);
	}
	if (!source->catalog.validate().empty()) {
		source->catalog = {};
		source->overlay.selected.clear();
	}
	source->overlay.duration = std::clamp<keycue::Millis>(obs_data_get_int(settings, "duration_ms"), 250, 60000);
	source->overlay.clear();
	recognizer.reset();
	updateDemand();
}

void *create(obs_data_t *settings, obs_source_t *source)
{
	auto *state = new Source;
	state->source = source;
	{
		std::lock_guard<std::mutex> lock(stateMutex);
		sources.push_back(state);
	}
	update(state, settings);
	return state;
}

void destroy(void *data)
{
	auto *source = static_cast<Source *>(data);
	{
		std::lock_guard<std::mutex> lock(stateMutex);
		sources.erase(std::remove(sources.begin(), sources.end(), source), sources.end());
		updateDemand();
	}
	obs_enter_graphics();
	gs_texture_destroy(source->texture);
	obs_leave_graphics();
	delete source;
}

void show(void *data)
{
	std::lock_guard<std::mutex> lock(stateMutex);
	static_cast<Source *>(data)->shown = true;
	updateDemand();
}

void hide(void *data)
{
	std::lock_guard<std::mutex> lock(stateMutex);
	auto *source = static_cast<Source *>(data);
	source->shown = false;
	source->overlay.clear();
	updateDemand();
}

void defaults(obs_data_t *settings)
{
	obs_data_set_default_int(settings, "duration_ms", 6000);
	obs_data_set_default_string(settings, "program_a_note", "Testprogramm A");
	obs_data_set_default_string(settings, "program_b_note", "Testprogramm B");
}

obs_properties_t *properties(void *data)
{
	auto *properties = obs_properties_create();
	obs_properties_add_text(properties, "help", "Machbarkeitsstand: Testkürzel Strg + Umschalt + F8", OBS_TEXT_INFO);
	obs_properties_add_path(properties, "program_a", "Programm A (EXE)", OBS_PATH_FILE, "Programme (*.exe)", nullptr);
	obs_properties_add_text(properties, "program_a_note", "Bemerkung A", OBS_TEXT_DEFAULT);
	obs_properties_add_path(properties, "program_b", "Programm B (EXE)", OBS_PATH_FILE, "Programme (*.exe)", nullptr);
	obs_properties_add_text(properties, "program_b_note", "Bemerkung B", OBS_TEXT_DEFAULT);
	obs_properties_add_int(properties, "duration_ms", "Einblenddauer (Millisekunden)", 250, 60000, 250);
#ifdef KEYCUE_TEST_DIAGNOSTICS
	{
		std::lock_guard<std::mutex> lock(stateMutex);
		auto *source = static_cast<Source *>(data);
		std::ostringstream status;
		status << "active=" << (adapter && adapter->active()) << "; seen=" << (adapter ? adapter->eventsSeen() : 0)
		       << "; suppressed=" << (adapter && adapter->suppressed()) << "; eligible=" << eligibleEvents
		       << "; recognized=" << recognized << "; matches=" << matches
		       << "; shown=" << (source && source->shown)
		       << "; focusMatch=" << (source && !programFor(*source, foreground).empty());
		auto *list = obs_properties_add_list(properties, "debug_status", "Diagnose (Testlauf)", OBS_COMBO_TYPE_LIST, OBS_COMBO_FORMAT_STRING);
		obs_property_list_add_string(list, status.str().c_str(), "status");
	}
#else
	(void)data;
#endif
	return properties;
}

void render(void *data, gs_effect_t *)
{
	auto *source = static_cast<Source *>(data);
	std::optional<keycue::Message> message;
	{
		std::lock_guard<std::mutex> lock(stateMutex);
		const auto now = keycue::windows::now();
		if (auto ready = recognizer.poll(now))
			trigger(*ready, now);
		message = source->overlay.message(now);
	}
	if (!message) {
		source->rendered.clear();
		return;
	}
	const auto identity = message->program + ':' + message->combination.id() + ':' + message->note;
	if (!source->texture || source->rendered != identity) {
		QImage image(960, 160, QImage::Format_RGBA8888);
		image.fill(Qt::transparent);
		QPainter painter(&image);
		painter.setRenderHint(QPainter::Antialiasing);
		painter.setPen(Qt::NoPen);
		painter.setBrush(QColor(18, 24, 35, 224));
		painter.drawRoundedRect(QRectF(0, 0, 960, 160), 18, 18);
		painter.setFont(QFont("Segoe UI", 18, QFont::DemiBold));
		int x = 20;
		for (const auto *label : {"Strg", "Umschalt", "F8"}) {
			const int width = painter.fontMetrics().horizontalAdvance(label) + 32;
			painter.setBrush(QColor(236, 241, 248));
			painter.setPen(Qt::NoPen);
			painter.drawRoundedRect(QRectF(x, 18, width, 54), 8, 8);
			painter.setPen(QColor(16, 24, 40));
			painter.drawText(QRect(x, 18, width, 54), Qt::AlignCenter, label);
			x += width + 10;
		}
		painter.setPen(Qt::white);
		painter.setFont(QFont("Segoe UI", 17));
		painter.drawText(QRect(20, 84, 920, 60), Qt::AlignVCenter | Qt::TextSingleLine,
				painter.fontMetrics().elidedText(QString::fromUtf8(message->note.c_str()), Qt::ElideRight, 920));
		painter.end();
		gs_texture_destroy(source->texture);
		const uint8_t *pixels = image.constBits();
		source->texture = gs_texture_create(960, 160, GS_RGBA, 1, &pixels, 0);
		source->rendered = identity;
	}
	if (source->texture)
		obs_source_draw(source->texture, 0, 0, 960, 160, false);
}
} // namespace

bool obs_module_load(void)
{
	obs_source_info info{};
	info.id = "keycue_overlay";
	info.type = OBS_SOURCE_TYPE_INPUT;
	// obs_source_draw uses OBS's active default effect; CUSTOM_DRAW would disable it.
	info.output_flags = OBS_SOURCE_VIDEO | OBS_SOURCE_SRGB;
	info.get_name = [](void *) { return "Tastenkürzel-Overlay (KeyCue)"; };
	info.create = create;
	info.destroy = destroy;
	info.update = update;
	info.get_defaults = defaults;
	info.get_properties = properties;
	info.show = show;
	info.hide = hide;
	info.get_width = [](void *) -> uint32_t { return 960; };
	info.get_height = [](void *) -> uint32_t { return 160; };
	info.video_render = render;
	obs_register_source(&info);
	adapter = std::make_unique<keycue::windows::Input>(keyEvent, focusChanged,
		[](const std::string &status) { obs_log(LOG_INFO, "%s", status.c_str()); });
	obs_log(LOG_INFO, "Machbarkeitsquelle registriert (Version %s)", PLUGIN_VERSION);
	return true;
}

void obs_module_unload(void)
{
	adapter.reset(); // Join the native message thread before unloading code.
	obs_log(LOG_INFO, "Eingabeadapter beendet");
}
