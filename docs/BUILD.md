# Build-Plan

## Aktueller Stand

Noch kein CMake-Projekt und kein Plugin-Code vorhanden. Ein Build ist in Version
0.1.0 nicht möglich. Zuerst E1–E4 aus [Entscheidungen](ENTSCHEIDUNGEN.md) klären.
Ein vorhandenes OBS 33.0.3 wurde erkannt, aber kein Zielbuild geprüft.

## Grundlage

Das [offizielle OBS-Plugin-Template](https://github.com/obsproject/obs-plugintemplate)
wird nach Lizenzklärung an einem konkreten Commit übernommen. Herkunft, Commit,
Lizenzhinweise und Anpassungen dokumentieren. Keine wechselnde Branch-Spitze
als alleinige Build-Referenz verwenden.

Für Windows nennt die
[Template-Dokumentation](https://github.com/obsproject/obs-plugintemplate/wiki/Build-System-Requirements)
Visual Studio 2022 und CMake; die genaue Toolchain und OBS-/Qt-Abhängigkeiten
werden bei der Integration passend zum geprüften OBS-Ziel festgelegt.

## Geplanter reproduzierbarer Ablauf

1. Lizenz und zugelassene lokale Testinstallation festhalten.
2. Build-Werkzeuge einrichten und tatsächliche Versionen protokollieren.
3. Template-Commit und Abhängigkeiten samt Prüfsummen festlegen.
4. C++-Plugin, OBS-Frontend-Anbindung und Qt-Dock konfigurieren.
5. VERSION in den Build einlesen und Metadaten synchronisieren.
6. Windows-x64 konfigurieren, bauen und relevante Kerntests ausführen.
7. DLL, Ressourcen und Herkunftshinweise in einem lokalen Paket sammeln.
8. Nach der Installationsfreigabe installieren und echte OBS-Prüfungen durchführen.

Die [offizielle Kurzanleitung](https://github.com/obsproject/obs-plugintemplate/wiki/Quick-Start-Guide)
beschreibt das Windows-Preset des Templates. Die konkreten Projektbefehle werden
erst nach Template-Übernahme hier eingetragen und durch einen echten Lauf verifiziert.

## Pro Build aufzeichnen

Plugin-Version und Git-Commit; Template-Commit; Windows-/Compiler-/CMake-Version;
OBS-SDK-/Qt-Version; Architektur und Konfiguration; vollständige Befehle;
Ergebnis der Tests und Paketpfad. Bei OBS-Tests zusätzlich OBS-Version und
Aufnahmenachweis festhalten. Rechnerpfade und Aufnahmen in `.local/` ablegen.
