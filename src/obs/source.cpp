// SPDX-License-Identifier: GPL-2.0-or-later
#include <obs-module.h>
#include "runtime.hpp"
#include "platform/windows/names.hpp"
#include "ui/overlay-renderer.hpp"
#include "ui/branding.hpp"
#include <algorithm>
#include <atomic>
#include <plugin-support.h>

namespace keycue {
namespace {
struct Source : SourceState {
	gs_texture_t *texture = nullptr;
	std::string rendered;
	std::mutex styleMutex;
	OverlayStyle style;
	std::atomic<uint32_t> width{960}, height{160};
};
HorizontalAlignment alignment(obs_data_t *settings, const char *name)
{
	const std::string value = obs_data_get_string(settings, name);
	if (value == "center") return HorizontalAlignment::Center;
	if (value == "right") return HorizontalAlignment::Right;
	return HorizontalAlignment::Left;
}
void configure(Source *source, obs_data_t *settings)
{
	auto integer = [&](const char *name, int fallback, int minimum, int maximum) {
		return obs_data_has_user_value(settings, name)
			? static_cast<int>(std::clamp<long long>(obs_data_get_int(settings, name), minimum, maximum)) : fallback;
	};
	OverlayStyle style;
	style.width = integer("canvas_width", 960, 240, 3840);
	style.height = integer("canvas_height", 160, 100, 2160);
	style.paddingX = integer("padding_x", 20, 0, 120);
	style.paddingY = integer("padding_y", 18, 0, 120);
	style.fitBackground = obs_data_get_bool(settings, "fit_background");
	style.keys = alignment(settings, "keys_alignment");
	style.description = alignment(settings, "description_alignment");
	style.box = alignment(settings, "box_alignment");
	std::lock_guard<std::mutex> lock(source->styleMutex);
	source->style = style;
	source->width.store(static_cast<uint32_t>(style.width)); source->height.store(static_cast<uint32_t>(style.height));
}
void *create(obs_data_t *settings, obs_source_t *owner)
{
	auto *source = new Source;
	source->source = owner;
	configure(source, settings);
	runtime->add(source, settings);
	return source;
}
void destroy(void *data)
{
	auto *source = static_cast<Source *>(data);
	runtime->remove(source);
	obs_enter_graphics();
	gs_texture_destroy(source->texture);
	obs_leave_graphics();
	delete source;
}
obs_properties_t *properties(void *)
{
	auto *properties = obs_properties_create();
	obs_properties_add_text(properties, "keycue_brand", brandInfoHtml().toUtf8().constData(), OBS_TEXT_INFO);
	obs_properties_add_text(properties, "help", "Einträge im gemeinsamen KeyCue-Katalog verwalten. Programme hier ausdrücklich auswählen.", OBS_TEXT_INFO);
	auto *programs = obs_properties_create();
	const auto available = runtime->availablePrograms();
	for (const auto &program : available)
		obs_properties_add_bool(programs, ("program." + program.id).c_str(), program.name.c_str());
	if (available.empty())
		obs_properties_add_text(programs, "empty", "Noch keine Katalogeinträge vorhanden.", OBS_TEXT_INFO);
	obs_properties_add_group(properties, "programs", "Programme", OBS_GROUP_NORMAL, programs);
	obs_properties_add_float(properties, "duration_seconds", "Einblenddauer (Sekunden)", 0.25, 60.0, 0.25);
	auto *appearance = obs_properties_create();
	obs_properties_add_int(appearance, "canvas_width", "Quellfläche: Breite (Pixel)", 240, 3840, 10);
	obs_properties_add_int(appearance, "canvas_height", "Quellfläche: Höhe (Pixel)", 100, 2160, 10);
	auto addAlignment = [&](const char *name, const char *label) {
		auto *property = obs_properties_add_list(appearance, name, label, OBS_COMBO_TYPE_LIST, OBS_COMBO_FORMAT_STRING);
		obs_property_list_add_string(property, "Links", "left");
		obs_property_list_add_string(property, "Zentriert", "center");
		obs_property_list_add_string(property, "Rechts", "right");
	};
	addAlignment("keys_alignment", "Tasten ausrichten");
	addAlignment("description_alignment", "Beschreibung ausrichten");
	obs_properties_add_bool(appearance, "fit_background", "Hintergrund an Inhalt anpassen");
	addAlignment("box_alignment", "Kompakten Kasten in der Quellfläche ausrichten");
	obs_properties_add_int_slider(appearance, "padding_x", "Innenrand horizontal (Pixel)", 0, 120, 1);
	obs_properties_add_int_slider(appearance, "padding_y", "Innenrand vertikal (Pixel)", 0, 120, 1);
	obs_properties_add_text(appearance, "layout_help", "Bei kompaktem Hintergrund bleiben freie Bereiche transparent. Die Quellfläche bleibt als stabiler Platzierungsbereich erhalten. Lange Beschreibungen werden an deren Breite gekürzt.", OBS_TEXT_INFO);
	obs_properties_add_group(properties, "appearance", "Darstellung", OBS_GROUP_NORMAL, appearance);
#ifdef KEYCUE_TEST_DIAGNOSTICS
	// Local test build only. Queue actions on the same thread used by the dock.
	for (const auto *name : {"test_learn", "test_accept", "test_discard", "test_preview"})
		obs_properties_add_button2(properties, name, name, [](obs_properties_t *, obs_property_t *property, void *) {
			const std::string action = obs_property_name(property);
			auto *copy = new std::string(action);
			obs_queue_task(OBS_TASK_UI, [](void *data) {
				std::unique_ptr<std::string> name(static_cast<std::string *>(data));
				try {
					if (*name == "test_learn") {
						const auto catalog = runtime->catalog();
						if (catalog.programs.empty()) throw std::runtime_error("Kein Testprogramm.");
						runtime->beginLearning(catalog.programs.front());
					} else if (*name == "test_accept") runtime->finishLearning(true);
					else if (*name == "test_discard") runtime->finishLearning(false);
					else {
						const auto catalog = runtime->catalog();
						if (!catalog.entries.empty()) runtime->preview(catalog.entries.front());
					}
				} catch (const std::exception &) { obs_log(LOG_WARNING, "Lokale Testaktion fehlgeschlagen."); }
			}, copy, false);
			return true;
		}, nullptr);
	auto *state = obs_properties_add_list(properties, "test_state", "Teststatus", OBS_COMBO_TYPE_LIST, OBS_COMBO_FORMAT_STRING);
	const auto view = runtime->view();
	obs_property_list_add_string(state, view.learning ? "learning" : "idle", view.learning ? "learning" : "idle");
	for (const auto &[id, count] : view.counts)
		obs_property_list_add_string(state, (id + ":" + std::to_string(count)).c_str(), std::to_string(count).c_str());
#endif
	return properties;
}
void render(void *data, gs_effect_t *)
{
	auto *source = static_cast<Source *>(data);
	const auto message = runtime->message(source);
	if (!message) { source->rendered.clear(); return; }
	const auto labels = windows::keyNames(message->combination);
	OverlayStyle style;
	{ std::lock_guard<std::mutex> lock(source->styleMutex); style = source->style; }
	const auto identity = message->program + ':' + message->combination.id() + ':' + message->note + labels.join('|').toStdString() + style.identity().toStdString();
	if (!source->texture || source->rendered != identity) {
		const auto image = renderOverlay(labels, QString::fromUtf8(message->note.c_str()), style);
		if (image.isNull()) return;
		gs_texture_destroy(source->texture);
		const uint8_t *pixels = image.constBits();
		source->texture = gs_texture_create(static_cast<uint32_t>(image.width()), static_cast<uint32_t>(image.height()), GS_RGBA, 1, &pixels, 0);
		source->rendered = identity;
	}
	if (source->texture) obs_source_draw(source->texture, 0, 0, 0, 0, false);
}
} // namespace

void registerSource()
{
	obs_source_info info{};
	info.id = "keycue_overlay";
	info.type = OBS_SOURCE_TYPE_INPUT;
	info.output_flags = OBS_SOURCE_VIDEO | OBS_SOURCE_SRGB;
	info.get_name = [](void *) { return "Tastenkürzel-Overlay (KeyCue)"; };
	info.create = create;
	info.destroy = destroy;
	info.update = [](void *data, obs_data_t *settings) { auto *source = static_cast<Source *>(data); configure(source, settings); runtime->update(source, settings); };
	info.get_defaults = [](obs_data_t *settings) {
		obs_data_set_default_double(settings, "duration_seconds", 6.0);
		obs_data_set_default_int(settings, "canvas_width", 960); obs_data_set_default_int(settings, "canvas_height", 160);
		obs_data_set_default_int(settings, "padding_x", 20); obs_data_set_default_int(settings, "padding_y", 18);
		obs_data_set_default_bool(settings, "fit_background", false);
		for (const auto *name : {"keys_alignment", "description_alignment", "box_alignment"}) obs_data_set_default_string(settings, name, "left");
	};
	info.get_properties = properties;
	info.show = [](void *data) { runtime->visible(static_cast<Source *>(data), true); };
	info.hide = [](void *data) { runtime->visible(static_cast<Source *>(data), false); };
	info.get_width = [](void *data) -> uint32_t { return static_cast<Source *>(data)->width.load(); };
	info.get_height = [](void *data) -> uint32_t { return static_cast<Source *>(data)->height.load(); };
	info.video_render = render;
	obs_register_source(&info);
}
} // namespace keycue
