# Geplante Architektur

Kern und Windows-Adapter sind implementiert und isoliert geprüft. OBS-Anbindung
liegt als noch nicht gebauter Machbarkeitsstand vor; Dock und Persistenz fehlen.

| Bereich | Verantwortung |
| --- | --- |
| `src/obs/` | Modul laden/entladen, Quelle registrieren, Einstellungen und Rendering |
| `src/core/` | Kombinationen, Katalogmodell, Lernlauf und Anzeigezustand |
| `src/platform/windows/` | Native Eingaben, Vordergrundprogramm und EXE-Zuordnung |
| `src/ui/` | Qt-Dock, Katalogeditor, Fensterwahl und Import-/Exportdialoge |
| `data/` | Sprachdateien und benötigte Laufzeitressourcen |

## Eingaben und Threads

Der Windows-Adapter liefert abstrakte Tasten- und Fokusinformationen an den Kern.
Raw Input wird zuerst als Kandidat geprüft. Beobachtete Konflikte mit OBS oder
anderen Plugins entscheiden über die weitere Adapterwahl.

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
Die konkrete JSON-Struktur und Schemaversion mit den Persistenztests festlegen.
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

Nur den für Kombinationen nötigen Tastenzustand im Speicher halten.
Keine Texte und keine Rohereignisse persistieren. Adapter deaktivieren, wenn
weder Lernen noch eine aktive Overlay-Quelle Eingaben benötigt.
