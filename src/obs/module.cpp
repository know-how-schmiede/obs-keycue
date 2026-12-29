// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright (C) 2026 Rene Triebenstein
#include <obs-module.h>
#include <plugin-support.h>
#include "runtime.hpp"
#include "ui/window-picker.hpp"
#include "ui/branding.hpp"
#include <obs-frontend-api.h>
#include <QFileDialog>
#include <QPointer>
#include <QDockWidget>
#include <QAction>

namespace {
QPointer<keycue::CatalogDock> dock;
void frontendEvent(obs_frontend_event event, void *)
{
	if (event != OBS_FRONTEND_EVENT_EXIT) return;
	if (dock) dock->shutdown();
	obs_frontend_remove_event_callback(frontendEvent, nullptr);
}
void createDock(void *)
{
	if (dock || !keycue::runtime) return;
	using namespace keycue;
	CatalogActions actions;
	actions.revision = [] { return runtime->revision(); };
	actions.view = [] { return runtime->view(); };
	actions.save = [](const Catalog &catalog) { runtime->replaceCatalog(catalog); };
	actions.startLearning = [](const Program &program) { runtime->beginLearning(program); };
	actions.finishLearning = [](bool accept) { runtime->finishLearning(accept); };
	actions.preview = [](const Entry &entry) { runtime->preview(entry); };
	actions.refreshSources = [] { runtime->refreshProperties(); };
	actions.chooseWindow = chooseOpenWindow;
	actions.chooseImport = [](QWidget *parent) { return QFileDialog::getOpenFileName(parent, "KeyCue-Katalog importieren", {}, "JSON (*.json)"); };
	actions.chooseExport = [](QWidget *parent) { return QFileDialog::getSaveFileName(parent, "KeyCue-Katalog exportieren", "keycue-katalog.json", "JSON (*.json)"); };
	dock = new CatalogDock(std::move(actions), PLUGIN_VERSION);
	if (!obs_frontend_add_dock_by_id("keycue.catalog", dock->windowTitle().toUtf8().constData(), dock)) {
		delete dock.data();
		obs_log(LOG_ERROR, "Katalog-Dock konnte nicht registriert werden.");
		return;
	}
	obs_frontend_add_event_callback(frontendEvent, nullptr);
	if (auto *frame = qobject_cast<QDockWidget *>(dock->parentWidget())) {
		frame->setWindowIcon(brandIcon());
		frame->toggleViewAction()->setIcon(brandIcon());
	}
}
}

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
	keycue::releaseBrandingResources();
	obs_log(LOG_INFO, "Eingabeadapter beendet");
}

void obs_module_post_load(void)
{
	obs_queue_task(OBS_TASK_UI, createDock, nullptr, false);
}
