// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright (C) 2026 Rene Triebenstein
#include <obs-module.h>
#include <plugin-support.h>
#include "runtime.hpp"

OBS_DECLARE_MODULE()
OBS_MODULE_USE_DEFAULT_LOCALE("obs-keycue", "de-DE")
OBS_MODULE_AUTHOR("Rene Triebenstein")
MODULE_EXPORT const char *obs_module_name(void) { return "KeyCue OBS"; }
MODULE_EXPORT const char *obs_module_description(void) { return "Anwendungsbezogenes Tastenkürzel-Overlay"; }

bool obs_module_load(void)
{
	char *path = obs_module_config_path("catalog.json");
	if (!path) { obs_log(LOG_ERROR, "Plugin-Konfigurationspfad nicht verfuegbar"); return false; }
	keycue::runtime = std::make_unique<keycue::Runtime>(QString::fromUtf8(path));
	bfree(path);
	keycue::runtime->startInput();
	keycue::registerSource();
	if (!keycue::runtime->error().isEmpty())
		obs_log(LOG_WARNING, "Katalog konnte nicht geladen werden; vorhandene Datei bleibt unveraendert.");
	obs_log(LOG_INFO, "Quelle registriert (Version %s)", PLUGIN_VERSION);
	return true;
}

void obs_module_unload(void)
{
	if (keycue::runtime) keycue::runtime->stopInput();
	obs_log(LOG_INFO, "Eingabeadapter beendet");
}
