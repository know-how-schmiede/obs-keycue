# Entscheidungen und offene Angaben

Stand: 2026-12-28. E1–E4 wurden vom Nutzer ausdrücklich bestätigt.
Nach der Nutzerantwort Ergebnis und Datum hier dokumentieren;
konkrete lokale Pfade ausschließlich in der ausgeschlossenen `.local/`-Konfiguration halten.

## Bereits vorgegeben

- Projekt: KeyCue OBS; Quellname: Tastenkürzel-Overlay (KeyCue).
- Natives C++/CMake-Plugin auf Basis des offiziellen OBS-Plugin-Templates.
- Zuerst Windows x64, SolidCraft als erster Anwendungsfall.
- Eigenständige Versionierung, lokale Commits, Dokumentation und Umsetzung nach Klärung.
- Funktionsumfang und Reihenfolge gemäß CODEX-Arbeitsanleitung.

## E1 – Lizenz

**Bestätigt am 2026-12-28:** Lizenzwechsel auf GPL-2.0 entsprechend dem Template erlaubt.
Die Quelldateien des Templates gestatten GPL-2.0-or-later; diese Kennzeichnung
wird für das Plugin übernommen. Der vollständige GPL-v2-Lizenztext liegt in LICENSE.

Das ursprüngliche `LICENSE` war MIT; das
[offizielle Template](https://github.com/obsproject/obs-plugintemplate) ist als
GPL-2.0 ausgewiesen. Vor dem Import genaue Lizenztexte und Hinweise prüfen,
übernommene Rechtehinweise erhalten und die Nutzerentscheidung umsetzen.

## E2 – Entwicklungswerkzeuge

**Bestätigt am 2026-12-28:** Visual Studio 2022 Build Tools mit C++/Windows SDK,
CMake und OBS-/Qt-Abhängigkeiten automatisch herunterladen und einrichten.

Am 2026-12-29 abgeschlossen: Build Tools 2022 17.14.47, C++-Compiler und Windows SDK
installiert. Der ursprüngliche UAC-Blocker ist behoben; nativer Build bestanden.

## E3 – OBS-Installation und automatisierte Tests

**Bestätigt am 2026-12-28:** OBS 33.0.3 verwenden, Plugin im vorgeschlagenen
Standard-Pluginverzeichnis installieren, OBS starten/neu starten und eine separate
Testkonfiguration samt kurzen lokalen Testaufnahmen anlegen. Der konkrete
bestätigte Zielpfad und EXE-Pfade liegen in `.local/config.json`.

Bestehende Nutzerprofile und Szenensammlungen erhalten. Konkrete Zielverzeichnisse
vor Schreibzugriff ermitteln und lokal festhalten. Keine Aufnahmen veröffentlichen.

## E4 – Testanwendungen

**Bestätigt am 2026-12-28:** SolidCraft 0.76.0 und Firefox 162.0.2 für
automatische Fokus- und Tastenkürzeltests verwenden. In SolidCraft ausschließlich
ein leeres Testdokument, in Firefox eine lokale/leere Testseite; vorhandene Arbeiten erhalten.

## Technische Entscheidungen ohne weitere Rückfrage

- Architekturgrenzen, Tests, transparente Standardgestaltung mit Tastenkappen,
  Schrift und Abständen innerhalb des beschriebenen Funktionsumfangs wählen.
- Raw Input zuerst auf Machbarkeit und Konflikte prüfen; Adapter austauschbar halten.
- Befund 0.2.0: Raw Input initialisiert im isolierten Prozess, liefert im automatisierten
  OBS-Test aber keine Signale. Nicht blockierenden Keyboard-Hook als Standard verwenden;
  Raw Input bleibt experimentell. Physische Raw-Input-Tastaturtests sind nicht nachgewiesen.
- Esc-Stopp der Desktopsteuerung am 2026-12-29 respektiert; Nutzer hat die Wiederaufnahme
  der Desktoptests und eigenständige Fortsetzung anschließend ausdrücklich bestätigt.
- Linux erst nach Windows untersuchen; X11/Wayland und fehlende Testumgebungen
  ausdrücklich getrennt dokumentieren. Eine Plattformfreigabe erfordert reale Tests.
- Noch keine unterstützte OBS-Mindestversion festlegen. Zuerst den tatsächlich
  vorhandenen Zielbuild prüfen und Abhängigkeiten passend festschreiben.
