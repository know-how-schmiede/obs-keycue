// SPDX-License-Identifier: GPL-2.0-or-later
#include <obs-module.h>
#include "runtime.hpp"
#include "platform/windows/names.hpp"
#include <QImage>
#include <QPainter>
#include <plugin-support.h>

namespace keycue {
namespace {
struct Source : SourceState {
	gs_texture_t *texture = nullptr;
	std::string rendered;
};
void *create(obs_data_t *settings, obs_source_t *owner)
{
	auto *source = new Source;
	source->source = owner;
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
	obs_properties_add_text(properties, "help", "Einträge im gemeinsamen KeyCue-Katalog verwalten. Programme hier ausdrücklich auswählen.", OBS_TEXT_INFO);
	auto *programs = obs_properties_create();
	const auto available = runtime->availablePrograms();
	for (const auto &program : available)
		obs_properties_add_bool(programs, ("program." + program.id).c_str(), program.name.c_str());
	if (available.empty())
		obs_properties_add_text(programs, "empty", "Noch keine Katalogeinträge vorhanden.", OBS_TEXT_INFO);
	obs_properties_add_group(properties, "programs", "Programme", OBS_GROUP_NORMAL, programs);
	obs_properties_add_float(properties, "duration_seconds", "Einblenddauer (Sekunden)", 0.25, 60.0, 0.25);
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
	const auto identity = message->program + ':' + message->combination.id() + ':' + message->note + labels.join('|').toStdString();
	if (!source->texture || source->rendered != identity) {
		QImage image(960, 160, QImage::Format_RGBA8888);
		image.fill(Qt::transparent);
		QPainter painter(&image);
		painter.setRenderHint(QPainter::Antialiasing);
		painter.setPen(Qt::NoPen);
		painter.setBrush(QColor(18, 24, 35, 224));
		painter.drawRoundedRect(QRectF(0, 0, 960, 160), 18, 18);
		int pointSize = 18;
		for (;;) {
			painter.setFont(QFont("Segoe UI", pointSize, QFont::DemiBold));
			int total = 0;
			for (const auto &label : labels) total += painter.fontMetrics().horizontalAdvance(label) + 42;
			if (total <= 920 || pointSize <= 9) break;
			--pointSize;
		}
		int x = 20;
		for (const auto &label : labels) {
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
	if (source->texture) obs_source_draw(source->texture, 0, 0, 960, 160, false);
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
	info.update = [](void *data, obs_data_t *settings) { runtime->update(static_cast<Source *>(data), settings); };
	info.get_defaults = [](obs_data_t *settings) { obs_data_set_default_double(settings, "duration_seconds", 6.0); };
	info.get_properties = properties;
	info.show = [](void *data) { runtime->visible(static_cast<Source *>(data), true); };
	info.hide = [](void *data) { runtime->visible(static_cast<Source *>(data), false); };
	info.get_width = [](void *) -> uint32_t { return 960; };
	info.get_height = [](void *) -> uint32_t { return 160; };
	info.video_render = render;
	obs_register_source(&info);
}
} // namespace keycue
