# Installation für Einsteiger

## Was ist bereits verfügbar?

Version 0.1.1 enthält Quellcode, Build-Grundlage und separat geprüfte Kern-/Adaptertests.
**Ein installierbares Plugin gibt es noch nicht.** Das Herunterladen des Repos
fügt OBS deshalb noch keine Quelle hinzu. Die folgenden Schritte beschreiben
die vorgesehene Installation ab dem ersten tatsächlich gebauten Windows-Paket.
Sie werden bei dessen Fertigstellung mit dem konkreten Paket geprüft und ergänzt.

## Begriffe

- **OBS Studio:** Das Programm, mit dem du deine Aufnahme erstellst.
- **Plugin:** Eine Erweiterung für OBS. Unter Windows gehört dazu eine DLL-Datei.
- **Quelle:** Ein Element einer OBS-Szene, beispielsweise eine Bildschirmaufnahme
  oder später das KeyCue-Overlay.
- **Dock:** Ein Bedienfenster in OBS; bei KeyCue der geplante Kürzelkatalog.

## Geplanter Ablauf mit einem fertigen Paket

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
6. Starte OBS erneut. Sobald die Quelle implementiert ist, muss beim Hinzufügen
   einer Quelle **Tastenkürzel-Overlay (KeyCue)** auswählbar sein.
7. Gehe nach der [Benutzungsanleitung](BENUTZUNG.md) vor. Eine leere
   Programmauswahl soll zunächst ein leeres Overlay ergeben.

Vorgesehene Paketstruktur für die gewöhnliche Windows-Installation:

```text
obs-keycue/
  bin/
    64bit/
      obs-keycue.dll
  data/
    locale/
      ...
```

Das ist das geplante Ziel, noch kein vorhandenes Paket.
Die [OBS-Plugin-Anleitung](https://obsproject.com/kb/plugins-guide) erklärt die
Namens- und Ordneranforderungen. Nur DLL und Ressourcen derselben Version zusammen verwenden.

## Wenn etwas nicht funktioniert

| Problem | Zuerst prüfen |
| --- | --- |
| KeyCue fehlt bei den Quellen | Gibt es bereits eine gebaute DLL? Richtiger Plugin-Ordner und Neustart? |
| Plugin lädt nicht | Windows-x64-Paket und tatsächlich getestete OBS-Version passend? |
| Quelle bleibt leer | Programm ausgewählt, Eintrag freigegeben, richtiges Programm im Vordergrund? |
| Nach einem Programmupdate keine Anzeige | EXE-Zuordnung im späteren Katalogeditor neu setzen. |

Für die Fehlersuche das aktuelle OBS-Protokoll über **Hilfe → Protokolldateien**
ansehen. Keine eingegebenen Texte oder Tastatur-Rohdaten für Diagnosen sammeln.

## Aktualisieren und Entfernen

OBS beenden. Vor einer Aktualisierung Plugin und Katalog sichern, anschließend
nur die Dateien des Plugin-Pakets ersetzen. Zum Entfernen ausschließlich den
eindeutig zu KeyCue gehörenden Plugin-Ordner entfernen. Der Katalog soll dabei
erhalten bleiben; eine spätere Datenbereinigung ist ein eigener, bewusster Schritt.
Konkreter Katalogpfad und erprobte Rücknahmeschritte werden nach Implementierung ergänzt.

## Selbst bauen

Einsteiger sollen später das fertige Paket verwenden können. Entwickler finden
Voraussetzungen und den aktuellen Stand unter [Build](BUILD.md).
