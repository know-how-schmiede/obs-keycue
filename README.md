# KeyCue OBS

Ein natives OBS-Plugin für Tastenkürzel in Screencasts und Tutorials.
Die geplante Quelle **Tastenkürzel-Overlay (KeyCue)** zeigt freigegebene
Kombinationen und eine Bemerkung passend zur aktiven Anwendung.

**Aktuelle Version: 0.1.0 – Projektgrundlage.**
Es gibt noch keine Plugin-DLL, keinen ausführbaren Plugin-Code und kein
Installationspaket. Overlay, Dock und Lernmodus sind noch nicht implementiert.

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
| `src/obs/` | Geplante OBS-Quelle, Rendering und Modul-Lebenszyklus |
| `src/core/` | Geplanter plattformneutraler Kombinations- und Anzeigekern |
| `src/platform/windows/` | Geplante Eingabe- und Fokuserkennung |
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
- Git ist verfügbar. CMake und C++-Compiler wurden in der aktuellen Umgebung
  nicht gefunden; auch die geprüfte Visual-Studio-Erkennung lieferte keinen Fund.
- Projektprüfung: `powershell -NoProfile -ExecutionPolicy RemoteSigned -File .\tools\check-project.ps1`.
  Dieses Skript prüft Struktur, Version und Dokumentation; es baut kein Plugin.
- Noch kein CMake-Build, keine Plugin-Installation, keine OBS-Aufnahme und
  keine Eingabeprüfung durchgeführt. Details: [Prüfplan](docs/PRUEFPLAN.md).

## Build und Lizenz

Das [offizielle OBS-Plugin-Template](https://github.com/obsproject/obs-plugintemplate)
ist als Build-Grundlage vorgegeben. Seine Übernahme wartet auf die Klärung
der vorhandenen MIT-Lizenz gegenüber GPL-2.0 des Templates.
`LICENSE` bleibt bis zur Entscheidung unverändert.

Reproduzierbare Build-Befehle und festgelegte Abhängigkeiten werden mit der
Template-Integration ergänzt. [Build-Plan und Voraussetzungen](docs/BUILD.md).
