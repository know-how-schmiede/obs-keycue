# Installation für Einsteiger

## Was ist bereits verfügbar?

Version 0.4.0 enthält eine gebaute und in OBS 33.0.3 geprüfte Katalogquelle mit Dock und Lernmodus.
Das lokale Paket liegt nach dem Build unter `dist/obs-keycue`. Das Repo allein
installiert keine DLL. Für die Benutzung sind die C++-Build-Werkzeuge nicht erforderlich.

## Begriffe

- **OBS Studio:** Das Programm, mit dem du deine Aufnahme erstellst.
- **Plugin:** Eine Erweiterung für OBS. Unter Windows gehört dazu eine DLL-Datei.
- **Quelle:** Ein Element einer OBS-Szene, beispielsweise eine Bildschirmaufnahme
  oder später das KeyCue-Overlay.
- **Dock:** Ein Bedienfenster in OBS; bei KeyCue der Kürzelkatalog.

## Installation des gebauten Windows-Pakets

1. Prüfe in OBS unter **Hilfe → Über** die Version. Vergleiche sie mit der
   ausdrücklich getesteten OBS-Version in der README des Pakets. Eine bisher
   nur auf dem Entwicklungsrechner erkannte Version bedeutet keine Freigabe.
2. Sichere deine OBS-Konfiguration und einen vorhandenen KeyCue-Katalog.
3. Beende OBS, damit die Plugin-Dateien beim Kopieren nicht geladen sind.
4. Entpacke das Windows-x64-Paket. Bewahre die mitgelieferte Ordnerstruktur.
5. Installiere den Plugin-Ordner am für deine OBS-Installation ermittelten Ziel.
   Für eine gewöhnliche Windows-Installation empfiehlt die
   [offizielle OBS-Anleitung](https://obsproject.com/kb/plugins-guide)
   `C:\ProgramData\obs-studio\plugins`. Portable Installationen benötigen eine
   andere Zuordnung; ihren Ordner zuerst feststellen.
6. Starte OBS erneut. Beim Hinzufügen
   einer Quelle muss **Tastenkürzel-Overlay (KeyCue)** auswählbar sein.
   Öffne außerdem **Docks → KeyCue OBS – Version 0.4.0**.
7. Gehe nach der [Benutzungsanleitung](BENUTZUNG.md) vor. Eine leere
   Programmauswahl soll zunächst ein leeres Overlay ergeben.

Geprüfte native Paketstruktur für OBS 33:

```text
obs-keycue/
  obs-keycue.dll
  VERSION
  LICENSE
  data/
    locale/
      ...
```

OBS 33 verwendet die DLL direkt im Plugin-Unterordner. Die frühere
`bin/64bit`-Struktur ist ein Legacy-Layout. Nur DLL und Ressourcen derselben
Version zusammen verwenden.

## Installation mit dem Projektskript

Für den bestätigten Rechner ist das Ziel lokal gespeichert. Zuerst eine Vorschau:

```powershell
powershell -NoProfile -ExecutionPolicy RemoteSigned -File .\tools\install-plugin.ps1
```

Tatsächlich kopieren:

```powershell
powershell -NoProfile -ExecutionPolicy RemoteSigned -File .\tools\install-plugin.ps1 -Apply
```

Das Skript zeigt Quelle, Ziel und Version an, prüft Paket- gegen DLL-Version,
sichert ersetzte Dateien und verifiziert jede Kopie per SHA256. Unbeteiligte
Zieldateien bleiben erhalten. Eine noch geladene DLL verhindert den Vorgang;
die betreffende OBS-Instanz zuerst beenden. Vorschau und `-WhatIf` ändern kein Ziel.
Preview, Abbruch und Kopie wurden mit einem separaten Testziel geprüft.

## Wenn etwas nicht funktioniert

| Problem | Zuerst prüfen |
| --- | --- |
| KeyCue fehlt bei den Quellen | Gibt es bereits eine gebaute DLL? Richtiger Plugin-Ordner und Neustart? |
| Plugin lädt nicht | Windows-x64-Paket und tatsächlich getestete OBS-Version passend? |
| Quelle bleibt leer | Programm ausgewählt, Eintrag freigegeben, richtiges Programm im Vordergrund? |
| Nach einem Programmupdate keine Anzeige | Zeile im Dock wählen, **Programm / EXE ändern**, offenes Fenster neu zuordnen. |

Für die Fehlersuche das aktuelle OBS-Protokoll über **Hilfe → Protokolldateien**
ansehen. Keine eingegebenen Texte oder Tastatur-Rohdaten für Diagnosen sammeln.

## Aktualisieren und Entfernen

OBS beenden. Vor einer Aktualisierung Plugin und Katalog sichern, anschließend
nur die Dateien des Plugin-Pakets ersetzen. Zum Entfernen ausschließlich den
eindeutig zu KeyCue gehörenden Plugin-Ordner entfernen. Der Katalog soll dabei
erhalten bleiben; eine spätere Datenbereinigung ist ein eigener, bewusster Schritt.
Der Katalog liegt im OBS-Konfigurationsverzeichnis unter
`plugin_config/obs-keycue/catalog.json`. Bei einer regulären Windows-Installation
ist das üblicherweise `%APPDATA%/obs-studio`; portable Installationen verwenden
ihren eigenen Konfigurationsordner. Über **JSON exportieren** eine Sicherung anlegen.
Rücknahme des Plugin-Pakets wird im folgenden Paketmeilenstein geprüft.

## Selbst bauen

Einsteiger sollen später das fertige Paket verwenden können. Entwickler finden
Voraussetzungen und den aktuellen Stand unter [Build](BUILD.md).
