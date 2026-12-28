# Entscheidungen und offene Angaben

Stand: 2026-12-28. Offene Punkte sind keine erteilten Freigaben.
Nach der Nutzerantwort Ergebnis und Datum hier dokumentieren;
konkrete lokale Pfade ausschließlich in der ausgeschlossenen `.local/`-Konfiguration halten.

## Bereits vorgegeben

- Projekt: KeyCue OBS; Quellname: Tastenkürzel-Overlay (KeyCue).
- Natives C++/CMake-Plugin auf Basis des offiziellen OBS-Plugin-Templates.
- Zuerst Windows x64, SolidCraft als erster Anwendungsfall.
- Eigenständige Versionierung, lokale Commits, Dokumentation und Umsetzung nach Klärung.
- Funktionsumfang und Reihenfolge gemäß CODEX-Arbeitsanleitung.

## E1 – Lizenz

**Offen:** Darf das Projekt für die Übernahme des offiziellen Templates von MIT
auf GPL-2.0 entsprechend dessen Lizenz umgestellt werden?

Das vorhandene `LICENSE` ist MIT; das
[offizielle Template](https://github.com/obsproject/obs-plugintemplate) ist als
GPL-2.0 ausgewiesen. Vor dem Import genaue Lizenztexte und Hinweise prüfen,
übernommene Rechtehinweise erhalten und die Nutzerentscheidung umsetzen.

## E2 – Entwicklungswerkzeuge

**Offen:** Dürfen Visual Studio 2022 Build Tools mit C++/Windows SDK und CMake
sowie benötigte OBS-/Qt-Build-Abhängigkeiten automatisch heruntergeladen und
eingerichtet werden? Alternative: vorhandene, bisher nicht erkannte Toolchain benennen.

Ermittelt: Git und winget verfügbar; CMake und Compiler nicht auffindbar.
Eine Installation wurde nicht gestartet. Erforderliche Systemrechte hängen von
den ausgewählten Installern ab; technische Zugriffssperren können nicht zugesagt überwunden werden.

## E3 – OBS-Installation und automatisierte Tests

**Offen:** Die erkannte OBS-33.0.3-Standardinstallation als Ziel verwenden?
Darf das Plugin dort bzw. im zugehörigen Plugin-Verzeichnis eingerichtet werden,
OBS für Tests gestartet/beendet und eine separate Testkonfiguration samt kurzen
lokalen Aufnahmen angelegt werden? Alternativ portable Testinstallation und Ziel nennen.

Bestehende Nutzerprofile und Szenensammlungen erhalten. Konkrete Zielverzeichnisse
vor Schreibzugriff ermitteln und lokal festhalten. Keine Aufnahmen veröffentlichen.

## E4 – Testanwendungen

**Offen:** SolidCraft 0.76.0 und Firefox 162.0.2 für automatische Fokus- und
Tastenkürzeltests verwenden? In SolidCraft ausschließlich ein leeres Testdokument,
in Firefox eine lokale/leere Testseite; vorhandene Arbeiten nicht verändern.
Andere gewünschte Testprogramme gegebenenfalls benennen.

## Technische Entscheidungen ohne weitere Rückfrage

- Architekturgrenzen, Tests, transparente Standardgestaltung mit Tastenkappen,
  Schrift und Abständen innerhalb des beschriebenen Funktionsumfangs wählen.
- Raw Input zuerst auf Machbarkeit und Konflikte prüfen; Adapter austauschbar halten.
- Linux erst nach Windows untersuchen; X11/Wayland und fehlende Testumgebungen
  ausdrücklich getrennt dokumentieren. Eine Plattformfreigabe erfordert reale Tests.
- Noch keine unterstützte OBS-Mindestversion festlegen. Zuerst den tatsächlich
  vorhandenen Zielbuild prüfen und Abhängigkeiten passend festschreiben.
