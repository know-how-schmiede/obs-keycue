# Architektur

Kern, Windows-Adapter, OBS-Anbindung, Dock und JSON-Persistenz sind implementiert.
Runtime hält den gemeinsamen Katalog und die getrennten Quellzustände unter einem
Mutex. Dock und modale Dialoge laufen im OBS-UI-Thread; GPU-Texturen nur im Renderkontext.

| Bereich | Verantwortung |
| --- | --- |
| `src/obs/` | Modul laden/entladen, Quelle registrieren, Einstellungen und Rendering |
| `src/core/` | Kombinationen, Katalogmodell, Lernlauf und Anzeigezustand |
| `src/platform/windows/` | Native Eingaben, Vordergrundprogramm und EXE-Zuordnung |
| `src/ui/` | Qt-Dock, Katalogeditor, Fensterwahl und Import-/Exportdialoge |
| `data/` | Sprachdateien und benötigte Laufzeitressourcen |

## Eingaben und Threads

Der Windows-Adapter liefert abstrakte Tasten- und Fokusinformationen an den Kern.
Nach der Raw-Input-Gegenprobe ist ein nicht blockierender WH_KEYBOARD_LL-Hook
Standard. Er verändert und verschluckt keine Eingaben. Raw Input bleibt experimentell.

Der Kern kennt keine Fensterhandles, OBS-Objekte oder Qt-Widgets. Er verarbeitet
Keydown/Keyup, unterdrückt Wiederholungen und Modifikator-Einzelereignisse und
bildet kanonische Kombinationen. Ein kurzes, messbar getestetes Erkennungsfenster
verhindert vorzeitige Teilanzeigen bei mehreren normalen Tasten.

Eingabe-, OBS-Render- und UI-Verarbeitung nicht unkontrolliert vermischen.
Änderungen kontrolliert an den zuständigen Thread übergeben. Beim Entladen
Empfänger abmelden und Adapter vollständig beenden, bevor OBS-/UI-Ressourcen
freigegeben werden. Unsicherer Fokus bedeutet: keine Meldung.

## Daten und Quellen

Der gemeinsame Katalog enthält Programme mit stabiler ID, Anzeigename und
technischer Zuordnung sowie eindeutige Einträge je Programm und kanonischem Kürzel.
Die JSON-Struktur verwendet Schemaversion 1; siehe KATALOGFORMAT.md.
Ein Import wird vollständig validiert, bevor er den gültigen Katalog ersetzt;
Speicherung atomar ausführen. Doppelte JSON-Schlüssel ebenfalls erkennen.

Jede Quellinstanz besitzt ausgewählte Programm-IDs, Dauer und eigenen Anzeigezustand.
Programmauswahl aus allen vorhandenen Katalogzeilen ableiten. Ohne gültigen,
freigegebenen Treffer bleibt die Quelle transparent. Ein Programmverweis ohne
Katalogeintrag kann keine Anzeige auslösen.

Zeitpunkte werden monoton verglichen. Jeder Vordergrundprogrammwechsel leert
die Meldung und den gehaltenen Tastenzustand, auch zwischen zwei ausgewählten
Programmen. Nach einem Fokuswechsel bei gehaltenen Tasten wartet der Adapter auf
deren Freigabe, damit kein falscher Teiltreffer im neuen Programm entsteht.
Eine neue gültige Kombination ersetzt die laufende Meldung.

## Lernen und Datenschutz

Lernen ist eine eigene Sitzung mit Zielprogramm und aggregierten Häufigkeiten.
Die Sitzung kann verworfen werden; bestehende Freigaben und Bemerkungen bei
Übernahme erhalten. Neu erkannte Zeilen beginnen deaktiviert.
Provisorische Zeilen erscheinen bereits während des Lernens in der Tabelle und
in den abgeleiteten Programmoptionen. Der Lernlauf benötigt keine Overlay-Auswahl.
Übernahme speichert vor Veröffentlichung atomar; ein Schreibfehler erhält den Lauf.

Nur den für Kombinationen nötigen Tastenzustand im Speicher halten.
Keine Texte und keine Rohereignisse persistieren. Adapter deaktivieren, wenn
weder Lernen noch eine aktive Overlay-Quelle Eingaben benötigt.

## Darstellungsparameter

Jede OBS-Quelle speichert ihre Layoutwerte mit den Quelleinstellungen:
`canvas_width`, `canvas_height`, `padding_x`, `padding_y`, `fit_background`,
`keys_alignment`, `description_alignment` und `box_alignment`.
Die Quellfläche bleibt zwischen Treffern stabil. Nur der sichtbare Hintergrund
passt sich im kompakten Modus an; freie Bereiche sind transparent.
Die Dimensionen sind begrenzt, unbekannte Ausrichtungen fallen auf links zurück.
`overlay-renderer` berechnet Geometrie und rendert in ein QImage ohne OBS-Abhängigkeit.
Die OBS-Quelle kopiert den Stil unter eigenem Mutex und hält Dimensionen atomar;
GPU-Texturen werden ausschließlich im Renderpfad erstellt und freigegeben.
