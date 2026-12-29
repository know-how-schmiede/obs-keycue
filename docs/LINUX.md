# Linux-Machbarkeit – Stand 0.6.0

**Ergebnis:** Der wiederverwendbare Kern läuft unter Linux. Das OBS-Plugin bleibt
eine Windows-x64-Vorabversion; es gibt kein unterstütztes Linux-Paket.
X11 und Wayland wurden getrennt anhand der vorhandenen Umgebung und der
Protokollspezifikationen bewertet. Dies ersetzt keinen Desktop-Abnahmetest.

## Tatsächlich ausgeführt

- Vorhandenes Ubuntu 26.04 LTS unter WSL2, Kernel 6.18.33.1-microsoft-standard-WSL2.
- Linux-x64-Musl-Binärdatei mit vorhandenem Zig 0.17.1 unter Windows übersetzt;
  anschließend unter Ubuntu ausgeführt: **36 Kernprüfungen bestanden**.
  Das war ein Crossbuild mit echter Linux-Ausführung, kein nativer Linux-CMake-Build.
- G++/Clang++ und CMake fehlen in dieser Ubuntu-Umgebung. Kein Linux-OBS eingerichtet.
- Rein lesende Fähigkeitsprüfung: Verbindung zu X11 und Wayland möglich;
  X11 meldet RECORD und XInputExtension, `_NET_ACTIVE_WINDOW` ist vorhanden.
  Die GlobalShortcuts-Portalabfrage liefert hier keinen belastbaren Interface-Nachweis.
- Keine Tastaturerfassung eingerichtet, keine Fensterinhalte oder Titel gespeichert,
  keine Berechtigungen verändert und keine Pakete in Ubuntu nachinstalliert.

Reproduktion auf einem Rechner mit vorhandener WSL-Distribution und Zig:

```powershell
powershell -NoProfile -ExecutionPolicy RemoteSigned -File .\tools\test-linux-core.ps1 -Distribution Ubuntu
```

Den Distributionsnamen an die eigene vorhandene Umgebung anpassen. Das Skript
schreibt Builddateien nur unter `build_linux` und führt den lesenden Python-Probe aus.
Lokaler Ergebnisbeleg liegt unter `.local/linux-test-result.txt`.

## X11

RECORD ist ein Kandidat für Keydown/Keyup ohne das Verschlucken von Eingaben;
die Erweiterung muss auf dem jeweiligen Server tatsächlich vorhanden sein.
Die Spezifikation beschreibt die gezielte Auswahl von Protokoll- und Geräteereignissen.
Für KeyCue wäre ausschließlich der minimale Tastenzustand im Speicher zu verwenden,
keine Protokollaufzeichnung. [X.Org RECORD-Spezifikation](https://www.x.org/docs/Xext/record.pdf).

Das aktive Fenster kann über EWMH untersucht werden. `_NET_WM_PID` ist ein
optionaler Hinweis auf den Fensterprozess und verlangt auch die Rechnerzuordnung;
fehlende oder entfernte Clients erlauben keine sichere lokale EXE-Zuordnung.
Solche Fälle müssen wie unter Windows unterdrückt werden.
[EWMH-Fenstereigenschaften](https://specifications.freedesktop.org/wm/latest/ar01s05.html),
[EWMH-Root-Eigenschaften](https://specifications.freedesktop.org/wm/latest/ar01s03.html).

Der WSLg-Fähigkeitsnachweis bestätigt weder eine eigenständige Xorg-Sitzung noch
das Verhalten fremder Linux-Anwendungen, OBS-Hotkeys oder paralleler Plugins.
Vor einer Freigabe wären ein X11-Adapter und echte Tests mit zwei Linux-Anwendungen,
Fokuswechseln, deutschem Layout und OBS-Aufnahme notwendig.

## Wayland

Der normale `wl_keyboard`-Zugang ist an den Tastaturfokus einer Surface gebunden.
Er ist damit kein Ersatz für den Windows-Hook, während eine fremde Anwendung aktiv ist.
[Wayland-Tastaturprotokoll](https://wayland.pages.freedesktop.org/wayland.freedesktop.org/docs/html/apa.html#protocol-spec-wl_keyboard).

Das GlobalShortcuts-Portal verwaltet registrierte Aktionen mit Sitzungen und
Aktivierungs-/Deaktivierungssignalen. Die Bindung kann einen Nutzerdialog öffnen.
Das ist ein anderer Ablauf als das unaufdringliche Erlernen beliebiger neuer
Kombinationen samt sicherer Zuordnung zur Vordergrundanwendung.
[GlobalShortcuts-Portal](https://flatpak.github.io/xdg-desktop-portal/docs/doc-org.freedesktop.portal.GlobalShortcuts.html).

Eine erfolgreiche Verbindung zum WSLg-Compositor ist kein Nachweis dieser
Funktionen. Compositor-/Portal-Unterstützung, zulässige Erfassung und die sichere
Zuordnung der fremden Anwendung bleiben gesonderte Entwicklungs- und Abnahmearbeit.
Wayland-Unterstützung wird deshalb nicht zugesagt.

Auch das InputCapture-Portal ist kein nachgewiesener passiver Ersatz: Seine
Aktivierung kontrolliert der Compositor; aktuell sind Zeigerbarrieren als Auslöser
definiert. Eine Anwendung kann keine sofortige Erfassung erzwingen.
[InputCapture-Portal](https://flatpak.github.io/xdg-desktop-portal/docs/doc-org.freedesktop.portal.InputCapture.html).

## Notwendige Portierungsarbeiten

1. Linux-spezifische Pfadzuordnung statt der aktuellen Windows-EXE-Validierung;
   Katalogmigration oder ausdrücklich plattformabhängige Validierung festlegen.
2. Tastencodes und Layoutdarstellung auf die interne kanonische Darstellung abbilden;
   `names.cpp` verwendet derzeit Windows-APIs.
3. X11-Adapter separat umsetzen und an echter X11-Sitzung prüfen.
4. Wayland-Funktionsumfang pro zulässiger Portal-/Compositor-Schnittstelle festlegen,
   bevor ein Lernmodus oder Anwendungserkennung zugesagt wird.
5. Erst nach realem Linux-OBS-Build und Desktop-Abnahme ein Paket freigeben.

Der native CMake-Pluginbuild lehnt andere Plattformen derzeit kontrolliert ab.
`KEYCUE_CORE_ONLY=ON` hält den unabhängigen Kern für andere Toolchains zugänglich.
