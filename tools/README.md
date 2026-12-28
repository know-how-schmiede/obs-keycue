# Werkzeuge

`check-project.ps1` prüft die Projektstruktur, Versionskonsistenz,
lokale Markdown-Dateiverweise und PowerShell-Syntax. Es liest ausschließlich
Repo-Dateien und verändert weder OBS noch die Rechnerkonfiguration.

Vom Repository-Hauptverzeichnis:

```powershell
powershell -NoProfile -ExecutionPolicy RemoteSigned -File .\tools\check-project.ps1
```

`test-core.ps1` baut Kern- und isolierte Windows-Adaptertests mit einer portablen
Zig/Clang-C++-Toolchain. `fetch-dependencies.ps1` lädt die festgeschriebenen
offiziellen OBS-/Qt-Buildpakete und überprüft deren SHA256 vor Verwendung.
Paket- und Installationsskripte folgen nach dem erfolgreichen nativen Build.

Die lokale Standardrichtlinie blockiert den direkten Skriptstart. Der Parameter
`-ExecutionPolicy RemoteSigned` gilt nur für den gestarteten PowerShell-Prozess;
Benutzer- und Systemeinstellungen bleiben unverändert. Organisatorisch
erzwungene Richtlinien haben weiterhin Vorrang.
