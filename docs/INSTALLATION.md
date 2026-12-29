# Installation für Einsteiger

KeyCue OBS 0.8.0 ist eine Windows-x64-Vorabversion, geprüft mit OBS Studio 33.0.3
und Qt 6.11.1. Für andere OBS-Versionen besteht noch keine Kompatibilitätszusage.
Für die Benutzung brauchst du keine Visual Studio Build Tools und kein CMake.

## Fertiges Paket installieren

Bei einem veröffentlichten [GitHub-Release](https://github.com/know-how-schmiede/obs-keycue/releases)
das Windows-x64-ZIP und die zugehörige `.zip.sha256` unter **Assets** herunterladen.
Die automatisch angebotenen **Source code**-Archive enthalten Quelltext und sind
zum direkten Installieren ungeeignet. Ein lokal erstelltes Paket liegt im
Projekt unter `release/`.

1. Öffne in OBS **Hilfe → Über** und vergleiche die Version mit der obigen Angabe.
2. Sichere vorhandene OBS-Profile/Szenensammlungen und einen bisherigen
   KeyCue-Katalog. Bei bereits installiertem Dock **JSON exportieren** verwenden.
3. Beende OBS vollständig. Während einer Aufnahme oder eines Streams zuerst
   deren Ende abwarten. Die DLL darf beim Kopieren nicht geladen sein.
4. Entpacke `obs-keycue-0.8.0-windows-x64.zip` über **Alle extrahieren** in einen
   eigenen Ordner. Darin befinden sich `obs-keycue`, `docs` und `tools`.
5. Für die hier bestätigte reguläre Windows-Installation den gesamten Ordner
   **obs-keycue** nach **C:/ProgramData/obs-studio/plugins** kopieren.
   Bei einem Update die gleichnamigen Paketdateien ersetzen und eine alte Kopie sichern.
   Windows kann für diesen Ordner Administratorrechte verlangen.
6. Kontrolliere: Die Datei liegt direkt unter
   **C:/ProgramData/obs-studio/plugins/obs-keycue/obs-keycue.dll**.
   Keinen zusätzlichen zweiten obs-keycue-Unterordner und keinen bin/64bit-Ordner anlegen.
7. Starte OBS. Öffne **Docks → KeyCue OBS – Version 0.8.0**.
   Unter **Quellen → +** muss **Tastenkürzel-Overlay (KeyCue)** verfügbar sein.
8. Mit der [Benutzungsanleitung](BENUTZUNG.md) zuerst einen Lernlauf durchführen,
   Bemerkungen ergänzen und Zeilen bewusst freigeben. In einer neuen Quelle
   sind noch keine Programme ausgewählt; sie bleibt deshalb zunächst transparent.

Bei einer portablen OBS-Installation den tatsächlich verwendeten Plugin- und
Konfigurationsordner feststellen. Den oben bestätigten Rechnerpfad nicht
ungeprüft auf eine andere Installation übertragen.

## Optional: Skript mit Sicherung und Prüfung

Eine PowerShell im entpackten Paketordner beziehungsweise Repo öffnen.
Zuerst nur anzeigen, was kopiert würde:

```powershell
powershell -NoProfile -ExecutionPolicy RemoteSigned -File .\tools\install-plugin.ps1 -Destination "C:\ProgramData\obs-studio\plugins\obs-keycue"
```

Danach denselben Befehl mit **-Apply** ausführen:

```powershell
powershell -NoProfile -ExecutionPolicy RemoteSigned -File .\tools\install-plugin.ps1 -Destination "C:\ProgramData\obs-studio\plugins\obs-keycue" -Apply
```

Im eingerichteten Repo kann das bestätigte Ziel aus der ausgeschlossenen lokalen
Konfiguration gelesen werden. Im entpackten Paket ist `-Destination` ausdrücklich
anzugeben. Ohne `-Apply` sowie mit `-Apply -WhatIf` wird nichts am Ziel geändert.

Das Skript zeigt Quelle, Ziel und Version, prüft DLL- und Paketversion und
verifiziert Kopien mit SHA256. Ersetzte Dateien und `receipt.json` werden unter
`.local/install-backups` im Paket-/Repo-Ordner gesichert. Diesen Ordner aufbewahren.
Fremde Zieldateien und der getrennte OBS-Katalog bleiben erhalten. Geladene DLLs
und symbolische Verzeichnisverweise werden abgewiesen. Testdiagnose-Builds
sind auf die lokale Testinstallation beschränkt.

## Aktualisierung zurücknehmen

OBS beenden. Den vollständigen Pfad der Sicherungsquittung des gewünschten
Updates aus der Installationsausgabe verwenden. Zuerst Vorschau:

```powershell
powershell -NoProfile -ExecutionPolicy RemoteSigned -File .\tools\restore-plugin.ps1 -Receipt "VOLLSTAENDIGER_PFAD_ZUR_SICHERUNG\receipt.json"
```

Mit zusätzlichem **-Apply** werden die vorherigen Dateien hashgeprüft wiederhergestellt.
Nur durch dieses Update neu eingeführte Dateien werden aus dem Ziel in eine
weitere Sicherheitssicherung verschoben. Fremde Dateien bleiben bestehen.
Wurden installierte Dateien nachträglich verändert, bricht das Skript ab.
Der Katalog ist getrennt gespeichert und wird von dieser Rücknahme nicht geändert.
Seit Version 0.3.0 bleibt das Katalogschema 1 unverändert; ältere Versionen vor
0.3.0 verwenden diesen Katalog noch nicht.

Zum Entfernen OBS schließen und ausschließlich den KeyCue-Plugin-Ordner entfernen.
Die lokale Katalogdatei bleibt für eine spätere Neuinstallation erhalten.

## Logo und Projektverweis

Ab 0.8.0 ist das Logo direkt in der DLL enthalten. Zusätzliche Bildpfade oder
Downloads sind für die Anzeige nicht erforderlich. Das ZIP enthält unter
`images/` außerdem das Original-Logo und den Banner für die lokale README.
Im Dock, in den Editoren, in der Fensterwahl und in den Quelleigenschaften
steht ein anklickbarer Verweis auf die Know-How-Schmiede.

## Wo sind meine Daten?

Der Katalog liegt unter `plugin_config/obs-keycue/catalog.json` im
OBS-Konfigurationsverzeichnis, bei regulärem Windows-OBS üblicherweise
`%APPDATA%/obs-studio`. Portable Installationen nutzen einen eigenen Ordner.
Programm-Checkboxen und Dauer speichert OBS mit den Quellen der Szenensammlung.
Deshalb sowohl Katalog als auch OBS-Konfiguration sichern.
Ein Import ersetzt den gemeinsamen Katalog nach Prüfung; vorher exportieren.

## Fehler finden

| Problem | Prüfen |
| --- | --- |
| Quelle oder Dock fehlt | DLL-Pfad, entpackte Ordnerstruktur, vollständiger OBS-Neustart und passende x64-Version |
| Plugin lädt nicht | Tatsächlich getestete OBS-/Qt-Version, keine alte zweite DLL, aktuelles OBS-Protokoll |
| Overlay bleibt leer | Lernlauf beendet, Zeile freigegeben, Programm in der Quelle gewählt, Zielprogramm im Vordergrund |
| Programm fehlt in der Quellenauswahl | Mindestens eine Katalogzeile vorhanden? Eine Programmzuordnung allein reicht nicht. |
| Programmupdate änderte Pfad | Zeile/Programmfilter wählen, **Programm / EXE ändern**, offenes Fenster neu zuordnen |
| Nicht alle Spalten sichtbar | Dock vergrößern oder waagerecht scrollen |
| Kopieren gesperrt | Die OBS-Instanz mit geladener KeyCue-DLL zuerst vollständig schließen |

Das Protokoll ist unter **Hilfe → Protokolldateien** erreichbar. Keine eingegebenen
Texte oder Tastatur-Rohdaten für die Fehlersuche sammeln.
Entwickler finden den reproduzierten Build unter [BUILD.md](BUILD.md).
