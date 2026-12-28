# Build und Voraussetzungen

## Stand 0.1.1

Template integriert, CMake 4.5.2 und portable Zig/Clang-Toolchain 0.17.1 eingerichtet.
36 Kern- und 38 Windows-Adapterprüfungen erfolgreich gebaut und ausgeführt.
Die Plugin-Übersetzungseinheit wurde gegen OBS-33.0.3- und Qt-6.11.1-Header zu einer
Diagnose-Objektdatei kompiliert. Das ist kein gelinktes MSVC-Plugin und kein ABI-Nachweis.

**Blocker:** Microsoft C++ Build Tools wurden noch nicht installiert. Der erste
Installerlauf endete mit 1602; sein Protokoll nennt eine nicht bestätigte UAC-Abfrage.
Der tatsächliche Aufruf `cmake --preset windows-x64` scheitert entsprechend mit
„could not find any instance of Visual Studio“.

## Festgeschriebene Grundlage

- Offizielles Template: Commit `3e7d7ac3b5342cd7d9b88890b9c70b472d1520fc`.
- OBS-SDK: offizieller Tag 33.0.3, Commit `f2aa9ce69caa7239ef26660b5889de4f53d9880e`.
- OBS-/Qt-Windows-Abhängigkeiten: 2026-10-23; Qt-Version im Paket: 6.11.1.
- SHA256 aller drei Archive in `../buildspec.json`. Archive geladen und geprüft.
- Native Zieltoolchain: Visual Studio 2022 Build Tools, C++-Desktopwerkzeuge und
  Windows SDK. Das Preset wählt das installierte SDK; tatsächliche Version nach
  erfolgreicher Einrichtung dokumentieren.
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
cmake --preset windows-x64
cmake --build --preset windows-x64
ctest --test-dir build_x64 -C RelWithDebInfo --output-on-failure
cmake --install build_x64 --config RelWithDebInfo --prefix "$PWD/dist"
```

Konfiguration wurde versucht und ist am oben genannten Blocker gescheitert.
Build, CTest über dieses Preset und Paketinstallation sind noch nicht ausgeführt.
`dist` ist nur ein Paketordner im Repo; der letzte Befehl installiert nicht in OBS.
Das Template richtet die festgelegten SDK-Abhängigkeiten unter `.deps/` ein.

## Nach erfolgreichem Build

Plugin-Version, Git-/Template-Commit, Compiler-/SDK-Version, Architektur und
Konfiguration, Befehle und Ergebnisse dokumentieren. Erst dann das Paket im
bestätigten lokalen Plugin-Ziel einrichten und mit OBS 33.0.3 tatsächlich testen.
Rechnerpfade, Logs und Aufnahmebelege bleiben in `.local/`.
