# Prüfplan und Ergebnisse

Stand: 2026-12-29, Projektversion 0.3.0.
**Offen** bedeutet nicht ausgeführt; ein Plan ersetzt keinen Testnachweis.

## Ausgeführte Bestandsprüfung

| Prüfung | Ergebnis |
| --- | --- |
| Repository | Initial-Commit a11c4ea; ursprünglich kein Plugin-Code oder Build-System |
| Windows | x64, Betriebssystemversion 10.0.26300.0 laut .NET-Abfrage |
| OBS | 33.0.3 tatsächlich gestartet; Quelle und Hook geladen; Qt 6.11.1 zur Laufzeit |
| SolidCraft | Laufender Prozess, Produktversion 0.76.0 |
| Firefox | Installierte Version 162.0.2 laut Registry; kein Funktionstest |
| Build-Werkzeuge | CMake 4.5.2, Build Tools 2022 17.14.47, MSVC 19.44.35230.0, SDK 10.0.26100.0 |
| Native CMake-Konfiguration | Windows-x64-Konfiguration, Build, CTest und Paketbereitstellung bestanden |
| Build-Abhängigkeiten | OBS 33.0.3 und OBS-/Qt-Windows-Pakete 2026-10-23 geladen, SHA256 bestanden |
| C++-Kern | 36 Prüfungen auch über natives CTest bestanden |
| Windows-Adapter | 45 isolierte Lebenszyklus-/Konfliktprüfungen auch über natives CTest bestanden |
| Katalog und Atomarität | 34 Prüfbedingungen: Schema/Typen, Duplikate, Programmzuordnung, Parser, Roundtrip und gesperrter Dateiaustausch bestanden |
| Native DLL | Gegen OBS 33.0.3 / Qt 6.11.1 gelinkt und in OBS geladen |
| PowerShell | Direkter Skriptstart durch lokale Richtlinie blockiert; Projektprüfung mit prozessbezogenem RemoteSigned-Aufruf |
| Projektstruktur | `tools/check-project.ps1`: Struktur, Version, Markdown-Verweise, PowerShell-Syntax bestanden |
| Whitespace | `git diff --check` vor Versionscommit |

## Automatisierte Kernprüfungen ab Implementierung

| ID | Fall und erwartetes Ergebnis | Status |
| --- | --- | --- |
| K01 | Identische Kürzel in zwei Programmen liefern jeweils ihre Bemerkung. | Kern bestanden; OBS offen |
| K02 | Leere/falsche Programmauswahl, unbekannte/deaktivierte Einträge: keine Meldung. | Kern bestanden; OBS offen |
| K03 | Strg+Umschalt+S löst weder Strg+S noch S aus; mehrere normale Tasten erzeugen keinen vorzeitigen Teiltreffer. | Kern bestanden; echte Eingabe offen |
| K04 | Autorepeat und einzelne Modifikatoren bleiben ohne Meldung; Keyup löst Zustand korrekt auf. | Kern bestanden; echte Eingabe offen |
| K05 | Monotone Zeit: Meldung läuft ab; neue gültige Kombination ersetzt und startet neu. | Kern bestanden; OBS offen |
| K06 | Fokuswechsel/unsicherer Fokus leert Meldung und gehaltene Tasten, auch zwischen ausgewählten Programmen. | Kern-Reset bestanden; Windows-/OBS-Ablauf offen |
| K07 | Letzter Katalogeintrag gelöscht: alter Programmverweis erzeugt keine Meldung. | Kern bestanden; Editor offen |
| K08 | Lernlauf zählt eindeutige Kombinationen nur im Zielprogramm; keine Overlay-Ausgabe. | Zählung im Kern bestanden; Integration offen |
| K09 | Neue Lernzeilen deaktiviert; erneutes Lernen erhält Bemerkung/Freigabe; Verwerfen lässt Katalog unverändert. | Kern bestanden; Dock offen |
| K10 | Ungültiges Schema, doppelte JSON-Schlüssel/Einträge und fehlerhafte Zuordnungen: Import ohne Änderung ablehnen. | Backend bestanden; Editorbedienung folgt |
| K11 | Speicherausfall vor atomarem Austausch lässt bestehende gültige Datei intakt. | Windows-Dateisperre: Austausch scheitert, alte Datei bytegleich erhalten |
| K12 | Export/Import erhält gültige Daten; unbekannte Schemaversion wird kontrolliert behandelt. | Backend bestanden; Bedienung folgt |
| K13 | Modifikatorreihenfolge und deutsches Layout einschließlich AltGr ergeben eindeutige Kombinationen. | Kanonisierung im Kern bestanden; echtes Layout offen |

## Reale Windows-/OBS-Prüfungen

| ID | Fall und Nachweis | Status |
| --- | --- | --- |
| W01 | Windows-x64-Build mit festgelegten Abhängigkeiten; Befehle und Build-Metadaten notiert. | Bestanden |
| W02 | Quelle lädt, ist positionierbar, transparent und zeigt lesbare Tastenkappen mit Bemerkung. | Bestanden; auch im aufgezeichneten Video |
| W03 | SolidCraft/Firefox: gleiches Kürzel, getrennte Bemerkungen; falsche Anwendung bleibt leer. | Bestanden mit Strg+Umschalt+F8 |
| W04 | Wechsel mit gehaltener Taste, zwei gewählte Programme, Fokusverlust: sofort leer, kein hängender Zustand. | Offen |
| W05 | Standarddauer sechs Sekunden; Änderung pro Quelle; neue Kombination startet Dauer neu. | Bestanden mit 2/6 Sekunden, F8/F9 ersetzt und startet neu |
| W06 | Zwei Quellen: unterschiedliche Auswahlen bleiben nach OBS-Neustart erhalten. | Bestanden mit verschiedenen booleschen Programm-IDs und Dauern |
| W07 | Neues Programm aus deaktivierter/manueller/gelernter Zeile erscheint in der Programmauswahl. | Offen |
| W08 | Vollständiger SolidCraft-Lernlauf, Bestätigen/Verwerfen, Tabelle, EXE-Neuzuordnung. | Offen |
| W09 | Raw-Input-Konflikte, OBS-Hotkeys, Keydown/Keyup, deutsches AltGr und mehrere normale Tasten prüfen. | Konfliktfixture bestanden; OBS/echte Eingabe offen |
| W10 | OBS beenden/Plugin entladen ohne laufenden Adapter; inaktive Quellen und beendetes Lernen verarbeiten keine Eingaben. | Adapter und reguläres OBS-Entladen bestanden; Lernintegration offen |
| W11 | Kurze echte OBS-Aufnahme zeigt Treffer, Negativfall, Fokuswechsel und Ablauf; Datei lokal sichten. | Aufnahme 6,833 s mit Treffer/Ablauf per Frames geprüft; Filter/Fokus separat per PNG geprüft |
| W12 | Paket installieren/aktualisieren/zurücknehmen; Katalog bleibt erhalten. | Vorschau/WhatIf, Kopie, Fremdfile-Erhalt und Schutz geladener DLL bestanden; Rücknahme/Katalogmigration offen |

## Linux

L01: Kernbuild unter Linux. L02: X11-Adapter und Fokus. L03: Wayland gesondert.
Alle offen; keine Linux-Testumgebung in diesem Schritt geprüft.

## Nachweis je Testlauf

Datum, Prüffall, Plugin-Version, Git-Commit, Build-Konfiguration, tatsächliche
OBS-Version, Umgebung und Ergebnis dokumentieren. Bei Fehlern Reproduktion und
offenen Nachtest festhalten. Aufnahme, Logs und lokale Pfade ausschließlich unter
`.local/` ablegen; keine Tastatur-Rohdaten protokollieren.
