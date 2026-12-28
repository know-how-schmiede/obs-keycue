# KeyCue OBS – Arbeitsanweisung für Codex

Repo: `obs-keycue`\
Anzeigename: **KeyCue OBS**\
OBS-Quelle: **Tastenkürzel-Overlay (KeyCue)**

## Auftrag

Entwickle ein natives OBS-Plugin für Screencasts und Tutorials. Die Quelle zeigt freigegebene Tastenkürzel und eine hinterlegte Bemerkung im Bild an, solange die zugehörige Anwendung aktiv und für diese Quelle ausgewählt ist. SolidCraft ist der erste Anwendungsfall. Nutze C++, CMake und das offizielle [OBS Plugin Template](https://github.com/obsproject/obs-plugintemplate). Die erste Zielplattform ist Windows x64. Dokumentiere die tatsächlich geprüfte OBS-Version und den Build.

## Bedienung in OBS

- Ein Dock bietet den gemeinsamen Kürzelkatalog als Tabelle mit **Programm**, **Tastenkürzel**, **Bemerkung**, **Freigabe** und **Anzahl im Lernlauf**. Die Tabelle ist nach Anwendung filterbar und sortierbar. Einträge lassen sich manuell hinzufügen, beschriften, aktivieren, deaktivieren und löschen.
- Jede Overlay-Quelle hat eine eigene Mehrfachauswahl **Programme**. Leite die auswählbaren Programme aus den eindeutigen Programm-IDs der Katalogzeilen ab, einschließlich Zeilen ohne Freigabe. Die Auswahl ist leer, bis der Anwender Programme auswählt. Nach der ersten erfassten oder manuell angelegten Zeile erscheint ein neues Programm automatisch in der Auswahl.
- Die Quelle ist wie jede OBS-Quelle in der Szene platzierbar. Einblenddauer pro Quelle einstellen, Standard sechs Sekunden. Bei mehreren Szenen mit unterschiedlichen Programmfiltern separate Quellinstanzen verwenden.
- Optionaler Testknopf im Dock zeigt einen ausgewählten Katalogeintrag als Vorschau. Der Lernmodus selbst erzeugt keine Einblendungen.

## Katalog und Anwendungserkennung

- Speichere den Katalog lokal als versioniertes JSON im OBS-Plugin-Konfigurationsverzeichnis. Nutze stabile interne Programm-IDs, frei editierbare Anzeigenamen und eine technische Zuordnung zur ausführbaren Datei. Unter Windows wird diese Zuordnung bei der Wahl eines offenen Fensters ermittelt. Ermögliche das erneute Zuordnen nach einer Änderung des Installationspfads.
- Ein Kürzel ist je Programm und kanonischer Tastenkombination eindeutig. Dasselbe Kürzel darf bei zwei Programmen verschiedene Bemerkungen haben. Speichere die ausgewählten Programm-IDs und die Anzeigedauer in den OBS-Quelleinstellungen. Nach dem Löschen des letzten Eintrags einer Anwendung darf ein verbliebener Verweis keine Meldung auslösen.
- Import und Export des gesamten Katalogs als JSON. Prüfe Schema, doppelte Schlüssel und Programmzuordnungen vor der Übernahme. Melde Konflikte und erhalte die vorhandenen Daten bei Fehlern. Speichere Änderungen atomar.
- Ermittle für Eingaben das Vordergrundfenster und dessen Anwendung. Filtere anhand der technischen Zuordnung. Wenn der Fokus nicht sicher ermittelt werden kann, unterdrücke das Ereignis. Fenstertitel können sich etwa beim Wechsel des CAD-Dokuments ändern.

## Lernmodus und Anzeige

1. Im Dock ein offenes Programm als Lernziel auswählen und den Probedurchlauf starten. Der aktive Lernstatus ist sichtbar. Erfasse ausschließlich Kürzel aus dem Lernziel. Der Filter der OBS-Quelle spielt beim Lernen keine Rolle.
2. Zeige eindeutige Kürzel mit Häufigkeit im aktuellen Lauf. Neu erlernte Zeilen starten deaktiviert. Erneutes Lernen erhält vorhandene Bemerkungen und Freigaben. Der Lauf kann beendet oder verworfen werden.
3. Im Aufnahmemodus muss die Vordergrundanwendung zur Programmauswahl der jeweiligen Quelle gehören und das exakte Kürzel in diesem Programm freigegeben sein. Die Anzeige besteht aus einzelnen Tastenkappen und der zugehörigen Bemerkung.
4. Bei einem neuen freigegebenen Kürzel ersetze die aktuelle Meldung und starte die Dauer erneut. Ein Wechsel des Vordergrundprogramms räumt die Anzeige sofort ab, auch wenn beide Programme ausgewählt sind. Setze dabei gehaltene Tasten zurück. Verwende eine monotone Zeitbasis.
5. Erfasse Keydown und Keyup. Ignoriere Autorepeat und einzelne Modifikatortasten. Halte die Modifikatoren in stabiler Reihenfolge. `Strg + Umschalt + S` darf weder `Strg + S` noch `S` auslösen. Nutze für nahezu gleichzeitig gedrückte normale Tasten ein kurzes Erkennungsfenster. Solange es offen ist, vermeide eine vorzeitige Einzelanzeige. Prüfe deutsches Tastaturlayout einschließlich AltGr.
6. Halte nur den für Kombinationen nötigen Tastenzustand im Arbeitsspeicher. Speichere keine eingegebenen Texte oder Rohereignisse. Verarbeite Eingaben nur, wenn Lernen oder Overlay-Anzeige aktiv ist.

## Umsetzungsreihenfolge

1. **Machbarkeit unter Windows.** OBS-Quelle registrieren und mit einer Testeinblendung starten. Einen Windows-Eingabeadapter erproben und prüfen, ob die Erfassung bei fremdem Fensterfokus zuverlässig und ohne Konflikt mit OBS oder anderen Plugins funktioniert. Raw Input ist der erste Kandidat. Den Adapter vom Kombinationskern trennen. OBS-UI und Rendering über dafür vorgesehene Threads ansprechen und Eingabeadapter beim Entladen sauber beenden.
2. **Anzeige mit Programmauswahl.** Gemeinsamen Katalog, Mehrfachauswahl, exakten Abgleich, Timer und Fokuswechsel implementieren. Mit zwei Anwendungen testen, bevor der Lernmodus hinzukommt.
3. **Lernmodus und Persistenz.** Editor, Lernlauf, Bestätigung und JSON-Import/-Export implementieren. Installation und einen vollständigen SolidCraft-Probedurchlauf dokumentieren.
4. **Linux prüfen.** Die wiederverwendbaren Teile plattformneutral halten. Eingabe und Fokus unter X11 und Wayland getrennt prüfen und den tatsächlich unterstützten Umfang dokumentieren.

## Abnahme

- Zwei Programme haben dasselbe freigegebene Kürzel mit verschiedenen Bemerkungen. Sind beide ausgewählt, bestimmt das aktive Programm die Meldung. Ist nur SolidCraft ausgewählt, bleibt das Overlay bei demselben Kürzel in Firefox leer.
- Neue Programme erscheinen aus dem Katalog automatisch in der Mehrfachauswahl. Zwei Quellinstanzen behalten unterschiedliche Auswahlen nach einem OBS-Neustart.
- Unbekannte, deaktivierte oder unvollständige Kombinationen und Autorepeat erscheinen nicht. Beim Fokuswechsel mit gehaltener Taste bleibt kein Tastenzustand hängen.
- Die Meldung verschwindet nach der eingestellten Dauer oder direkt beim Programmwechsel. Ein gültiges neues Kürzel ersetzt die Meldung und startet den Timer neu.
- Im Lernlauf werden wiederholte Kürzel zusammengeführt und Eingaben anderer Programme verworfen. Ein fehlerhafter Import lässt den bestehenden Katalog intakt.
- Stelle Build- und Installationsschritte sowie die Ergebnisse der real ausgeführten Tests in der README bereit. Verifiziere die Windows-Funktion mit einer echten OBS-Aufnahme.

## Erste Aufgabe für Codex

> Lies diese Arbeitsanweisung. Richte das native OBS-Plugin-Projekt im vorhandenen Repo ein und setze zuerst den Windows-Machbarkeitsnachweis um. Baue eine positionierbare Quelle und verifiziere mit zwei Anwendungen, dass ein Testkürzel nur beim passenden Vordergrundprogramm angezeigt wird. Prüfe die automatische Ausblendung und den Fokuswechsel. Dokumentiere den reproduzierbaren Build, die durchgeführten Tests und noch offene technische Befunde. Setze anschließend die nächsten Meilensteine in der angegebenen Reihenfolge um.
