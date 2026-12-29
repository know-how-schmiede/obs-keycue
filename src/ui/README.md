# Oberfläche

Qt-Katalog-Dock mit Editor, Lernbedienung, Import/Export und Fensterwahl.
OBS registriert es im UI-Thread unter Docks. Tabellenbearbeitung verwendet
stabile Programm-/Kombinationsidentitäten auch nach Sortierung.
Bedienung: [Benutzungsanleitung](../../docs/BENUTZUNG.md).

`overlay-renderer` berechnet und zeichnet die pro Quelle konfigurierbare
Ausrichtung, den kompakten Hintergrund sowie Innenränder. QImage-Rendering ist
unabhängig von OBS prüfbar; GPU-Texturen bleiben in der OBS-Anbindung.
