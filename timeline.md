# Timeline – KeyCue OBS

Neueste Änderungen stehen unmittelbar unter dieser Einleitung.
Versionen bezeichnen abgeschlossene Arbeitsstände; offene Nachtests bleiben ausdrücklich sichtbar.

## 0.1.1 – 2026-12-28

### Änderungen

- Nutzerfreigaben E1–E4 übernommen; lokale EXE-/Plugin-Zielpfade und Freigaben
  in ausgeschlossener `.local/config.json` gespeichert.
- Lizenz auf GPL-2.0-or-later umgestellt und offizielles OBS-Plugin-Template
  am Commit `3e7d7ac3b5342cd7d9b88890b9c70b472d1520fc` integriert.
- Native CMake-Struktur und plattformneutralen Testmodus angelegt. VERSION wird
  direkt eingelesen; Buildspec enthält keine zweite Plugin-Versionsnummer.
- OBS-SDK 33.0.3 und passende Windows-OBS-/Qt-Pakete festgeschrieben, heruntergeladen
  und SHA256-geprüft. Auch vorhandene Archive werden vor Nutzung erneut geprüft.
- CMake 4.5.2 und portable Zig/Clang-C++-Toolchain 0.17.1 eingerichtet.
- Kombinationskern, Katalogmodell, Overlay-Timer und Lernlaufkern implementiert.
- Windows-Adapter mit Raw-Input-Empfänger, Konfliktprüfung, nicht blockierendem
  Hook-Rückfall, Fokusabfrage und sauberem Thread-Ende implementiert.
- Quellcode für transparente, positionierbare Testquelle mit zwei EXE-Zuordnungen,
  Bemerkungen und Testkürzel Strg+Umschalt+F8 vorbereitet. Dock und Persistenz fehlen noch.

### Ausgeführte Prüfungen

- 36 C++-Kernprüfungen bestanden: exakter Abgleich, Programmfilter, Timer,
  Fokus-Reset, Autorepeat, Mehrtastenkombinationen, AltGr-Kanonisierung und Lernlauf.
- 38 isolierte Windows-Adapterprüfungen bestanden: wiederholtes Starten/Beenden,
  Raw-Input-Anmeldung/-Abmeldung, inaktiver Start, Hook-Rückfall und Erhaltung
  eines vorhandenen fremden Raw-Input-Empfängers. Keine Tasteneingabe in Benutzerfenstern.
- Plugin-Übersetzungseinheit gegen OBS 33.0.3 / Qt 6.11.1 zu einer GNU-ABI-
  Diagnose-Objektdatei kompiliert. Kein gelinktes MSVC-Plugin und kein Laufzeitnachweis.
- Nativer CMake-Konfigurationslauf ausgeführt: findet Visual Studio 2022 nicht.

### Blocker und offene Nachtests

- Microsoft-Build-Tools-Setup endete mit 1602; Protokoll nennt nicht bestätigte
  Windows-UAC-Abfrage. Technische Administratorbestätigung erforderlich; konkrete
  Rückfrage gestellt. Keine erneute allgemeine Download-/Installationsfreigabe nötig.
- Ein zusätzlich geprüfter Microsoft-Paketmanifest-Download stimmte nicht mit der
  veröffentlichten SHA256 überein und wurde nicht zur Einrichtung verwendet.
- Nativer Plugin-Build, OBS-Installation und reale SolidCraft-/Firefox-Aufnahme offen.
  Der Windows-Machbarkeitsmeilenstein 0.2.0 bleibt ausdrücklich unvollständig.
- Katalogdock, JSON-Persistenz, vollständige Programmauswahl und Linux-Prüfung folgen
  nach dem realen Machbarkeitsnachweis.

## 0.1.0 – 2026-12-28

### Änderungen

- Vorhandene CODEX-Arbeitsanleitung als verbindliche Projektgrundlage aufgenommen.
- Repo-Struktur für nativen C++-Code, Windows-Adapter, OBS-Anbindung, UI,
  Ressourcen, Build-Erweiterungen, Werkzeuge und Tests angelegt.
- `VERSION` als zentrale Versionsquelle eingeführt; autonome Versionsschritte und
  lokale Commits in `AGENTS.md` und `docs/ARBEITSWEISE.md` festgehalten.
- Roadmap in der geforderten Reihenfolge mit überprüfbaren Abschlusskriterien erstellt.
- Installations- und Benutzungsanleitung für Einsteiger sowie Architektur,
  Build-Plan, Entscheidungsliste und Prüfplan erstellt.
- Lokale Konfiguration, Build-Ausgaben und Aufnahmen von Git ausgeschlossen.

### Prüfung und Befunde

- Ausgangspunkt: Initial-Commit `a11c4ea`, kein Plugin-Code, keine Build-Dateien.
- OBS Studio 33.0.3 über Registrierung und EXE-Metadaten nachgewiesen;
  SolidCraft 0.76.0 läuft, Firefox 162.0.2 ist registriert.
- Git vorhanden; CMake und Compiler in aktueller Umgebung nicht auffindbar.
- Projektstruktur, Versionskonsistenz, lokale Markdown-Dateiverweise und
  PowerShell-Syntax mit `tools/check-project.ps1` geprüft.
- Lokale PowerShell-Richtlinie blockiert den direkten Skriptaufruf; dokumentierter
  Aufruf nutzt RemoteSigned nur für den Prüfprozess, ohne persistente Richtlinienänderung.
- MIT im Repo gegenüber GPL-2.0 im offiziellen Template als offene Entscheidung erfasst.
  Keine Template-Dateien übernommen und Lizenz nicht verändert.

### Offen

- Entscheidungen E1–E4, Template-Übernahme und Einrichtung der Build-Werkzeuge.
- Sämtliche Plugin-Funktionen, echter Build, Installation, Eingabeprüfung,
  reale OBS-Aufnahme und Linux-Untersuchung stehen noch aus.
