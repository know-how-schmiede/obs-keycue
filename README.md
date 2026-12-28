# KeyCue OBS

Ein natives OBS-Plugin für Tastenkürzel in Screencasts und Tutorials.
Die geplante Quelle **Tastenkürzel-Overlay (KeyCue)** zeigt freigegebene
Kombinationen und eine Bemerkung passend zur aktiven Anwendung.

**Aktuelle Version: 0.1.1 – Build-Grundlage und geprüfter Kern.**
Der plattformneutrale C++-Kern und der Windows-Eingabeadapter sind implementiert
und separat getestet. Die Machbarkeitsquelle liegt als noch nicht gebauter
Quellcode vor. Es gibt noch keine Plugin-DLL und kein Installationspaket;
der OBS-Laufzeittest, das gemeinsame Dock und die Katalogoberfläche stehen aus.

## Einstieg

- [Installation für Einsteiger](docs/INSTALLATION.md)
- [Benutzung für Einsteiger – geplanter Ablauf](docs/BENUTZUNG.md)
- [Roadmap mit Abnahmekriterien](Roadmap.md)
- [Änderungen, neueste zuerst](timeline.md)
- [Verbindliche Funktionsanforderungen](CODEX_Arbeitsanleitung.md)
- [Offene Entscheidungen](docs/ENTSCHEIDUNGEN.md)

## Projektstruktur

| Pfad | Zweck |
| --- | --- |
| `VERSION` | Zentrale Versionsnummer |
| `src/obs/` | Machbarkeitsquelle, Rendering und Modul-Lebenszyklus; OBS-Build offen |
| `src/core/` | Geprüfter plattformneutraler Kombinations- und Anzeigekern |
| `src/platform/windows/` | Eingabe- und Fokuserkennung; isoliert geprüfter Lebenszyklus |
| `src/ui/` | Geplantes Dock und Katalogbearbeitung |
| `data/` | Laufzeitressourcen und spätere Übersetzungen |
| `cmake/` | Platz für Build-Erweiterungen des offiziellen Templates |
| `tests/` | Teststruktur und spätere automatisierte Prüfungen |
| `tools/` | Projektprüfung und spätere Build-/Installationswerkzeuge |
| `docs/` | Architektur, Arbeitsweise, Anleitungen und Prüfplan |

## Stand der Prüfung am 28.12.2026

- Windows x64; OBS Studio **33.0.3** per Registrierung und EXE-Metadaten ermittelt.
  OBS-Kompatibilität **noch nicht getestet**.
- SolidCraft **0.76.0** läuft; Firefox **162.0.2** ist laut Registrierung installiert.
- CMake 4.5.2 und portable Zig/Clang-C++-Toolchain 0.17.1 eingerichtet.
- 36 Kernprüfungen und 38 Windows-Adapterprüfungen bestanden.
  Reproduktion: `powershell -NoProfile -ExecutionPolicy RemoteSigned -File .\tools\test-core.ps1`.
- Microsoft C++ Build Tools: Installation wegen nicht bestätigter Windows-UAC-Abfrage
  mit Fehler 1602 abgebrochen. Der native CMake-Lauf findet Visual Studio 2022 nicht.
- Projektprüfung: `powershell -NoProfile -ExecutionPolicy RemoteSigned -File .\tools\check-project.ps1`.
  Dieses Skript prüft Struktur, Version und Dokumentation; es baut kein Plugin.
- Noch kein nativer OBS-Plugin-Build, keine Plugin-Installation, keine OBS-Aufnahme
  und keine Kürzelprüfung in SolidCraft/Firefox. Details: [Prüfplan](docs/PRUEFPLAN.md).

## Build und Lizenz

Das [offizielle OBS-Plugin-Template](https://github.com/obsproject/obs-plugintemplate)
ist am Commit `3e7d7ac3b5342cd7d9b88890b9c70b472d1520fc` übernommen.
Der bestätigte Lizenzwechsel auf GPL-2.0-or-later ist umgesetzt;
siehe [Herkunft und Lizenzhinweise](THIRD_PARTY.md) und `LICENSE`.

OBS-SDK 33.0.3 und die zugehörigen OBS-/Qt-Buildpakete sind mit SHA256 festgeschrieben.
[Build-Befehle, Voraussetzungen und aktueller Blocker](docs/BUILD.md).
