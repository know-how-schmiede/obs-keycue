# Katalogformat, Schema 1

Die Plugin-Version und die JSON-Schemaversion sind unabhängig. Der Katalog liegt
unter dem von OBS bereitgestellten Plugin-Konfigurationspfad als `catalog.json`.
Lokale absolute Rechnerpfade werden nicht im Repo gespeichert.

```json
{
  "schema_version": 1,
  "programs": [
    {"id": "mein-programm", "name": "Mein Programm", "executable": "c:/programme/mein-programm/app.exe"}
  ],
  "entries": [
    {"program": "mein-programm", "modifiers": 3, "keys": [83], "note": "Speichern unter", "enabled": false}
  ]
}
```

Programm-IDs bleiben beim Umbenennen und Neuzuordnen stabil. Anzeigename und
technischer EXE-Pfad sind getrennt. Pfade werden mit Schrägstrichen und
Kleinschreibung normalisiert. Nicht vorhandene Installationen erfordern eine
Neuzuordnung; ein nicht passender Vordergrundpfad erzeugt keine Meldung.

`modifiers` ist eine Bitmaske: Strg 1, Umschalt 2, Alt 4, Win 8, AltGr 16.
AltGr darf nicht gleichzeitig mit Strg/Alt gespeichert werden. `keys` enthält
Windows-Virtual-Key-Codes normaler Tasten in aufsteigender, eindeutiger Reihenfolge.
Beispiel: S = 83, F8 = 119. Keine Modifikatortasten in `keys` eintragen.

Schema, Datentypen, doppelte JSON-Schlüssel, doppelte Kombinationen je Programm,
fehlende/mehrdeutige Programmzuordnungen und ungültige Kombinationen werden vor
der Übernahme abgelehnt. Grenzen: 4 MiB, 500 Programme, 10000 Einträge, acht
normale Tasten je Kombination. Eine unbekannte Schemaversion wird nicht geraten.

Speicherung erfolgt mit `QSaveFile` ohne direktes Überschreiben als Rückfall.
Eine fehlgeschlagene atomare Ersetzung erhält die vorherige Datei. Quellenauswahlen
liegen getrennt im OBS-Quellenobjekt: `program.<stabile-id>` als boolescher Wert,
dazu `duration_seconds`. Alte oder gelöschte Programmverweise können ohne gültigen
Katalogeintrag keine Meldung auslösen.
