# Benutzung für Einsteiger

**Status:** Geplanter Bedienablauf nach der CODEX-Arbeitsanleitung.
In Version 0.2.0 ist dieser vollständige Ablauf noch nicht verfügbar. Exakte Dock-Menüs,
Schaltflächen und Bilder werden nach der Umsetzung anhand der echten Oberfläche ergänzt.

## Verfügbarer Machbarkeitsstand 0.2.0

Quelle **Tastenkürzel-Overlay (KeyCue)** hinzufügen. In ihren Eigenschaften unter
**Programm A (EXE)** und optional **Programm B (EXE)** die ausführbaren Dateien
auswählen und die Bemerkungen eintragen. Im passenden Vordergrundprogramm löst
**Strg + Umschalt + F8** die Testeinblendung aus. Die Standarddauer beträgt 6000 ms.
Ein Programmwechsel leert sie sofort. Dies ist ein Testkürzel; frei verwaltbare
Katalogeinträge und die folgenden Bedienabläufe kommen in den nächsten Meilensteinen.

## 1. Katalog vorbereiten

Der Katalog ist die gemeinsame Liste deiner Tastenkürzel. Ein Eintrag gehört
immer zu einem Programm. Dasselbe Kürzel darf bei zwei Programmen verschiedene
Bemerkungen haben.

1. Öffne das spätere KeyCue-Dock in OBS.
2. Füge ein Programm hinzu, indem du eines seiner geöffneten Fenster auswählst.
   KeyCue soll die ausführbare Datei zuordnen; der Fenstertitel ist kein verlässliches Merkmal.
3. Lege eine Kombination und eine kurze Bemerkung an, etwa eine Erklärung ihrer Funktion.
4. Aktiviere die **Freigabe** nur für Einträge, die in deiner Aufnahme erscheinen sollen.

Die Tabelle soll **Programm**, **Tastenkürzel**, **Bemerkung**, **Freigabe**
und **Anzahl im Lernlauf** zeigen. Filtern und Sortieren erleichtern größere Listen.

## 2. Kürzel lernen

1. Wähle im Dock ein geöffnetes Programm als Lernziel, beispielsweise SolidCraft.
2. Starte den Lernlauf und wechsle in dieses Programm.
3. Führe die gewünschten Kombinationen in einem Testdokument aus.
   Eingaben in anderen Programmen sollen verworfen werden.
4. Beende den Lauf und kontrolliere die erkannten Kombinationen und Häufigkeiten.
5. Übernimm den Lauf oder verwirf ihn. Neu erlernte Einträge sollen zunächst
   deaktiviert bleiben; ergänze Bemerkungen und gib passende Einträge bewusst frei.

Während des Lernens soll das Overlay keine Meldungen erzeugen.
Ein weiterer Lernlauf soll bestehende Bemerkungen und Freigaben erhalten.

## 3. Overlay zur Szene hinzufügen

1. Wähle deine OBS-Szene.
2. Klicke bei **Quellen** auf **+** und später auf
   **Tastenkürzel-Overlay (KeyCue)**.
3. Erstelle eine neue Quelle und gib ihr einen verständlichen Namen.
4. Öffne ihre Eigenschaften. Wähle unter **Programme** die Anwendungen aus,
   deren Kürzel diese Quelle anzeigen darf. Anfangs ist nichts ausgewählt.
5. Stelle die Einblenddauer ein. Vorgesehen sind standardmäßig sechs Sekunden.
6. Platziere und skaliere die Quelle in der OBS-Vorschau wie andere Quellen.

Programme sollen nach ihrer ersten Katalogzeile automatisch in der Auswahl
erscheinen, auch wenn diese Zeile noch deaktiviert ist.

Für Szenen mit unterschiedlichen Programmfiltern separate Quellinstanzen anlegen.
Das erneute Verwenden derselben bestehenden Quelle teilt deren Einstellungen.

## 4. Aufnahme vorbereiten

1. Aktiviere das gewünschte Programm im Vordergrund.
2. Drücke ein dafür freigegebenes Kürzel.
3. Prüfe Tastenkappen und Bemerkung in der OBS-Vorschau.
4. Warte die Dauer ab: Die Meldung soll verschwinden.
5. Wechsle das Programm: Die Meldung soll sofort verschwinden.
6. Starte zunächst eine kurze Testaufnahme und sieh sie dir an.

Ein neues gültiges Kürzel soll die bisherige Meldung ersetzen und die Dauer neu
starten. Unbekannte oder deaktivierte Kürzel, Teilkombinationen und Autorepeat
sollen keine Einblendung auslösen. Eine Kombination wird immer exakt abgeglichen:
`Strg + Umschalt + S` ist ein anderer Eintrag als `Strg + S`.

## 5. Katalog sichern und übertragen

Exportiere den Katalog später als JSON-Datei. Beim Import sollen Schema,
doppelte Einträge und Programmzuordnungen geprüft werden. Ein fehlerhafter Import
darf den vorhandenen Katalog nicht verändern. Nach einem Rechnerwechsel oder
einem geänderten Installationspfad kann eine erneute EXE-Zuordnung nötig sein.

## Datenschutz

Vorgesehen ist die lokale Verarbeitung ausschließlich bei aktivem Lernen oder
aktiver Overlay-Anzeige. KeyCue soll keine eingegebenen Texte oder
Tastatur-Rohereignisse speichern. Katalogdateien enthalten nur die verwalteten
Programme, Kombinationen und Bemerkungen sowie notwendige Metadaten.
