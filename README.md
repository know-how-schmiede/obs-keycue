# KeyCue OBS

Ein natives OBS-Plugin für Tastenkürzel in Screencasts und Tutorials.
Die Quelle **Tastenkürzel-Overlay (KeyCue)** zeigt freigegebene
Kombinationen und eine Bemerkung passend zur aktiven Anwendung.

**Aktuelle Version: 0.4.0 – Katalog-Dock und Lernmodus.**
Die Quelle liest einen gemeinsamen versionierten JSON-Katalog. Jede Instanz hat
eigene Programm-Checkboxen und eine eigene Einblenddauer. Die Auswahl ist zunächst
leer. Unter **Docks → KeyCue OBS – Version 0.4.0** stehen Tabelle, Editor,
Fensterzuordnung, Lernlauf, Vorschau und JSON-Import/-Export bereit.
Windows-Vorabversion; noch keine stabile 1.0-Freigabe.

## Einstieg

- [Installation für Einsteiger](docs/INSTALLATION.md)
- [Benutzung für Einsteiger](docs/BENUTZUNG.md)
- [Roadmap mit Abnahmekriterien](Roadmap.md)
- [Änderungen, neueste zuerst](timeline.md)
- [Verbindliche Funktionsanforderungen](CODEX_Arbeitsanleitung.md)
- [Offene Entscheidungen](docs/ENTSCHEIDUNGEN.md)

## Projektstruktur

| Pfad | Zweck |
| --- | --- |
| `VERSION` | Zentrale Versionsnummer |
| `src/obs/` | Modul, Quellen und gemeinsamer Laufzeitzustand |
| `src/core/` | Geprüfter plattformneutraler Kombinations- und Anzeigekern |
| `src/platform/windows/` | Eingabe- und Fokuserkennung; isoliert geprüfter Lebenszyklus |
| `src/ui/` | Qt-Dock, Katalogbearbeitung und offene Fensterwahl |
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
- 36 Kern-, 45 Windows-Adapter-, 35 Katalog-/Atomaritäts- und 31 Dock-Bedienprüfungen;
  vier native CTest-Programme erfolgreich.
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
- Reales Lernen in SolidCraft: F8 zweimal gezählt, neue F10-Zeile deaktiviert,
  Firefox-Gegenprobe ignoriert, bestehende Notiz/Freigabe erhalten und Verwerfen
  bytegleich geprüft. AltGr+Q über Windows-Eingabe als AltGr erkannt.
  Dock-Menü, Versionsanzeige, Fensterwahl, Start und Übernahme direkt in OBS geprüft.
- Noch offen: physisch gehaltene Tasten beim Fokuswechsel, vollständiger deutscher
  Layouttest, weiterer Plugin-Mix und Linux. Paketprüfung folgt als nächster Schritt.
  Details: [Prüfplan](docs/PRUEFPLAN.md).

## Build und Lizenz

Das [offizielle OBS-Plugin-Template](https://github.com/obsproject/obs-plugintemplate)
ist am Commit `3e7d7ac3b5342cd7d9b88890b9c70b472d1520fc` übernommen.
Der bestätigte Lizenzwechsel auf GPL-2.0-or-later ist umgesetzt;
siehe [Herkunft und Lizenzhinweise](THIRD_PARTY.md) und `LICENSE`.

OBS-SDK 33.0.3 und die zugehörigen OBS-/Qt-Buildpakete sind mit SHA256 festgeschrieben.
[Reproduzierbare Build-Befehle und Voraussetzungen](docs/BUILD.md).
