# KeyCue OBS

[![KeyCue OBS – Tastenkürzel-Overlay für OBS Studio](images/keycue-banner.png)](https://know-how-schmiede.de/)

Ein Projekt der [Know-How-Schmiede](https://know-how-schmiede.de/).

Das K-Tastenlogo ist in Dock, Bearbeitungsdialogen, Fensterwahl und
Quelleigenschaften eingebaut. Dort führt **Know-How-Schmiede** per Klick zur
Website. [Originalbilder und dokumentierte Generierung](images/README.md).

Ein natives OBS-Plugin für Tastenkürzel in Screencasts und Tutorials.
Die Quelle **Tastenkürzel-Overlay (KeyCue)** zeigt freigegebene
Kombinationen und eine Bemerkung passend zur aktiven Anwendung.

**Aktuelle Version: 0.8.0 – Logo, README-Banner und Projektverweis.**
Die Quelle liest einen gemeinsamen versionierten JSON-Katalog. Jede Instanz hat
eigene Programm-Checkboxen und eine eigene Einblenddauer. Die Auswahl ist zunächst
leer. Unter **Docks → KeyCue OBS – Version 0.8.0** stehen Tabelle, Editor,
Fensterzuordnung, Lernlauf, Vorschau und JSON-Import/-Export bereit.
Windows-Vorabversion; noch keine stabile 1.0-Freigabe.

## Einstieg

- [Installation für Einsteiger](docs/INSTALLATION.md)
- [Benutzung für Einsteiger](docs/BENUTZUNG.md)
- [Roadmap mit Abnahmekriterien](Roadmap.md)
- [GitHub-Releases und Release-Entwürfe](docs/RELEASES.md)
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
| `images/` | Logo, README-Banner und dokumentierte Bildgenerierung |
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
- 36 Kern-, 45 Windows-Adapter-, 35 Katalog-/Atomaritäts-, 35 Dock-Bedien-,
  31 Branding-/Ressourcen-/Link- und 40 Render-Geometrie-/Pixelprüfbedingungen;
  sechs native CTest-Programme erfolgreich.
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
  Layouttest, weiterer Plugin-Mix und Linux. Paket mit Build-Metadaten und ohne Testdiagnose bereitgestellt.
  Details: [Prüfplan](docs/PRUEFPLAN.md).

## Build und Lizenz

Das [offizielle OBS-Plugin-Template](https://github.com/obsproject/obs-plugintemplate)
ist am Commit `3e7d7ac3b5342cd7d9b88890b9c70b472d1520fc` übernommen.
Der bestätigte Lizenzwechsel auf GPL-2.0-or-later ist umgesetzt;
siehe [Herkunft und Lizenzhinweise](THIRD_PARTY.md) und `LICENSE`.

OBS-SDK 33.0.3 und die zugehörigen OBS-/Qt-Buildpakete sind mit SHA256 festgeschrieben.
[Reproduzierbare Build-Befehle und Voraussetzungen](docs/BUILD.md).

## Fertiges Windows-Paket

Für GitHub ist ein [Build- und Release-Workflow](docs/RELEASES.md) eingerichtet:
Branch-Builds liefern Actions-Artefakte, passende Versionstags erzeugen nach
bestandenen Prüfungen einen Release-Entwurf mit ZIP und SHA256-Datei.
Versionen vor 1.0 sind als Pre-release gekennzeichnet. Der erste GitHub-Lauf
steht noch aus; Push und öffentliche Veröffentlichung erfolgen nach separatem Auftrag.

Nach dem Paketlauf liegt das ZIP unter `release/obs-keycue-0.8.0-windows-x64.zip`,
mit SHA256-Datei, DLL, Ressourcen, Build-Metadaten und deutscher Anleitung.
Zum Benutzen sind Visual Studio, CMake und Compiler nicht erforderlich.
`tools/package-plugin.ps1` erstellt es aus `dist/obs-keycue`.
36 zusätzliche Installationsprüfungen bestätigen Vorschau, WhatIf, Update,
Rücknahme, Hashprüfung, Schutz veränderter Dateien und Erhalt fremder Dateien.

Der vollständige SolidCraft-Ablauf wurde über das Dock bis zur beschrifteten
Freigabe einer neu gelernten F10-Zeile geprüft. Eine weitere echte Aufnahme
(4,233 s, H.264, 1280 × 720) zeigt diese Bemerkung. Fokuswechsel, Firefox-Filter
und Timer wurden während derselben Aufnahme zusätzlich per Quellen-PNG geprüft;
Videoeinzelbilder bei 0,6 s und 4,1 s zeigen Treffer und Ausblendung.

## Linux-Bewertung

36 Kernprüfungen in Ubuntu/WSL bestanden, nach Linux-Crossbuild mit Zig.
X11 und Wayland getrennt lesend untersucht; noch kein Linux-OBS-Plugin.
[Umgebung, Protokollgrenzen und notwendige Portierung](docs/LINUX.md).
Windows bleibt Vorabversion, bis physische Held-Key-/Layout- und erweiterte
Plugin-Tests abgeschlossen sind.

## Eingerichteter Abschlussstand 0.8.0

0.8.0 ist am bestätigten Windows-Ziel installiert und nach regulärem OBS-Neustart
über Laufzeitprotokoll und Dock-Menü geprüft. Alle zehn Paketdateien sind hashgleich.
Neue Programme erscheinen nach dem echten Import einer deaktivierten Katalogzeile
sofort in den Quelleigenschaften und bleiben zunächst ungewählt.
Benutzerprofile und Szenensammlungen wurden bei der Aktualisierung erhalten.

Logo und Projektlink wurden in Dock, Programmeditor, Fensterwahl und
Quelleigenschaften direkt in der isolierten OBS-Instanz geprüft.

## Darstellung pro Quelle ab 0.7.0

Unter **Quelle → Eigenschaften → Darstellung** lassen sich Tasten und Beschreibung
getrennt links, mittig oder rechts ausrichten. **Hintergrund an Inhalt anpassen**
verkleinert den Kasten auf den breiteren Inhalt plus einstellbaren horizontalen
und vertikalen Innenrand. Der kompakte Kasten kann ebenfalls links, mittig oder
rechts im transparenten Quellbereich stehen. Breite und Höhe sind unabhängig
einstellbar; die bisherigen 960 × 160 Pixel bleiben Standard.

Fünf native Testsuiten bestanden, darunter 40 Geometrie-/Pixelprüfungen. Sieben
Layoutvarianten in OBS geprüft; zwei Quellen behalten verschiedene Layouts nach
regulärem Neustart. Eine echte Aufnahme (1,633 s, H.264, 1280 × 720) zeigt den
kompakten Kasten und den Timerablauf. Details: [Prüfplan](docs/PRUEFPLAN.md).
