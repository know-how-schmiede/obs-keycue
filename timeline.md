# Timeline – KeyCue OBS

Neueste Änderungen stehen unmittelbar unter dieser Einleitung.
Versionen bezeichnen abgeschlossene Arbeitsstände; offene Nachtests bleiben ausdrücklich sichtbar.

## 0.8.0 – 2026-12-29

### Nachtrag: GitHub-Release-Ablauf

- Windows-Workflow für `main`, Pull Requests, manuelle Läufe und Versionstags
  ergänzt. Branches liefern Build-Artefakte; passende Tags erzeugen nach
  bestandenen Tests einen Release-Entwurf mit ZIP und SHA256-Datei.
- Tag, VERSION, Timeline, Paketversion und Quellcommit abgleichen. ZIP und alle
  Manifest-Dateien prüfen; beschädigte, unvollständige oder Diagnosepakete ablehnen.
- Beschreibung aus dem aktuellen Timeline-Abschnitt erzeugen; Versionen vor 1.0
  als Pre-release kennzeichnen. Buildjob lesend, nur Releasejob mit Schreibrecht;
  Actions an vollständige Commit-IDs gebunden. Keine öffentliche Auto-Freigabe.
- 22 isolierte Release-Prüfungen unter Windows PowerShell 5 bestanden.
  Bestehendes 0.8.0-ZIP samt 29 Manifest-Dateien gegen Code-Commit `90262c8`
  geprüft. Workflow mit SHA256-geprüftem actionlint 1.7.12 ohne Befund geprüft.
- Release-Anleitung und Arbeitsweise ergänzt; Paket-SHA256 mit explizitem
  LF-Zeilenende für Windows-/Linux-Job. Bestehende ZIPs früher abweisen,
  bevor ein neuer Staging-Ordner entsteht.
- Paketlauf mit echter 0.8.0-DLL im isolierten Ordner bestanden; Verifikator
  und LF-Prüfung erfolgreich. Wiederholungsversuch erhält ZIP und Staging unverändert.
- Kein Plugin-Verhalten geändert, deshalb keine neue Plugin-Version. Installierter
  Stand und vorhandenes ZIP bleiben 0.8.0 aus `90262c8`. Erster GitHub-Build und
  erster Release-Entwurf nach separatem Push-/Tag-Auftrag noch offen.

### Änderungen

- Eigenständiges transparentes K-Tastenlogo mit cyanfarbenem K und amberfarbenem
  Schmiede-Akzent sowie ein passendes README-Banner erstellt.
- Unveränderte Imagegen-PNGs und vollständige Produktionsprompts unter `images/`
  dokumentiert. README-Banner mit der Know-How-Schmiede verlinkt.
- Logo als Qt-Ressource direkt in die DLL eingebettet; Fenstericons sowie
  sichtbare Kopfzeilen in Dock, Programm-/Eintragseditor und Fensterwahl ergänzt.
- Quelleigenschaften zeigen Logo und anklickbaren Projektverweis. Website wird
  erst bei Klick geöffnet; Linkfarben an helle/dunkle Paletten angepasst.
- Paketierung nimmt `images/` mit auf, damit README-Bilder auch entpackt erscheinen.

### Prüfung

- Sechs native Testsuiten bestanden, darunter 31 neue Branding-/Ressourcen-/
  Linkbedingungen und 35 aktualisierte Dock-Prüfungen.
- Linktest verwendet lokalen URL-Handler; Transparenz und Icon-Größen geprüft.
- Sichtprüfung in isoliertem OBS 33.0.3 bestanden: Dock, Programmeditor,
  Fensterwahl und Quelleigenschaften. Titelicons der eigenen Dialoge sichtbar;
  alle Dialoge ohne Datenänderungen geschlossen.
- Code-Commit `90262c8` ohne Testdiagnose neu gebaut und am bestätigten Ziel
  installiert; alle zehn Dateien hashgleich. Reguläres OBS nach Prüfung
  inaktiver Ausgaben normal neu gestartet; Laufzeitprotokoll und Dock-Menü
  bestätigen 0.8.0.
- Testinstanz normal beendet und ihre Moduleinstellung bytegleich zurückgesetzt.
  Eingabeadapter sauber beendet; bekannte einzelne OBS-Allokation nicht zugeordnet.
- Windows-ZIP entpackt und geprüft: 29 Manifest-Dateien hashgleich, ZIP-SHA256
  korrekt, Logo/Banner und Einsteigeranleitungen enthalten. Build-Metadaten
  bestätigen 0.8.0, Code-Commit `90262c8` und Testdiagnose OFF.
- Bestehende physische Layout-/Held-Key- und Plugin-Mix-Nachtests bleiben offen.
  Keine stabile 1.0- oder Linux-Freigabe.

## 0.7.0 – 2026-12-29

### Änderungen

- Tasten und Beschreibung je Quelle getrennt links, zentriert oder rechts ausrichten.
- Hintergrund optional auf den breiteren Inhalt und die benötigte Höhe begrenzen;
  horizontalen und vertikalen Innenrand einstellbar machen.
- Kompakten Kasten links/mittig/rechts im transparenten Quellbereich platzieren.
  Breite und Höhe unabhängig einstellbar; Standard bleibt 960 × 160.
- Layoutberechnung und QImage-Rendering aus der OBS-Quelle in ein separat prüfbares
  Modul ausgelagert. Layout-Snapshot unter Mutex, Dimensionen atomar und Texturen
  weiterhin ausschließlich im Renderkontext verwaltet.
- Bestehende Quellen ohne neue Werte behalten die bisherige linke Standarddarstellung.
  Keine Änderung des gemeinsamen Katalogschemas.

### Prüfung

- Fünf native Testsuiten bestanden, einschließlich 40 neuer Layout-/Pixelprüfungen.
  Zusätzlicher Windows-Lauf mit Beispielbildern: 47 Prüfbedingungen bestanden.
- Sieben Varianten in OBS 33.0.3 mit eigenem leerem Firefox-Profil geprüft.
  Pixelanalyse bestätigt Ausrichtung, Transparenz und beidseitige Randänderungen.
- Unterschiedliche Layouts zweier Quellen über regulären OBS-Neustart erhalten;
  erneuter Quellenscreenshot stimmt bytegleich mit dem vorherigen überein.
- Echte OBS-Aufnahme 1,633 s, H.264 1280 × 720: kompakter Kasten bei 0,4 s,
  nach Timerablauf bei 1,4 s leer. Ursprüngliche Testeinstellungen zurückgenommen.
- Esc-Stopp sofort beachtet; Desktoptests nach erneuter ausdrücklicher
  Nutzerfreigabe wieder aufgenommen und abgeschlossen.

### Auslieferung und Grenzen

- Code-Commit `9c3e16e` als normalen Build ohne Testdiagnose gebaut und am
  bestätigten Windows-Ziel installiert; alle zehn Dateien hashgleich geprüft.
- Reguläres OBS nach Prüfung inaktiver Ausgaben ohne Zwang beendet und neu
  gestartet. Protokoll und Dock-Menü bestätigen 0.7.0; Profile und Katalog erhalten.
- Deutsche Anleitung ergänzt und Windows-ZIP mit Build-Metadaten und Prüfsummen
  bereitgestellt. Testinstanz beendet und ausschließlich eigene Testprofile geschlossen.
- Physische Eingabe-/Layoutmatrix und erweiterter Plugin-Mix bleiben die bereits
  dokumentierten Nachtests. Keine stabile 1.0- oder Linux-Freigabe.

## 0.6.0 – 2026-12-29

### Änderungen

- Wiederverwendbaren Linux-Kerntest und lesende X11-/Wayland-Umgebungsprüfung ergänzt.
- Getrennte Machbarkeitsbewertung mit offiziellen Protokollquellen dokumentiert.
  Windows-EXE-Validierung, Tastenbenennung und Adapter als Portierungsarbeit benannt.
- Windows-Paket und Anleitungen auf 0.6.0 fortgeschrieben. Es wird weiterhin nur
  eine Windows-x64-Vorabversion ausgeliefert; kein Linux-Plugin zugesagt.

### Prüfung

- Linux-x64-Musl-Crossbuild mit vorhandenem Zig 0.17.1; 36 Kernprüfungen unter
  Ubuntu 26.04 / WSL2 tatsächlich ausgeführt und bestanden.
- X11-/Wayland-Verbindungen, RECORD, XInputExtension und aktive-Fenster-Eigenschaft
  nachgewiesen. Portalinterface nicht belastbar nachgewiesen; kein nativer Compiler,
  CMake oder Linux-OBS in dieser Umgebung. Keine Tastaturdaten erfasst.
- Windows-Lernablauf, Editor, Freigabe und echte Aufnahme aus 0.5.0 bleiben gültig.
  Build 0.6.0 ohne Testdiagnose: vier native CTest-Suiten und 37 zusätzliche
  Installations-/Rücknahme-/Konfliktprüfungen bestanden.
- Abschließender realer JSON-Import über den OBS-Dateidialog: Ein neues Programm
  erscheint aus einer deaktivierten Zeile sofort und zunächst ungewählt in den
  Quelleigenschaften. Testinstanz danach regulär beendet, temporäre Daten zurückgenommen.
- Reguläres OBS ohne aktive Ausgabe beendet, Stand 0.6.0 am bestätigten Ziel
  installiert und alle zehn Dateien hashgeprüft. Neustart bestätigt Version und
  Dock-Menü. Benutzerprofile/Szenensammlungen unverändert; keine Ausgabe gestartet.
- Build-Metadaten nennen Code-Commit `349b62c`, MSVC 19.44.35230.0, SDK 10.0.26100.0,
  OBS 33.0.3 und Qt 6.11.1. Die abschließende Dokumentation wird separat committed.

### Verbleibende Abnahme

- Physisch gehaltene Taste beim Fokuswechsel, physisches Autorepeat, vollständige
  Layoutmatrix und erweiterter Plugin-Mix bleiben offen. OBS meldet beim Beenden
  eine nicht isolierte Speicherallokation; Adapter-Stopp ist bestätigt.
- Stabile Version 1.0 bleibt bis zu diesen Nachtests offen. Keine Veröffentlichung
  oder Push; Versionsschritte werden ausschließlich lokal committed.

## 0.5.0 – 2026-12-29

### Änderungen

- Windows-Paket mit DLL, Ressourcen, Lizenzen, Build-Metadaten, Einsteigeranleitung,
  SHA256-Dateiliste und ZIP-Prüfsumme vorbereitet. Testdiagnose ausdrücklich aus.
- Installationsskript auch aus entpacktem Paket verwendbar; Ziel bleibt ausdrücklich.
  Build-/DLL-Versionen und Verzeichnisverweise prüfen, Dateien mit Hashbeleg sichern.
- Rücknahmeskript stellt alte Dateien wieder her, sichert eingeführte Dateien,
  schützt nachträgliche Änderungen und erhält fremde Dateien sowie OBS-Katalog.
- Bearbeitungsdialoge für lesbare Pfade/Kürzel verbreitert. Anleitungen konkretisiert.

### Prüfung

- Vier native CTest-Suiten weiterhin bestanden; 36 zusätzliche Installations-,
  Vorschau-, WhatIf-, Update-, Rücknahme- und Konfliktprüfungen bestanden.
- Normalen Build in eigener OBS-Kopie geladen; Docktitel Version 0.5.0 geprüft.
- Gelerntes F10-Kürzel im echten Dock beschriftet, freigegeben und aufgenommen.
  H.264-Video 4,233 s, 1280 × 720; Treffer bei 0,6 s und Ablauf bei 4,1 s gesichtet.
- Während derselben Aufnahme Quellen-PNGs für Fokusleeren, Firefox-Negativfilter,
  erneuten CAD-Treffer und Timerablauf geprüft. Keine Desktop-/Mikrofoneingänge.
- Mehrere normale Tasten F8/F9 gleichzeitig lösen keinen Teiltreffer aus;
  einzelner Modifikator bleibt leer. Alle Nachweise lokal unter `.local/integration`.

### Grenzen

- Physisch gehaltene Taste beim Fokuswechsel, vollständige deutsche Layoutmatrix
  und weiterer Plugin-Mix verhindern weiterhin eine stabile 1.0-Freigabe.
- Fremdes Advanced-Masks-Plugin in Testkopie meldet Ladefehler; KeyCue lädt korrekt.
- Linux-Bewertung folgt separat; kein Linux-Plugin ausgeliefert.

## 0.4.0 – 2026-12-29

### Änderungen

- Katalog-Dock mit zentraler Version im Titel, filter-/sortierbarer Tabelle,
  stabiler Zeilenzuordnung, manueller Bearbeitung und Freigaben implementiert.
- Offene Fenster wählen, EXE neu zuordnen, JSON importieren/exportieren und
  ausgewählten Eintrag als Vorschau zeigen. Ungültige Originaldatei vor Ersatz sichern.
- Lernziel unabhängig von Quellenfiltern; neue Zeilen deaktiviert, Häufigkeiten
  zusammengeführt, vorhandene Notizen/Freigaben erhalten, Übernahme oder Verwerfen.
- Lernzustand vom Windows-Adapter bis zum Dock integriert; beim Moduswechsel
  gehaltene Zustände zurücksetzen. Nur aggregierte Testdiagnose im Testbuild.
- Einsteigeranleitung an die tatsächlich vorhandenen Schaltflächen angepasst.

### Prüfung

- Vier native Testsuiten: 36 Kern-, 45 Adapter-, 35 Katalog- und 31 UI-Prüfbedingungen.
- Qt-Paket enthält kein Offscreen-Plugin; UI-Tests erfolgreich mit vorhandenem
  Minimal-Backend. Separater Windows-Widgetlauf und lesbare Darstellung geprüft.
- Reales SolidCraft-Lernen: F8 zweimal, neue F10-Zeile einmal; Firefox ignoriert,
  Lernen ohne Einblendung, Übernahme erhält Daten, Verwerfen bytegleich.
- AltGr+Q über Windows-Eingabe als eigenständige AltGr-Kombination erkannt.
- Dock-Menü, Versionsanzeige, offene SolidCraft-Fensterwahl und weiterer Lernlauf
  mit Start/Übernahme direkt über OBS-Oberfläche bestanden.
- Ein regulärer Testinstanz-Stopp blieb am eigenen Beenden-Dialog hängen;
  ausschließlich diese inaktive Testinstanz nach Sicherung beendet. Danach
  deren ConfirmOnExit deaktiviert; reguläre Nutzerkonfiguration unverändert.

### Offen

- Paket mit ausgeschalteter Testdiagnose, Rücknahme und abschließende Aufnahme folgen.
- Physisch gehaltener Fokuswechsel, vollständige deutsche Layoutmatrix und weiterer
  Plugin-Mix bleiben Nachtests; Linux noch nicht geprüft. Keine stabile 1.0-Zusage.

## 0.3.0 – 2026-12-29

### Änderungen

- Gemeinsamen JSON-Katalog mit separater Schemaversion 1, stabilen Programm-IDs
  und normalisierten EXE-Zuordnungen implementiert.
- Programme je Quelle als Checkboxen aus allen Katalogzeilen abgeleitet;
  neue Quellen beginnen ohne Auswahl. Eigene Dauer je Instanz in Sekunden.
- Beliebige freigegebene kanonische Kombinationen statt festem F8-Testkürzel;
  dynamische Tastenkappen und Bemerkungen gerendert.
- Eingabeadapter liefert monotone Ticks unabhängig vom Rendern einer Quelle.
- Strikte Schema-/Typ-/Duplikatprüfung und atomare Speicherung ohne direktes
  Überschreiben als Rückfall implementiert. MIT-Hinweise für nlohmann/json mitgeliefert.

### Prüfung

- Drei native CTest-Programme bestanden: 36 Kern-, 45 Adapter- und 34 Katalogprüfbedingungen.
- Gesperrte Zieldatei verhindert atomaren Austausch; vorheriger Katalog bleibt bytegleich erhalten.
- Live in OBS: zwei Quellen mit verschiedenen Filtern, zunächst leere neue Auswahl,
  Mehrfachauswahl, unterschiedliche Bemerkungen und transparente Negativquelle geprüft.
- Zwei-Sekunden-Timer mit F8/F9-Ersetzung geprüft: neue Meldung startet Dauer neu.
- Nach regulärem Beenden und Neustart von OBS bleiben verschiedene Programm-IDs
  und Dauern von 2 bzw. 6 Sekunden erhalten. Nachweise lokal unter `.local/integration/`.

### Offen

- Dock, Lernbedienung, manuelle Katalogbearbeitung sowie Import-/Exportbedienung folgen in 0.4.0.
- Fensterinspektion des Desktophelfers meldete wiederholt
  `foreground window did not report a process id`; Quellenverhalten über eigene OBS-API geprüft.
- Physischer Held-Key-Fokuswechsel, vollständiger deutscher Layouttest und weiterer Plugin-Mix offen.

## 0.2.0 – 2026-12-29

### Änderungen

- Build Tools 2022 17.14.47 eingerichtet; nativer Windows-x64-Build mit MSVC
  19.44.35230.0, Windows SDK 10.0.26100.0, OBS-SDK 33.0.3 und Qt 6.11.1 bestanden.
- VERSION-/C++-Header-Kollision unter Windows durch explizite Include-Pfade behoben.
- Native OBS-33-Paketstruktur mit DLL direkt im Plugin-Unterordner eingeführt.
- Nicht blockierenden Keyboard-Hook nach Raw-Input-Gegenprobe als Standard gewählt.
- Rendering korrigiert: Der OBS-Standardeffekt muss für `obs_source_draw` aktiv bleiben.
- Kopierskript mit Vorschau, WhatIf, Versionsprüfung, Sicherungen und Hashprüfung ergänzt.
- Eigene portable OBS-Umgebung, leeres SolidCraft-Testdokument und separates
  Firefox-Profil angelegt. Bestehende Dokumente/OBS-Profile erhalten.
- Desktopsteuerung nach Esc angehalten und erst nach ausdrücklicher Nutzerantwort wieder aufgenommen.

### Ausgeführte Prüfungen

- Native CTest-Programme: 36 Kern- und 45 Adapterbedingungen bestanden.
- OBS 33.0.3 lädt die DLL; Quelle ist positionierbar, transparent und zeigt lesbare
  Tastenkappen mit der richtigen Bemerkung.
- SolidCraft/Firefox zeigen dasselbe Testkürzel mit unterschiedlichen Bemerkungen.
  Bei ausschließlicher SolidCraft-Auswahl bleibt Firefox leer.
- Wechsel zwischen beiden ausgewählten Anwendungen leert die Meldung.
- Standardtimer: Meldung vor Ablauf sichtbar und nach sechs Sekunden pixelgleich
  zur transparenten Referenz. Lokale PNG-/JSON-Nachweise unter `.local/integration/`.
- Echte Aufnahme geprüft: H.264, 1280 × 720, 205 ausgegebene Frames, 6,833 s.
  Extrahierte Frames zeigen bei 1 s die Firefox-Bemerkung und bei 6,6 s keine Meldung.
- Reguläres Beenden der eigenen sichtbaren OBS-Testinstanz beendet den Eingabethread.
- Installer: Vorschau/WhatIf ohne Zielanlage, Kopie mit erhaltenem Fremdfile,
  SHA256-Prüfung und Abbruch bei geladener Ziel-DLL bestanden.

### Befunde und offene Nachtests

- Raw Input initialisiert und wahrt vorhandene Empfänger, liefert aber die
  automatisierten Tastensignale in OBS nicht. Physische Raw-Input-Eingaben ungetestet.
- Vollständiges deutsches Layout, Fokuswechsel bei gehaltenen Tasten und weiterer
  Plugin-Mix bleiben offen. OBS meldet beim Beenden eine nicht zugeordnete Restallokation.
- Standardziel erhielt zunächst einen Raw-Input-Testbuild; weitere Updates wurden
  bei geladener DLL abgebrochen. Aktueller Hook-Build ist in der portablen Kopie
  geprüft und als Paket verfügbar; Standardziel erst nach Beenden seiner Instanzen aktualisieren.
- Gemeinsamer Katalog, Quellen-Mehrfachauswahl, Dock, Lernoberfläche und JSON folgen.

## 0.1.1 – 2026-12-28

### Änderungen

- Nutzerfreigaben E1–E4 übernommen; lokale EXE-/Plugin-Zielpfade und Freigaben
  in ausgeschlossener `.local/config.json` gespeichert.
- Lizenz auf GPL-2.0-or-later umgestellt und offizielles OBS-Plugin-Template
  am Commit `3e7d7ac3b5342cd7d9b88890b9c70b472d1520fc` integriert.
- Native CMake-Struktur und plattformneutralen Testmodus angelegt. VERSION wird
  direkt eingelesen; Buildspec enthält keine zweite Plugin-Versionsnummer.
- OBS-SDK 33.0.3 und passende Windows-OBS-/Qt-Pakete festgeschrieben, heruntergeladen
  und SHA256-geprüft. Auch vorhandene Archive werden vor Nutzung erneut geprüft.
- CMake 4.5.2 und portable Zig/Clang-C++-Toolchain 0.17.1 eingerichtet.
- Kombinationskern, Katalogmodell, Overlay-Timer und Lernlaufkern implementiert.
- Windows-Adapter mit Raw-Input-Empfänger, Konfliktprüfung, nicht blockierendem
  Hook-Rückfall, Fokusabfrage und sauberem Thread-Ende implementiert.
- Quellcode für transparente, positionierbare Testquelle mit zwei EXE-Zuordnungen,
  Bemerkungen und Testkürzel Strg+Umschalt+F8 vorbereitet. Dock und Persistenz fehlen noch.

### Ausgeführte Prüfungen

- 36 C++-Kernprüfungen bestanden: exakter Abgleich, Programmfilter, Timer,
  Fokus-Reset, Autorepeat, Mehrtastenkombinationen, AltGr-Kanonisierung und Lernlauf.
- 38 isolierte Windows-Adapterprüfungen bestanden: wiederholtes Starten/Beenden,
  Raw-Input-Anmeldung/-Abmeldung, inaktiver Start, Hook-Rückfall und Erhaltung
  eines vorhandenen fremden Raw-Input-Empfängers. Keine Tasteneingabe in Benutzerfenstern.
- Plugin-Übersetzungseinheit gegen OBS 33.0.3 / Qt 6.11.1 zu einer GNU-ABI-
  Diagnose-Objektdatei kompiliert. Kein gelinktes MSVC-Plugin und kein Laufzeitnachweis.
- Nativer CMake-Konfigurationslauf ausgeführt: findet Visual Studio 2022 nicht.

### Blocker und offene Nachtests

- Microsoft-Build-Tools-Setup endete mit 1602; Protokoll nennt nicht bestätigte
  Windows-UAC-Abfrage. Technische Administratorbestätigung erforderlich; konkrete
  Rückfrage gestellt. Keine erneute allgemeine Download-/Installationsfreigabe nötig.
- Ein zusätzlich geprüfter Microsoft-Paketmanifest-Download stimmte nicht mit der
  veröffentlichten SHA256 überein und wurde nicht zur Einrichtung verwendet.
- Nativer Plugin-Build, OBS-Installation und reale SolidCraft-/Firefox-Aufnahme offen.
  Der Windows-Machbarkeitsmeilenstein 0.2.0 bleibt ausdrücklich unvollständig.
- Katalogdock, JSON-Persistenz, vollständige Programmauswahl und Linux-Prüfung folgen
  nach dem realen Machbarkeitsnachweis.

## 0.1.0 – 2026-12-28

### Änderungen

- Vorhandene CODEX-Arbeitsanleitung als verbindliche Projektgrundlage aufgenommen.
- Repo-Struktur für nativen C++-Code, Windows-Adapter, OBS-Anbindung, UI,
  Ressourcen, Build-Erweiterungen, Werkzeuge und Tests angelegt.
- `VERSION` als zentrale Versionsquelle eingeführt; autonome Versionsschritte und
  lokale Commits in `AGENTS.md` und `docs/ARBEITSWEISE.md` festgehalten.
- Roadmap in der geforderten Reihenfolge mit überprüfbaren Abschlusskriterien erstellt.
- Installations- und Benutzungsanleitung für Einsteiger sowie Architektur,
  Build-Plan, Entscheidungsliste und Prüfplan erstellt.
- Lokale Konfiguration, Build-Ausgaben und Aufnahmen von Git ausgeschlossen.

### Prüfung und Befunde

- Ausgangspunkt: Initial-Commit `a11c4ea`, kein Plugin-Code, keine Build-Dateien.
- OBS Studio 33.0.3 über Registrierung und EXE-Metadaten nachgewiesen;
  SolidCraft 0.76.0 läuft, Firefox 162.0.2 ist registriert.
- Git vorhanden; CMake und Compiler in aktueller Umgebung nicht auffindbar.
- Projektstruktur, Versionskonsistenz, lokale Markdown-Dateiverweise und
  PowerShell-Syntax mit `tools/check-project.ps1` geprüft.
- Lokale PowerShell-Richtlinie blockiert den direkten Skriptaufruf; dokumentierter
  Aufruf nutzt RemoteSigned nur für den Prüfprozess, ohne persistente Richtlinienänderung.
- MIT im Repo gegenüber GPL-2.0 im offiziellen Template als offene Entscheidung erfasst.
  Keine Template-Dateien übernommen und Lizenz nicht verändert.

### Offen

- Entscheidungen E1–E4, Template-Übernahme und Einrichtung der Build-Werkzeuge.
- Sämtliche Plugin-Funktionen, echter Build, Installation, Eingabeprüfung,
  reale OBS-Aufnahme und Linux-Untersuchung stehen noch aus.
