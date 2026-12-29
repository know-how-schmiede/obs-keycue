# Benutzung für Einsteiger

Gilt für KeyCue OBS 0.8.0 unter Windows x64, geprüft mit OBS 33.0.3.

## 1. Dock öffnen und Programm wählen

1. Öffne SolidCraft mit einem leeren Testdokument.
2. Öffne in OBS **Docks → KeyCue OBS – Version 0.8.0**. Das Fenster lässt
   sich vergrößern oder andocken. Bei schmalem Dock zeigt die waagerechte
   Bildlaufleiste weitere Tabellenspalten.
3. Klicke **Offenes Fenster als Lernziel**. Wähle das SolidCraft-Fenster.
   Kontrolliere den angezeigten EXE-Pfad und bestätige mit **OK**.
4. Das Lernziel steht unter der Tabelle. Es ist unabhängig vom Programmfilter
   oben und von den ausgewählten Programmen einer Overlay-Quelle.

KeyCue speichert die ausführbare Datei, keinen Dokument- oder Fenstertitel.
Dasselbe Kürzel darf bei zwei Programmen verschiedene Bemerkungen besitzen.

Das K-Tastenlogo kennzeichnet das Dock, die Bearbeitungsdialoge und die
Fensterwahl. Die Quelleigenschaften zeigen es ebenfalls oberhalb der Einstellungen.
Ein Klick auf **Know-How-Schmiede** öffnet `https://know-how-schmiede.de/`
im Standardbrowser; beim Öffnen eines Dialogs erfolgt kein Website-Aufruf.
Die Versionsnummer steht weiterhin in der Dock-Titelzeile.

## 2. Kürzel lernen und freigeben

1. Klicke **Lernlauf starten**. Der Status meldet **LERNLAUF AKTIV**.
2. Wechsle zu SolidCraft und führe die gewünschten Kürzel aus. Verwende dafür
   ein Testdokument: Die Kürzel werden weiterhin normal an SolidCraft gesendet.
3. Kehre zum Dock zurück. Die Tabelle enthält eindeutige Kombinationen mit
   **Anzahl im Lernlauf**. Wiederholungen erhöhen die Zahl. Andere Programme
   werden ignoriert. Während des gesamten Lernlaufs bleiben die Overlays leer.
4. Klicke **Beenden und übernehmen**, um die Ergebnisse zu speichern, oder
   **Lernlauf verwerfen**, um den bisherigen Katalog unverändert zu behalten.
5. Neue Zeilen haben keine Freigabe. Markiere eine Zeile, klicke **Bearbeiten**,
   ergänze eine kurze **Bemerkung** und aktiviere **Für das Overlay freigeben**.
   Mit **OK** speichern. Alternativ Bemerkung doppelt anklicken und die
   Checkbox in der Spalte **Freigabe** bedienen.

Erneutes Lernen erhält vorhandene Bemerkungen und Freigaben. Häufigkeiten gehören
zum aktuellen beziehungsweise zuletzt übernommenen Lernlauf und werden nicht als
Tastaturprotokoll gespeichert. Ein nicht übernommener Lauf geht beim Beenden von OBS verloren.

## 3. Manuell bearbeiten

**Programm hinzufügen** öffnet Anzeigename und EXE-Pfad. Mit **Offenes Fenster
wählen** lässt sich der Pfad übernehmen. **Eintrag hinzufügen** legt danach eine
Kombination und Bemerkung an. Beispiel: **Strg + Umschalt + S**. Die Plus-Taste
als **Plus** schreiben, etwa **Strg + Plus**. Funktionstasten als **F8**, AltGr
als **AltGr + Q**. Neue Einträge sind zunächst deaktiviert.

Doppelte Kombinationen im selben Programm werden abgewiesen. Über **Programmfilter**
die Tabelle eingrenzen; eine Spaltenüberschrift sortiert. **Löschen** entfernt
ausgewählte Zeilen. Beim Löschen des letzten Eintrags verschwindet die Anwendung
aus der Quellenauswahl; Programmmetadaten bleiben für spätere Einträge erhalten.

Nach einem geänderten Installationspfad eine zugehörige Zeile oder einen
Programmfilter wählen und **Programm / EXE ändern** öffnen. Das offene Fenster
neu zuordnen. Die stabile Programm-ID und bestehende Zeilen bleiben erhalten.

## 4. Overlay in die Szene einfügen

1. Die OBS-Szene wählen. Bei **Quellen → +** die Quelle
   **Tastenkürzel-Overlay (KeyCue)** wählen.
2. Eine neue Quelle mit einem verständlichen Namen erstellen.
3. Unter **Programme** die gewünschten Anwendungen ausdrücklich ankreuzen.
   Anfangs ist nichts ausgewählt. Programme erscheinen nach ihrer ersten
   Katalogzeile, auch wenn diese noch nicht freigegeben ist.
4. **Einblenddauer (Sekunden)** einstellen, Standard sechs Sekunden.
5. Die transparente Quelle in der OBS-Vorschau verschieben und skalieren.
   Die Standardgröße beträgt 960 × 160 Pixel; unter **Darstellung** ist sie änderbar.

Für unterschiedliche Programmfilter getrennte Quellinstanzen erstellen.
Die Wiederverwendung einer bestehenden Quelle teilt deren Einstellungen.
Die Katalogdatei ist für alle Quellen gemeinsam.

## Darstellung einstellen

Die gewünschte KeyCue-Quelle doppelt anklicken und **Darstellung** öffnen.
Die Werte gelten nur für diese Quellinstanz und bleiben nach einem OBS-Neustart erhalten.

| Einstellung | Wirkung |
| --- | --- |
| **Quellfläche: Breite / Höhe (Pixel)** | Unabhängig einstellbarer Platzierungsbereich, Standard 960 × 160; kein festes Seitenverhältnis |
| **Tasten ausrichten** | Die gesamte Tastenreihe links, mittig oder rechts im Kasten anordnen |
| **Beschreibung ausrichten** | Beschreibung unabhängig von der Tastenreihe links, mittig oder rechts anordnen |
| **Hintergrund an Inhalt anpassen** | Hintergrund auf die breitere Zeile und die benötigte Höhe verkleinern; eine leere Beschreibung benötigt keine zusätzliche Zeile |
| **Kompakten Kasten in der Quellfläche ausrichten** | Bei angepasstem Hintergrund dessen Position links, mittig oder rechts wählen |
| **Innenrand horizontal / vertikal (Pixel)** | Abstand zwischen Inhalt und Kastenrand, jeweils für beide Seiten beziehungsweise oben/unten |

Für einen kompakten Kasten rechts **Hintergrund an Inhalt anpassen** einschalten
und alle drei Ausrichtungen auf **Rechts** setzen. Als Startwert eignen sich
20 Pixel horizontaler und 18 Pixel vertikaler Rand. Für eine mittige Anzeige die
Ausrichtungen auf **Zentriert** setzen. Tasten rechts und Beschreibung links sind
ebenfalls möglich.

Die Quellfläche bleibt als stabiler Platzierungsbereich erhalten. Nicht vom
kompakten Kasten belegte Bereiche sind transparent; dadurch springen OBS-Position
und Skalierung beim Wechsel unterschiedlich langer Einträge nicht. Bei fester
Hintergrundgröße wirkt die Kasten-Ausrichtung nicht, weil er die Quellfläche ausfüllt.
Die Breite begrenzt auch lange Beschreibungen; diese werden nötigenfalls mit
Auslassungspunkten gekürzt. Extrem große Ränder können den verfügbaren Textraum
verkleinern. Für mehr Platz Breite/Höhe erhöhen oder Ränder reduzieren.

Nach einer Änderung kann im Dock **Vorschau** für eine ausgewählte Zeile verwendet
werden. Ohne Vorschau oder passenden Tastentreffer bleibt die Quelle transparent.
Die Darstellungseinstellungen ändern keine Katalogeinträge oder Freigaben.

## 5. Vor der Aufnahme prüfen

1. Im Dock eine Zeile wählen und **Vorschau** klicken. Mindestens eine sichtbare
   Quelle muss das Programm ausgewählt haben. Die Vorschau verändert die
   gespeicherte Freigabe nicht und kann auch eine deaktivierte Zeile anzeigen.
2. Ins Zielprogramm wechseln und ein freigegebenes Kürzel drücken.
   Tastenkappen und Bemerkung erscheinen und verschwinden nach der Dauer.
3. Das Programm wechseln: Die Anzeige wird sofort geleert, auch zwischen zwei
   ausgewählten Anwendungen. Ein neues gültiges Kürzel ersetzt die Meldung.
4. Eine kurze Testaufnahme erstellen und ansehen.

Unbekannte oder deaktivierte Kürzel erzeugen keine Meldung. Kombinationen werden
exakt verglichen: **Strg + Umschalt + S** ist ein anderer Eintrag als **Strg + S**.
Einzelne Modifikatoren und Autorepeat lösen keine neue Meldung aus.
Beim Wechsel mit gehaltenen Tasten wartet der Adapter auf deren Freigabe.
Der physische Fokuswechsel mit dauerhaft gehaltener Taste ist noch ein offener Nachtest.

## 6. Sichern und importieren

**JSON exportieren** speichert den gesamten Katalog. **JSON importieren** ersetzt
ihn nach vollständiger Prüfung; vorher einen Export als Sicherung erstellen.
Schemafehler, doppelte Schlüssel, doppelte Einträge und mehrdeutige EXE-Zuordnungen
werden abgewiesen. Der gültige Katalog bleibt bei einem Fehler erhalten.
Nach einem Rechnerwechsel gegebenenfalls die EXE-Pfade neu zuordnen.
Bei einem beschädigten lokalen Katalog zeigt der Dock den Fehler; ein gültiger
Import sichert die beschädigte Originaldatei unter einem eigenen .invalid-Namen.

## Datenschutz und Grenzen

Eingaben werden lokal verarbeitet, solange ein Lernlauf oder eine sichtbare
Overlay-Quelle mit Programmauswahl aktiv ist. Es werden keine eingegebenen Texte
oder Tastatur-Rohereignisse gespeichert. Ein Katalog enthält nur gepflegte
Programme, Kombinationen und Bemerkungen. Titel dienen nur der momentanen Fensterwahl.

Getestet ist Windows x64 mit den in der README genannten Versionen. Andere OBS-
Versionen, erhöhte Zielanwendungen, weitere Tastaturlayouts und Linux sind keine
zugesagte Kompatibilität. Details und offene Nachtests stehen im Prüfplan.
