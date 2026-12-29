# KeyCue OBS

Ein natives OBS-Plugin für Tastenkürzel in Screencasts und Tutorials.
Die geplante Quelle **Tastenkürzel-Overlay (KeyCue)** zeigt freigegebene
Kombinationen und eine Bemerkung passend zur aktiven Anwendung.

**Aktuelle Version: 0.3.0 – Gemeinsamer Katalog und Quellinstanzen.**
Die Quelle liest einen gemeinsamen versionierten JSON-Katalog. Jede Instanz hat
eigene Programm-Checkboxen und eine eigene Einblenddauer. Die Auswahl ist zunächst
leer. Das Dock mit Editor, Lernoberfläche und Import-/Exportbedienung folgt noch.
Dieser Prototyp ist noch nicht der vollständige Funktionsumfang.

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
| `src/obs/` | Gebaute und in OBS geprüfte Machbarkeitsquelle |
| `src/core/` | Geprüfter plattformneutraler Kombinations- und Anzeigekern |
| `src/platform/windows/` | Eingabe- und Fokuserkennung; isoliert geprüfter Lebenszyklus |
| `src/ui/` | Geplantes Dock und Katalogbearbeitung |
| `data/` | Laufzeitressourcen und spätere Übersetzungen |
| `cmake/` | Platz für Build-Erweiterungen des offiziellen Templates |
| `tests/` | Teststruktur und spätere automatisierte Prüfungen |
| `tools/` | Projektprüfung und spätere Build-/Installationswerkzeuge |
| `docs/` | Architektur, Arbeitsweise, Anleitungen und Prüfplan |

## Stand der Prüfung am 29.12.2026

- Windows x64, OBS Studio **33.0.3**, Qt **6.11.1** tatsächlich im Laufzeitprotokoll geprüft.
- SolidCraft **0.76.0** und Firefox **162.0.2**: gleiche Kombination mit verschiedenen
  Bemerkungen, negativer Programmfilter und sofortiges Leeren beim Programmwechsel bestanden.
- CMake 4.5.2, Visual Studio Build Tools 2022 **17.14.47**, MSVC **19.44.35230.0**,
  Windows SDK **10.0.26100.0**; nativer Build und Paket erstellt.
- 36 Kern-, 45 Windows-Adapter- und 34 Katalog-/Atomaritätsprüfungen bestanden;
  drei native CTest-Programme erfolgreich.
  Reproduktion: `powershell -NoProfile -ExecutionPolicy RemoteSigned -File .\tools\test-core.ps1`.
- Sechs-Sekunden-Timer mit unverändertem Vordergrund geprüft. Eine echte Aufnahme
  (6,833 s, H.264, 1280 × 720) zeigt Einblendung bei 1 s und Ausblendung bei 6,6 s.
- Standardadapter ist ein nicht blockierender Keyboard-Hook. Raw Input wurde zuerst
  erprobt, liefert die automatisierten Signale im OBS-Test aber nicht an den Kern.
- Projektprüfung: `powershell -NoProfile -ExecutionPolicy RemoteSigned -File .\tools\check-project.ps1`.
  Dieses Skript prüft Struktur, Version und Dokumentation; es baut kein Plugin.
- Laufzeittests verwenden eine eigene portable OBS-Kopie und ausschließlich ein
  leeres SolidCraft-Testdokument sowie ein separates Firefox-Profil.
- Gemeinsamer Katalog mit getrennten Programmfiltern, Mehrfachauswahl und
  Einblendzeiten von 2 bzw. 6 Sekunden getestet. Beide Instanzen behalten ihre
  verschiedenen Einstellungen nach einem regulären OBS-Neustart.
- Schema, doppelte JSON-Schlüssel/Kombinationen und EXE-Zuordnungen werden geprüft.
  Ein durch Dateisperre verhinderter atomarer Austausch lässt die alte Datei bytegleich intakt.
  [Katalogformat](docs/KATALOGFORMAT.md).
- Noch offen: gehaltene Tasten beim realen Fokuswechsel, vollständiger deutscher
  Layouttest, weiterer Plugin-Mix und die nächsten Funktionsmeilensteine.
  Details: [Prüfplan](docs/PRUEFPLAN.md).

## Build und Lizenz

Das [offizielle OBS-Plugin-Template](https://github.com/obsproject/obs-plugintemplate)
ist am Commit `3e7d7ac3b5342cd7d9b88890b9c70b472d1520fc` übernommen.
Der bestätigte Lizenzwechsel auf GPL-2.0-or-later ist umgesetzt;
siehe [Herkunft und Lizenzhinweise](THIRD_PARTY.md) und `LICENSE`.

OBS-SDK 33.0.3 und die zugehörigen OBS-/Qt-Buildpakete sind mit SHA256 festgeschrieben.
[Reproduzierbare Build-Befehle und Voraussetzungen](docs/BUILD.md).
