# Prüfplan und Ergebnisse

Stand: 2026-12-29, Projektversion 0.8.0.
**Offen** bedeutet nicht ausgeführt; ein Plan ersetzt keinen Testnachweis.

## GitHub-Release-Werkzeuge – Nachtrag zu 0.8.0

- 22 isolierte Prüfungen unter Windows PowerShell 5 bestanden: Version/Tag,
  annotierter Tag, Commit-Zuordnung, Vorab-/stabile Klassifikation, aktueller
  Timeline-Abschnitt, schreibfreie Vorprüfung und sauberer Checkout.
- ZIP-Fixtures: SHA256-Fehler, veränderte Manifest-Datei, nicht gelistete Datei,
  Diagnose-Build, doppelte/unsichere Archivpfade und `.local`-Dateien abgewiesen.
  Testdateien sind ausdrücklich keine installierbaren Plugins; keine GitHub-Aufrufe.
- Vorhandenes echtes Windows-ZIP 0.8.0 erfolgreich mit neuem Verifikator geprüft:
  SHA256, alle 29 Manifest-Dateien, Pflichtressourcen, Version und Commit `90262c8`.
- Workflow mit lokalem, SHA256-geprüftem actionlint 1.7.12 ohne Befund geprüft.
- Neuen Paketlauf mit der echten 0.8.0-DLL in eigenem Testordner ausgeführt:
  Verifikator bestanden, SHA256-Datei mit LF ohne CR. Ein zweiter Paketlauf
  wird vor dem Staging abgewiesen; ZIP-Hash und Zahl der Staging-Ordner unverändert.
- Offen: erster Windows-Runner-Build auf GitHub, Artefaktübernahme im Linux-Job
  sowie real angelegter Release-Entwurf. Push und öffentliche Veröffentlichung
  sind nicht Teil der lokalen Prüfungen. Keine zusätzliche OBS-Abnahme behauptet.

## Branding 0.8.0

- Sechs native CTest-Programme bestanden: 36 Kern-, 45 Adapter-, 35 Katalog-,
  35 Dock-, 40 Render- und 31 Branding-Prüfbedingungen.
- Branding: Qt-Ressource dekodierbar, transparenter Außenbereich, quadratischer
  Master, exakte Ausgabegrößen 16/24/32/48/64 Pixel, Fenstericon und Kopfzeilen.
- Fester HTTPS-Link und Zurückweisen fremder Ziele mit lokalem URL-Handler
  geprüft; kein echter Browseraufruf im Test. Helle/dunkle Linkfarben geprüft.
- Dock, Programmeditor, Fensterwahl und Quelleigenschaften in isoliertem
  OBS 33.0.3 sichtbar geprüft: Logo und lesbarer cyanfarbener Projektlink.
  Programmeditor/Fensterwahl zeigen das K-Icon auch in der Windows-Titelzeile.
  Alle Testdialoge ohne Datenänderungen geschlossen.
- Code-Commit `90262c8` als normalen Build ohne Testdiagnose installiert;
  zehn Dateien hashgleich. Reguläres OBS nach Prüfung inaktiver Ausgaben normal
  beendet und neu gestartet. Protokoll bestätigt 0.8.0 und Qt 6.11.1;
  Dock-Menü zeigt ebenfalls Version 0.8.0.
- Isolierte Instanz normal beendet, ihre Moduleinstellung bytegleich
  zurückgesetzt. Eingabeadapter laut Protokoll beendet. Die bereits bekannte
  einzelne nicht zugeordnete OBS-Allokation beim Beenden bleibt ungeklärt.
- Windows-ZIP entpackt: 29 Manifest-Dateien hashgleich, ZIP-SHA256 korrekt;
  Logo, Banner, Bildherkunft und Einsteigeranleitungen enthalten. Build-Metadaten
  bestätigen Version 0.8.0, Code-Commit `90262c8` und Testdiagnose OFF.

## Ausgeführte Bestandsprüfung

| Prüfung | Ergebnis |
| --- | --- |
| Repository | Initial-Commit a11c4ea; ursprünglich kein Plugin-Code oder Build-System |
| Windows | x64, Betriebssystemversion 10.0.26300.0 laut .NET-Abfrage |
| OBS | 33.0.3 tatsächlich gestartet; Quelle und Hook geladen; Qt 6.11.1 zur Laufzeit |
| SolidCraft | Laufender Prozess, Produktversion 0.76.0 |
| Firefox | Installierte Version 162.0.2 laut Registry; Zwei-Anwendungs- und Lernziel-Gegenprobe bestanden |
| Build-Werkzeuge | CMake 4.5.2, Build Tools 2022 17.14.47, MSVC 19.44.35230.0, SDK 10.0.26100.0 |
| Native CMake-Konfiguration | Windows-x64-Konfiguration, Build, CTest und Paketbereitstellung bestanden |
| Build-Abhängigkeiten | OBS 33.0.3 und OBS-/Qt-Windows-Pakete 2026-10-23 geladen, SHA256 bestanden |
| C++-Kern | 36 Prüfungen auch über natives CTest bestanden |
| Windows-Adapter | 45 isolierte Lebenszyklus-/Konfliktprüfungen auch über natives CTest bestanden |
| Katalog und Atomarität | 35 Prüfbedingungen: Schema/Typen, Duplikate, Programmzuordnung, Parser, Roundtrip und gesperrter Dateiaustausch bestanden |
| Native DLL | Gegen OBS 33.0.3 / Qt 6.11.1 gelinkt und in OBS geladen |
| PowerShell | Direkter Skriptstart durch lokale Richtlinie blockiert; Projektprüfung mit prozessbezogenem RemoteSigned-Aufruf |
| Projektstruktur | `tools/check-project.ps1`: Struktur, Version, Markdown-Verweise, PowerShell-Syntax bestanden |
| Whitespace | `git diff --check` vor Versionscommit |

## Automatisierte Kernprüfungen ab Implementierung

| ID | Fall und erwartetes Ergebnis | Status |
| --- | --- | --- |
| K01 | Identische Kürzel in zwei Programmen liefern jeweils ihre Bemerkung. | Kern und OBS bestanden |
| K02 | Leere/falsche Programmauswahl, unbekannte/deaktivierte Einträge: keine Meldung. | Kern und OBS bestanden |
| K03 | Strg+Umschalt+S löst weder Strg+S noch S aus; mehrere normale Tasten erzeugen keinen vorzeitigen Teiltreffer. | Kern bestanden; Mehrtastenkombination ohne Teiltreffer und einzelner Modifikator über Windows-Eingabe geprüft; physisches Autorepeat offen |
| K04 | Autorepeat und einzelne Modifikatoren bleiben ohne Meldung; Keyup löst Zustand korrekt auf. | Kern bestanden; Mehrtastenkombination ohne Teiltreffer und einzelner Modifikator über Windows-Eingabe geprüft; physisches Autorepeat offen |
| K05 | Monotone Zeit: Meldung läuft ab; neue gültige Kombination ersetzt und startet neu. | Kern und OBS bestanden |
| K06 | Fokuswechsel/unsicherer Fokus leert Meldung und gehaltene Tasten, auch zwischen ausgewählten Programmen. | Kern-Reset und einfacher OBS-Fokuswechsel bestanden; physisch gehaltene Taste offen |
| K07 | Letzter Katalogeintrag gelöscht: alter Programmverweis erzeugt keine Meldung. | Kern und Dock-Bedienprüfung bestanden |
| K08 | Lernlauf zählt eindeutige Kombinationen nur im Zielprogramm; keine Overlay-Ausgabe. | Kern und realer SolidCraft-Lernlauf mit Firefox-Gegenprobe bestanden |
| K09 | Neue Lernzeilen deaktiviert; erneutes Lernen erhält Bemerkung/Freigabe; Verwerfen lässt Katalog unverändert. | Kern, Dock und reale Übernahme/Verwerfen bestanden |
| K10 | Ungültiges Schema, doppelte JSON-Schlüssel/Einträge und fehlerhafte Zuordnungen: Import ohne Änderung ablehnen. | Backend und Dock-Bedienprüfung bestanden |
| K11 | Speicherausfall vor atomarem Austausch lässt bestehende gültige Datei intakt. | Windows-Dateisperre: Austausch scheitert, alte Datei bytegleich erhalten |
| K12 | Export/Import erhält gültige Daten; unbekannte Schemaversion wird kontrolliert behandelt. | Backend und Dock-Bedienprüfung bestanden |
| K13 | Modifikatorreihenfolge und deutsches Layout einschließlich AltGr ergeben eindeutige Kombinationen. | Kern und AltGr+Q über Windows-Eingabe bestanden; vollständige physische Layoutmatrix offen |

## Reale Windows-/OBS-Prüfungen

| ID | Fall und Nachweis | Status |
| --- | --- | --- |
| W01 | Windows-x64-Build mit festgelegten Abhängigkeiten; Befehle und Build-Metadaten notiert. | Bestanden |
| W02 | Quelle lädt, ist positionierbar, transparent und zeigt lesbare Tastenkappen mit Bemerkung. | Bestanden; auch im aufgezeichneten Video |
| W03 | SolidCraft/Firefox: gleiches Kürzel, getrennte Bemerkungen; falsche Anwendung bleibt leer. | Bestanden mit Strg+Umschalt+F8 |
| W04 | Wechsel mit gehaltener Taste, zwei gewählte Programme, Fokusverlust: sofort leer, kein hängender Zustand. | Offen |
| W05 | Standarddauer sechs Sekunden; Änderung pro Quelle; neue Kombination startet Dauer neu. | Bestanden mit 2/6 Sekunden, F8/F9 ersetzt und startet neu |
| W06 | Zwei Quellen: unterschiedliche Auswahlen bleiben nach OBS-Neustart erhalten. | Bestanden mit verschiedenen booleschen Programm-IDs und Dauern |
| W07 | Neues Programm aus deaktivierter/manueller/gelernter Zeile erscheint in der Programmauswahl. | Ableitung/Entfernen letzter Zeile in Dock-/Kernprüfungen bestanden; realer JSON-Import einer deaktivierten neuen Programmzeile ergänzt Checkbox sofort und lässt sie ungewählt |
| W08 | Vollständiger SolidCraft-Lernlauf, Bestätigen/Verwerfen, Tabelle, EXE-Neuzuordnung. | Fensterwahl, Start/Übernahme über OBS-Dock bestanden; Verwerfen bytegleich über Runtime geprüft; Editor/Neuzuordnung zusätzlich in Qt-Tests |
| W09 | Raw-Input-Konflikte, OBS-Hotkeys, Keydown/Keyup, deutsches AltGr und mehrere normale Tasten prüfen. | Konfliktfixture, AltGr und mehrere normale Tasten über Windows-Eingabe bestanden; physische Eingabe/Autorepeat und vollständiger Hotkey-/Plugin-Mix offen |
| W10 | OBS beenden/Plugin entladen ohne laufenden Adapter; inaktive Quellen und beendetes Lernen verarbeiten keine Eingaben. | Adapter und reguläres OBS-Entladen bestanden; Lernintegration aktiv/inaktiv geprüft |
| W11 | Kurze echte OBS-Aufnahme zeigt Treffer, Negativfall, Fokuswechsel und Ablauf; Datei lokal sichten. | Aufnahme 6,833 s mit Treffer/Ablauf per Frames geprüft; Filter/Fokus separat per PNG geprüft |
| W12 | Paket installieren/aktualisieren/zurücknehmen; Katalog bleibt erhalten. | 36 Vorschau-/WhatIf-/Update-/Rücknahme-/Konfliktprüfungen bestanden; Katalog bytegleich, Schema weiterhin 1 |

## Linux

L01: Kernbuild unter Linux. L02: X11-Adapter und Fokus. L03: Wayland gesondert.
Linux-Crossbuild mit Zig und 36 Prüfungen unter Ubuntu/WSL bestanden. X11- und
Wayland-Verbindungen sowie RECORD/XInput und aktive-Fenster-Eigenschaft lesend
geprüft. Kein nativer Linux-CMake-/OBS-Build, keine Eingabe- oder Desktop-Abnahme.
Siehe [Linux-Bewertung](LINUX.md).

## Nachweis je Testlauf

Datum, Prüffall, Plugin-Version, Git-Commit, Build-Konfiguration, tatsächliche
OBS-Version, Umgebung und Ergebnis dokumentieren. Bei Fehlern Reproduktion und
offenen Nachtest festhalten. Aufnahme, Logs und lokale Pfade ausschließlich unter
`.local/` ablegen; keine Tastatur-Rohdaten protokollieren.

## Lernintegration 0.4.0

Vier native Testsuiten bestanden, darunter 31 Qt-Dock-Bedienprüfungen.
In eigener OBS-Instanz mit SolidCraft-Testdokument: zweimal Strg+Umschalt+F8 und
einmal F10 gezählt. Firefox-F11 verändert die Zähler nicht. Lernen bleibt ohne
Overlay-Ausgabe und arbeitet unabhängig von der Quellenauswahl. Übernahme erhält
bestehende Notiz/Freigabe; neue F10-Zeile bleibt deaktiviert. Verwerfen lässt
die Datei bytegleich. AltGr+Q als Modifikator 16 / Taste 81 erkannt.
Dock unter Docks geöffnet, Version 0.4.0 im Titel, Fensterwahl und zweiter
Lernlauf mit Start/Übernahme über sichtbare Schaltflächen bestanden.
Die Testdiagnose ist nur im lokalen Testbuild vorhanden.

## Paket- und Aufnahmeprüfung 0.5.0

Normaler Build mit `test_diagnostics: false`, zentraler DLL-/Paketversion und
Compiler-/SDK-/Qt-Metadaten. Vier CTest-Suiten weiter bestanden. 36 zusätzliche
Installationsprüfungen mit eigenen temporären Zielen bestanden. Rücknahme
stellt ältere Bytes wieder her, sichert neu eingeführte Dateien und erhält
fremde Dateien sowie den getrennten Katalog. Veränderte Zieldateien führen zum Abbruch.

Neuen gelernten F10-Eintrag direkt im OBS-Dock beschriftet und freigegeben.
Echte Aufnahme: 4,233 s, H.264 1280 × 720, nur Overlay-Szene und keine Desktop-/
Mikrofoneingänge. Video bei 0,6 s zeigt die Lernbemerkung, bei 4,1 s schwarz.
Quellen-PNGs während derselben Aufnahme: Treffer, Fokuswechsel leer,
Firefox-Filter leer, erneuter CAD-Treffer und Timerablauf leer.
Strg+Umschalt+F8+F9 erzeugt keinen vorzeitigen F8/F9-Teiltreffer; einzelne
Strg-Taste bleibt leer. Physische Dauertaste/Autorepeat bleiben offen.

Ein fremdes Advanced-Masks-Plugin der Testkopie löst einen Startfehler aus;
KeyCue selbst lädt und arbeitet. Dies ist kein Nachweis eines umfassenden Plugin-Mix.

## Abschließende Grenzen

Build 0.6.0 ohne Testdiagnose: alle vier CTest-Suiten und 37 zusätzliche
Installations-/Rücknahme-/Konfliktprüfungen bestanden.

Offen bleiben der physische Fokuswechsel mit dauerhaft gehaltener Taste,
physisches Autorepeat, die vollständige deutsche Layoutmatrix sowie ein
erweiterter Mix von Drittanbieter-Plugins. Eine eigene OBS-Testinstanz meldet
beim Beenden eine nicht zugeordnete OBS-Speicherallokation; die Herkunft ist
nicht isoliert. Adapter-Stopp ist im Protokoll bestätigt. Dies bleibt ein
Nachtest und keine zugesagte fehlerfreie Dauerlast-/Entladeabnahme.
Keine stabile Version 1.0 und kein Linux-Plugin freigegeben.

## Installierter Abschlussstand 0.6.0

- Reguläres OBS vor dem Update ohne Stream, Aufnahme oder virtuelle Kamera geprüft
  und regulär beendet. Benutzerprofile und Szenensammlungen nicht bearbeitet.
- Paket am bestätigten Windows-Ziel installiert, alle zehn Dateien hashgeprüft.
  Build-Metadaten beziehen sich auf Code-Commit `349b62c`; Testdiagnose ist aus.
- Reguläres OBS neu gestartet: Protokoll meldet KeyCue 0.6.0 und Qt 6.11.1;
  Menü **Docks → KeyCue OBS - Version 0.6.0** vorhanden. Keine Ausgabe gestartet.
- In eigener Testinstanz neuen Katalog über den echten Dateidialog importiert:
  deaktivierte Zeile ergänzt das neue Programm ohne OBS-Neustart in den
  Quelleigenschaften; die Checkbox bleibt ausdrücklich ungewählt.
  Nachweis lokal unter `.local/integration/v6-new-program-properties.txt`.
- Eigene Testinstanz regulär beendet; temporäre Testzeile und vorübergehende
  Deaktivierung eines fremden Plugins nur in der Testkopie zurückgenommen.

## Layoutprüfung 0.7.0

- Alle fünf CTest-Programme bestanden: 36 Kern-, 45 Adapter-, 35 Katalog-,
  31 Dock- und 40 Render-Geometrie-/Pixelprüfbedingungen. Separater Windows-
  Renderer-Lauf mit sechs Beispielbildern umfasst 47 Prüfbedingungen.
- Sieben Layouts in echter OBS-Quelle mit leerem, eigenem Firefox-Testprofil
  geprüft: bisherige Fläche, mittig, rechts, getrennte Ausrichtungen, kompakter
  Kasten, vergrößerte Ränder und unabhängige Fläche 640 × 220.
- PNG-Pixelanalyse: linke Kante der Tasten bei x=20; rechte Kante bei x=940;
  mittige Reihe um x=480. Kompakter Hintergrund 357 × 133 am rechten Rand,
  nach größeren Rändern 397 × 153. Freie Bereiche sind transparent.
- In den Quelleigenschaften die neuen Controls und Werte gelesen. Zwei Quellen
  mit unterschiedlichen acht Layoutfeldern nach regulärem Neustart verglichen:
  alle Werte erhalten; der erneut gerenderte Screenshot ist bytegleich.
- Echte Aufnahme 1,633 s, H.264 1280 × 720: Einzelbild bei 0,4 s zeigt den
  kompakten Kasten, bei 1,4 s ist das Bild leer. Nur eigene Overlay-Szene.
- Lokale Nachweise unter `.local/integration/v7-*`; ursprüngliche Testeinstellungen
  und vorübergehende Fremdplugin-Deaktivierung anschließend zurückgenommen.
- Die frühere manuelle Esc-Unterbrechung wurde beachtet. Fortsetzung der
  Desktoptests vom Nutzer anschließend ausdrücklich erneut freigegeben.

Die bekannten physischen Eingabe-/Plugin-Mix-Nachtests bleiben von dieser
Darstellungsänderung unberührt. Keine neue stabile 1.0- oder Linux-Freigabe.

## Installierter Abschlussstand 0.7.0

Code-Commit `9c3e16e`, normaler Build ohne Testdiagnose am bestätigten Windows-Ziel
installiert. Alle zehn Paketdateien hashgleich. Reguläres OBS ohne aktive Ausgabe
regulär beendet und neu gestartet; Protokoll und Dock-Menü bestätigen Version
0.7.0 / Qt 6.11.1. Benutzerprofile, Katalog und Szenensammlungen erhalten.
Neue Einstellungen stehen pro Quelle unter **Eigenschaften → Darstellung** bereit.
