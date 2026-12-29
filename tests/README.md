# Tests

Der [Prüfplan](../docs/PRUEFPLAN.md) trennt Bestandsaufnahme, Kerntests und
reale OBS-Tests. 36 C++-Kernprüfungen sowie 45 isolierte Windows-Adapterprüfungen
sind implementiert und bestanden. OBS-Aufnahmen ersetzen sie nicht.

Projektprüfung:

```powershell
powershell -NoProfile -ExecutionPolicy RemoteSigned -File .\tools\check-project.ps1
```

Kern- und Adaptertests mit portabler Zig/Clang-Toolchain:

```powershell
powershell -NoProfile -ExecutionPolicy RemoteSigned -File .\tools\test-core.ps1
```

Vom Repository-Hauptverzeichnis ausführen. Der Adaptertest arbeitet in einem
isolierten Prozess mit unsichtbaren eigenen Testfenstern. Er injiziert keine
Tasten, ändert keine Benutzerfenster und schreibt keine Tastatur-Rohdaten.
Diese Tests ersetzen keinen OBS-Plugin-Laufzeittest.

Native CTest-Prüfungen umfassen außerdem 35 Katalog-/Atomaritäts- und 31 Qt-Dock-
Bedienprüfungen. UI-Tests laufen mit QT_QPA_PLATFORM=minimal ohne Benutzereingaben.
Sie prüfen Editieren nach Sortierung, Importfehler, Schreibfehler, EXE-Neuzuordnung
und Lernbedienelemente. Reale Eingaben separat in eigener OBS-Instanz geprüft.
