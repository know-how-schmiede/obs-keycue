# Tests

Der [Prüfplan](../docs/PRUEFPLAN.md) trennt Bestandsaufnahme, Kerntests und
reale OBS-Tests. 36 C++-Kernprüfungen sowie 38 isolierte Windows-Adapterprüfungen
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
