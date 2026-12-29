# Arbeitsweise und Versionierung

## Grundlage und Eigenständigkeit

`../CODEX_Arbeitsanleitung.md` legt die Funktionen fest. `../Roadmap.md`
übersetzt sie in Arbeitsstände. Nach Klärung der Entscheidungen wird die
Umsetzung eigenständig fortgeführt: implementieren, angemessen prüfen,
dokumentieren, versionieren und lokal committen.

Technische Detailentscheidungen selbst treffen und begründen. Bereits erteilte
Freigaben wiederverwenden. Bei neuen sachlichen Blockern zunächst unabhängige
Arbeiten abschließen; keine erfolgreichen Tests oder fertigen Funktionen erfinden.

## Zentrale Version

`../VERSION` enthält genau eine Versionsnummer im Format `MAJOR.MINOR.PATCH`.
Für dieses native OBS-Projekt wird keine Fusion-spezifische `version.py` benötigt.
Mit dem Build-System werden Plugin-Version und Paketmetadaten aus VERSION abgeleitet;
falls das Template eine weitere Versionsangabe benötigt, diese automatisch
synchronisieren und auf Gleichheit prüfen.

- Vor 1.0: neue nutzbare Meilensteine erhöhen MINOR, Korrekturen PATCH.
- Ab 1.0: inkompatible Änderungen erhöhen MAJOR, kompatible Funktionen MINOR,
  Fehlerkorrekturen PATCH.
- Nicht für jeden Dateiedit eine Version vergeben. Einen zusammenhängenden,
  geprüften Stand versionieren. 0.1.0 bezeichnet ausschließlich die Projektgrundlage.
- Datenformatversion und Plugin-Version getrennt halten. Änderungen am JSON-Schema
  brauchen eine ausdrückliche Migrations- oder Ablehnungsstrategie.

## Abschluss eines Versionsschritts

1. Betroffene Funktionen und relevante Regressionen prüfen.
2. VERSION aktualisieren; Roadmap und Anleitungen dem tatsächlichen Stand anpassen.
3. Timeline oben ergänzen: Änderungen, Tests, Grenzen und offene Nachtests.
4. Projektprüfung und `git diff --check` ausführen; Änderungen vor dem Commit ansehen.
5. Nur zugehörige Dateien gezielt stagen und lokal committen, etwa
   `chore: establish project foundation for v0.1.0`.
6. Commit und verbleibenden Arbeitsbaum prüfen. Nicht automatisch pushen oder veröffentlichen.

## GitHub-Releases

Der Ablauf ist in [RELEASES.md](RELEASES.md) beschrieben. Branches werden gebaut
und geprüft; ein passender freigegebener Versionstag erzeugt einen Release-Entwurf
mit Windows-ZIP, Prüfsumme und Timeline-Beschreibung. Vor 1.0 bleibt das Merkmal
Pre-release gesetzt. Push, Tag-Push und öffentliche Veröffentlichung separat
beauftragen lassen. Keine historischen Meilensteine ungeprüft nachträglich ausliefern.
Änderungen ausschließlich an Release-Werkzeugen brauchen keine neue Plugin-Version;
sie werden als Nachtrag beim aktuellen Stand dokumentiert.

## Lokale Umgebung

Rechnerpfade und erteilte lokale Installations-/Testfreigaben werden nach der
Klärung in `.local/` dokumentiert. Dieses Verzeichnis ist von Git ausgeschlossen.
Eine erkannte OBS-EXE ist weder ein bestätigter Plugin-Zielordner noch eine Freigabe,
bestehende Profile oder Szenensammlungen zu ändern.

Die mitgeteilten Fusion-Regeln betreffen Autodesk-Fusion-Add-ins. KeyCue ist ein
OBS-Plugin; Fusion-Menüs, Fusion-Icons und Fusion-Kopierdialoge sind hier nicht anwendbar.
