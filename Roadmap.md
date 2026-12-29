# Roadmap – KeyCue OBS

Aktueller Stand: **0.8.0 – Logo, README-Banner und Projektverweis**. Die Versionsziele sind Planwerte;
begründete Anpassungen erfolgen eigenständig und werden in der Timeline erklärt.
Abhängige Meilensteine erst nach Prüfung ihrer Voraussetzungen beginnen.

## 0.1.0 – Struktur und Bestandsaufnahme

- [x] CODEX-Arbeitsanleitung lesen und ins Repo aufnehmen.
- [x] Zentrale Versionsdatei, Versionsregeln und lokale Commit-Regeln anlegen.
- [x] Verzeichnisse für OBS, Kern, Windows-Adapter, UI, Ressourcen und Tests anlegen.
- [x] Timeline, Einsteigeranleitungen und Prüfplan anlegen.
- [x] Lokale OBS-Version und verfügbare Entwicklungswerkzeuge erfassen.
- [x] Offene Entscheidungen für die autonome Umsetzung sammeln.

Abschluss: Strukturprüfung erfolgreich; noch keine Plugin-Funktionen zugesagt.

## 0.1.1 – Freigaben, Build-Vorbereitung und isolierte Tests

- [x] E1–E4 bestätigt und lokale Konfiguration außerhalb von Git gespeichert.
- [x] GPL-2.0-or-later umgesetzt und offizielles Template an festem Commit übernommen.
- [x] CMake und portable C++-Toolchain für unabhängige Tests eingerichtet.
- [x] OBS 33.0.3 und zugehörige Windows-Buildpakete festgeschrieben, geladen und SHA256-geprüft.
- [x] Zentrale VERSION direkt an CMake und Plugin-Support angebunden.
- [x] Kern implementiert; 36 Verhaltensprüfungen bestanden.
- [x] Windows-Adapter implementiert; 38 isolierte Lebenszyklus-/Konfliktprüfungen bestanden.
- [x] Machbarkeitsquelle vorbereitet und ihre Übersetzungseinheit gegen OBS-/Qt-Header kompiliert.
- [x] Nativen CMake-Lauf versucht und fehlende Microsoft-Toolchain als Blocker belegt.

Historischer Stand 0.1.1: noch kein installierbares Plugin; der damalige
Administrator-/Toolchain-Blocker wurde in 0.2.0 behoben.

## 0.2.0 – Windows-Machbarkeitsnachweis

- [x] Nutzerentscheidungen E1–E4 dokumentieren und lokale Konfiguration anlegen.
- [x] Lizenzentscheidung umsetzen; offizielles Template mit festem Commit übernehmen.
- [x] C++/CMake, OBS-Abhängigkeiten und Qt passend zum Zielbuild einrichten.
- [x] VERSION an Build-Metadaten anbinden; Windows-x64-Build reproduzierbar machen.
- [x] Positionierbare OBS-Quelle mit transparenter Testeinblendung registrieren.
- [x] Windows-Eingabeadapter isoliert erproben, zuerst Raw Input.
- [x] Fokus über die ausführbare Datei SolidCraft/Firefox zuordnen.
- [x] Zwei Anwendungen und eine Testkombination mit exklusivem Programmabgleich prüfen.
- [x] Sechs-Sekunden-Timer, Leeren bei einfachem Fokuswechsel und Entladen prüfen.
- [x] Raw-Input-Konfliktfixture und nicht blockierenden Hook in OBS untersuchen.

Abnahme: Testeinblendung bei passender Anwendung, bei anderer Anwendung leer;
Fokuswechsel und Ablauf sichtbar korrekt. Build, Logs und kurze reale OBS-Aufnahme
lokal nachweisen. Bei ungeeignetem Adapter Befund festhalten und Alternative prüfen.
Bestanden mit OBS 33.0.3, SolidCraft und Firefox; Video 6,833 s mit sichtbarer
Einblendung bei 1 s und Ausblendung bei 6,6 s geprüft. Gehaltene Tasten beim realen
Fokuswechsel und ein erweiterter Mix anderer Plugins bleiben Regressionstests.

## 0.3.0 – Katalog und Anzeige je Quelle

- [x] Gemeinsames Datenmodell mit stabilen Programm-IDs und EXE-Zuordnung umsetzen.
- [x] Kanonische Kombinationen, Keydown/Keyup, Autorepeat-Filter und Modifikatorreihenfolge.
- [x] Erkennungsfenster für mehrere normale Tasten und AltGr mit Windows-Eingaben prüfen.
- [x] Exakten Abgleich ohne Teiltreffer implementieren.
- [x] Programme je Quellinstanz mehrfach auswählbar machen; anfänglich leere Auswahl.
- [x] Programmliste aus allen Katalogzeilen einschließlich deaktivierter Einträge ableiten.
- [x] Tastenkappen und Bemerkung rendern; Dauer pro Quelle einstellbar machen.
- [x] Neue Meldung ersetzt alte; monotone Zeitbasis und einfacher Fokuswechsel geprüft.
- [x] Zwei Programme mit gleicher Kombination und verschiedenen Bemerkungen prüfen.
- [x] Zwei Quellen mit verschiedenen Auswahlen über OBS-Neustart prüfen.

Abnahme: Prüffälle K01–K07 und K13 bestehen, bevor Lernfunktionen hinzukommen.
Kern- und Zwei-Anwendungs-Prüfungen bestanden; vollständiger physischer Layout-/
Held-Key-Test bleibt als Regression sichtbar offen. Lernmodus wird mit dem geprüften
Kombinationskern integriert und separat geprüft.

## 0.4.0 – Dock, Lernmodus und Persistenz

- [x] Sortierbare und nach Programm filterbare Katalogtabelle implementieren.
- [x] Einträge hinzufügen, beschriften, freigeben, deaktivieren und löschen.
- [x] Offene Fenster zuordnen; geänderte Installationspfade neu zuordnen.
- [x] Lernlauf mit sichtbarem Status, Zielanwendung und Häufigkeiten implementieren.
- [x] Neue Kombinationen deaktiviert übernehmen, bestehende Freigaben erhalten.
- [x] Lauf bestätigen oder verwerfen; Lernen erzeugt keine Overlay-Meldungen.
- [x] Versioniertes JSON atomar im Plugin-Konfigurationsverzeichnis speichern.
- [x] Import/Export mit Schema-, Duplikat- und Zuordnungsprüfung umsetzen.
- [x] Fehlerhafte Importe ohne Datenverlust ablehnen; optionalen Vorschautest prüfen.

Abnahme: K08–K12 sowie Regression der vorherigen Meilensteine bestehen.

## 0.5.0 – Windows-Paket und vollständiger Einsteigertest

- [x] Build-, Vorschau-, Installations- und Rücknahmeablauf bereitstellen und prüfen.
- [x] DLL und alle Ressourcen als Windows-x64-Paket ausliefern.
- [x] Vollständigen SolidCraft-Lernlauf und Aufnahme mit Firefox-Gegenprobe durchführen.
- [x] Tatsächliche OBS-Version, Plugin-Version, Build und Testergebnisse dokumentieren.
- [x] Einsteigeranleitungen an die wirkliche Oberfläche anpassen und Schritt für Schritt prüfen.

Paketabnahme: Build, Installieren, Rücknahme, Lernablauf und reale Aufnahme belegt.
Physischer Held-Key-Fokuswechsel und vollständige Layout-/Plugin-Matrix verhindern
weiterhin die stabile 1.0-Abnahme; Windows bleibt ausdrücklich Vorabversion.

## 0.6.0 – Linux-Machbarkeit getrennt bewerten

- [x] Linux-Kern per Crossbuild erstellen und unter Ubuntu/WSL testen (36 Prüfungen).
- [x] X11-Eingabe und Fokuserkennung untersuchen.
- [x] Wayland-Eingabe und Fokuserkennung unabhängig untersuchen.
- [x] Verfügbare Testumgebung, Berechtigungsmodell und Grenzen dokumentieren.
- [x] Unterstützten Umfang festlegen; ohne reale Prüfung keine Linux-Kompatibilität zusagen.

Bewertung abgeschlossen: Kern unter Ubuntu/WSL ausgeführt; X11-/Wayland-Verbindungen
und X11-Erweiterungen lesend geprüft. Kein nativer Linux-OBS-Build und keine
Desktop-Abnahme; kein Linux-Paket zugesagt. Details: docs/LINUX.md.

## 0.7.0 – Ausrichtung und anpassbarer Hintergrund

- [x] Tasten und Beschreibung pro Quelle unabhängig links/mittig/rechts ausrichten.
- [x] Hintergrund an breiteren Inhalt und erforderliche Höhe anpassen.
- [x] Kompakten Kasten im transparenten Quellbereich ausrichten.
- [x] Horizontale/vertikale Innenränder sowie unabhängige Breite/Höhe einstellen.
- [x] Standarddarstellung für bisherige Quellen beibehalten.
- [x] Geometrie, Transparenz, sieben OBS-Layouts und Neustart-Persistenz prüfen.
- [x] Echte Aufnahme und Timerablauf sichten; Anleitung und Timeline aktualisieren.
- [x] Geprüften Stand am bestätigten Ziel installieren und Paket bereitstellen.

## 0.8.0 – Logo, Banner und Know-How-Schmiede

- [x] Eigenständiges transparentes Logo und passendes README-Banner erstellen.
- [x] Logo als Qt-Ressource in die DLL einbetten und als Fenstericon verwenden.
- [x] Sichtbare Kopfzeile in Dock, Editoren und Fensterwahl ergänzen.
- [x] Logo und Website-Verweis in den OBS-Quelleigenschaften anzeigen.
- [x] Linkziel, Icon-Größen, Transparenz und Kontrast für helle/dunkle Designs prüfen.
- [x] README, Bildherkunft, Anleitungen und Paketinhalt aktualisieren.
- [x] Sichtprüfung von Dock, Programmeditor, Fensterwahl und Quelleigenschaften.
- [x] Normalen Build installieren und paketieren; zehn installierte Dateien und
  29 Dateien im ZIP hashgeprüft, Bilddateien und Anleitungen enthalten.

## Nachtrag zu 0.8.0 – GitHub-Release-Ablauf

- [x] Windows-CI für Branches/Pull Requests und passende Versionstags einrichten.
- [x] Release-Entwurf mit ZIP, SHA256 und Timeline-Beschreibung vorbereiten.
- [x] Version/Tag/Commit, Paketintegrität und ausgeschaltete Testdiagnose prüfen.
- [x] Vor 1.0 als Pre-release kennzeichnen; öffentliche Freigabe bewusst getrennt halten.
- [x] Isolierte Release-Fehlerprüfungen und lokale Workflow-Syntaxprüfung ausführen.
- [ ] Nach separatem Push-Auftrag ersten Branch-Build auf GitHub prüfen.
- [ ] Nach separatem Tag-Push-Auftrag ersten Release-Entwurf auf GitHub prüfen.

Keine Änderung des Plugin-Verhaltens oder der installierten Version.
Details: [GitHub-Releases](docs/RELEASES.md).

## 1.0.0 – Stabile Windows-Version

- [ ] Windows-Abnahme vollständig und bekannte Einschränkungen veröffentlicht.
- [x] Katalogformat, Aktualisierung und Datenerhalt geprüft.
- [x] Installationspaket, Versionsangaben und Anleitungen konsistent.
- [x] Vorabpaket lokal vorbereitet; Veröffentlichung nur nach gesondertem Auftrag.
