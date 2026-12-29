# Build und Voraussetzungen

## Stand 0.8.0

Native DLL mit CMake 4.5.2, Build Tools 2022 17.14.47, MSVC 19.44.35230.0 und
Windows SDK 10.0.26100.0 gebaut. OBS 33.0.3 lädt die DLL; die Quelle ist mit
SolidCraft und Firefox sowie einer echten Aufnahme geprüft. 36 Kern- und
45 Adapterprüfungen bestehen auch als native CTest-Programme. Zusätzlich bestehen
35 Schema-, Katalog-, Parser- und Atomaritätsprüfungen sowie 35 Dock-Bedienprüfungen und 31 Branding-/Ressourcen-/Linkprüfungen.
Zusätzlich bestehen 40 Render-Geometrie-/Pixelprüfbedingungen.
Die UI-Prüfung nutzt das im offiziellen Qt-Paket vorhandene Minimal-Backend.
Der gemeinsame Katalog und
zwei verschieden konfigurierte Quellen sind über einen OBS-Neustart geprüft.

Der frühere UAC-/Toolchain-Blocker ist behoben. Auf Windows wird das Repo-Hauptverzeichnis
bewusst nicht als Include-Pfad verwendet: Die Datei VERSION würde sonst wegen der
Groß-/Kleinschreibung den C++-Standardheader `<version>` verdecken.

## Festgeschriebene Grundlage

- Offizielles Template: Commit `3e7d7ac3b5342cd7d9b88890b9c70b472d1520fc`.
- OBS-SDK: offizieller Tag 33.0.3, Commit `f2aa9ce69caa7239ef26660b5889de4f53d9880e`.
- OBS-/Qt-Windows-Abhängigkeiten: 2026-10-23; Qt-Version im Paket: 6.11.1.
- SHA256 aller drei Archive in `../buildspec.json`. Archive geladen und geprüft.
- Native Zieltoolchain: Visual Studio 2022 Build Tools mit C++-Desktopwerkzeugen;
  tatsächlich verwendetes SDK: 10.0.26100.0, Architektur x64, RelWithDebInfo.
- `../VERSION` ist die einzige Projektversionsquelle, auch für Template-Metadaten.

Herkunft und Lizenzen: [THIRD_PARTY](../THIRD_PARTY.md).

## Erfolgreich reproduzierte Prüfungen

Im Repository-Hauptverzeichnis:

```powershell
powershell -NoProfile -ExecutionPolicy RemoteSigned -File .\tools\test-core.ps1
powershell -NoProfile -ExecutionPolicy RemoteSigned -File .\tools\check-project.ps1
```

`test-core.ps1` benötigt Zig im PATH oder als `-Zig`-Argument; eine reguläre
winget-Portable-Installation wird ebenfalls erkannt. Compiler-Caches und EXE-Dateien
liegen ausschließlich unter `build_core/`. Keine Installation in OBS.

Optionaler plattformneutraler CMake-Testbuild mit einer vorhandenen C++-Toolchain:

```powershell
cmake -S . -B build_core_cmake -DKEYCUE_CORE_ONLY=ON
cmake --build build_core_cmake --config Debug
ctest --test-dir build_core_cmake -C Debug --output-on-failure
```

Diese CMake-Variante wurde hier noch nicht ausgeführt; die direkt kompilierten
C++-Tests sind dagegen tatsächlich bestanden.

## Nativer Windows-Build nach Toolchain-Einrichtung

Abhängigkeiten vorab laden und prüfen:

```powershell
powershell -NoProfile -ExecutionPolicy RemoteSigned -File .\tools\fetch-dependencies.ps1
```

Danach vorgesehene Befehle:

```powershell
cmake --preset windows-x64 -DKEYCUE_TEST_DIAGNOSTICS=OFF
cmake --build --preset windows-x64
ctest --test-dir build_x64 -C RelWithDebInfo --output-on-failure
cmake --install build_x64 --config RelWithDebInfo --prefix "$PWD/dist"
```

Konfiguration, Build, CTest und Paketbereitstellung mit diesen Befehlen bestanden.
`dist` ist nur ein Paketordner im Repo; der letzte Befehl installiert nicht in OBS.
Das Template richtet die festgelegten SDK-Abhängigkeiten unter `.deps/` ein.

## Nach erfolgreichem Build

Plugin-Version, Git-/Template-Commit, Compiler-/SDK-Version, Architektur und
Konfiguration, Befehle und Ergebnisse dokumentieren. Erst dann das Paket im
bestätigten lokalen Plugin-Ziel einrichten und mit OBS 33.0.3 tatsächlich testen.
Rechnerpfade, Logs und Aufnahmebelege bleiben in `.local/`.

## Lokale Integrationstests

`tools/obs-request.ps1` steuert ausschließlich die eigene authentifizierte
WebSocket-Testverbindung aus `.local/obs-test-connection.json`.
Für zeitkritische Screenshotprüfungen wird `tools/obs-client.mjs` mit einer
dauerhaften Verbindung verwendet: Ein neuer Konsolenprozess kann den Fokus und
damit absichtlich die Einblendung verändern. Der lokale Testclient nutzt ws 8.23.4,
aus dem npm-Registry geladen und gegen dessen SHA512 geprüft; kein Bestandteil der DLL.

`-DKEYCUE_TEST_DIAGNOSTICS=ON` ergänzt aggregierte Zustände zur Fehleranalyse.
Zusätzlich sind nur in diesem Testbuild Quellbuttons für Lernstart, Übernahme,
Verwerfen und Vorschau vorhanden. Der normale Paketbuild verwendet ausdrücklich OFF.
Es werden keine Rohereignisse oder Texte protokolliert.

## Paket erstellen

Nach erfolgreichem normalem Build und CTest:

```powershell
powershell -NoProfile -ExecutionPolicy RemoteSigned -File .\tools\package-plugin.ps1
```

Das ZIP und seine SHA256-Datei liegen unter `release/`. Build-Metadaten aus
`build-info.json` nennen Version, OBS-/Qt-SDK, Compiler, Windows SDK und Konfiguration.
`source_commit_at_configure` bezeichnet den Git-HEAD beim Konfigurieren; vor
einem endgültigen Paket nach dem Versionscommit erneut konfigurieren und bauen.
Ein bestehendes Versionsarchiv wird nicht ungefragt überschrieben.

GitHub verwendet denselben CMake-/CTest-/Paketablauf in einem frischen Windows-Runner.
Versionstags erzeugen einen geprüften Release-Entwurf, Branches nur Actions-Artefakte.
Anleitung und Grenzen: [GitHub-Releases](RELEASES.md).

## Linux-Kerntest

Crossbuild mit vorhandenen Zig-Werkzeugen und echte Ausführung unter Ubuntu/WSL
bestanden. Reproduktion und Abgrenzung zum nativen Linux-OBS-Build:
[Linux-Machbarkeit](LINUX.md).
