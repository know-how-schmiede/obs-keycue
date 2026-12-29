# Drittanbieter und Herkunft

## Offizielles OBS-Plugin-Template

- Quelle: https://github.com/obsproject/obs-plugintemplate
- Übernommener Commit: `3e7d7ac3b5342cd7d9b88890b9c70b472d1520fc`
- Übernommen: `cmake/common`, `cmake/windows`, `cmake/linux`, `cmake/macos`,
  CMake-Presets, Buildspec als Ausgangspunkt, Formatkonfiguration,
  `src/plugin-support.*` und GPL-v2-Lizenztext.
- Anpassungen: Projektidentität, zentrale VERSION, Quellen und Tests,
  OBS-SDK 33.0.3 mit zugehörigen Windows-Abhängigkeiten, Windows-SDK-Auswahl
  über installierte Toolchain, native OBS-33-Paketstruktur sowie SHA256-Prüfung
  auch zwischengespeicherter Archive. Explizite Include-Pfade vermeiden unter
  Windows eine Kollision von VERSION mit dem C++-Header `<version>`.
- Lizenz: GPL-2.0-or-later nach den Hinweisen in den Template-Quelldateien.
  Der vollständige GPL-v2-Text liegt in `LICENSE`.

KeyCue OBS: Copyright (C) 2026 Rene Triebenstein.
Der Lizenzwechsel wurde vom Rechteinhaber ausdrücklich freigegeben.

## Build-Abhängigkeiten

- OBS Studio 33.0.3: offizieller Tag, Commit `f2aa9ce69caa7239ef26660b5889de4f53d9880e`.
- Windows OBS-/Qt-Pakete: Version `2026-10-23`, Prüfsummen aus dem offiziellen
  OBS-33.0.3-CMake-Preset. Nur Windows-Abhängigkeiten werden für dieses Projekt verwendet.
- Portable Zig/Clang-Toolchain 0.17.1: ausschließlich C++-Kern-/Adaptertests;
  sie ersetzt nicht die MSVC-Toolchain für das native OBS-/Qt-Plugin.
- ws 8.23.4 (MIT): lokaler WebSocket-Testclient, npm-Paket samt veröffentlichter
  SHA512-Integrität geprüft. Nur unter `.local/`, nicht Bestandteil der Plugin-DLL.
- nlohmann/json 3.11.3 (MIT), aus dem festgeschriebenen OBS-Abhängigkeitspaket.
  Für strikte JSON-Validierung verwendet; Lizenz wird unter `LICENSES/nlohmann-json.txt`
  mit dem Plugin ausgeliefert.
