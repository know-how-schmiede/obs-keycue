# Timeline – KeyCue OBS

Neueste Änderungen stehen unmittelbar unter dieser Einleitung.
Versionen bezeichnen abgeschlossene Arbeitsstände; offene Nachtests bleiben ausdrücklich sichtbar.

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
