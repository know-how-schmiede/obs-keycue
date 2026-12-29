# Oberfläche

Qt-Katalog-Dock mit Editor, Lernbedienung, Import/Export und Fensterwahl.
OBS registriert es im UI-Thread unter Docks. Tabellenbearbeitung verwendet
stabile Programm-/Kombinationsidentitäten auch nach Sortierung.
Bedienung: [Benutzungsanleitung](../../docs/BENUTZUNG.md).

`overlay-renderer` berechnet und zeichnet die pro Quelle konfigurierbare
Ausrichtung, den kompakten Hintergrund sowie Innenränder. QImage-Rendering ist
unabhängig von OBS prüfbar; GPU-Texturen bleiben in der OBS-Anbindung.

`branding` stellt Fenstericon, sichtbare Kopfzeile und den festen HTTPS-Verweis
zur Know-How-Schmiede bereit. Das PNG ist über `keycue_branding.qrc` in die DLL
eingebettet, sodass keine Bilddatei nachgeladen werden muss. Quelleigenschaften
nutzen dieselbe Ressource über OBS-Richtext. Linkfarben berücksichtigen die beim
Erstellen aktive helle/dunkle Palette. [Bilddateien und Prompts](../../images/README.md).
