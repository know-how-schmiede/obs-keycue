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
`install-plugin.ps1` bietet eine schreibfreie Vorschau, `-WhatIf` und eine
verifizierte Kopie mit Sicherung ersetzter Dateien. Aufruf siehe Installationsanleitung.
`obs-request.ps1`, `obs-client.mjs` und `obs-test-session.mjs` sind lokale Werkzeuge
für die eigene authentifizierte OBS-Testinstanz. Aufnahmen und Konfiguration bleiben in `.local/`.

Die lokale Standardrichtlinie blockiert den direkten Skriptstart. Der Parameter
`-ExecutionPolicy RemoteSigned` gilt nur für den gestarteten PowerShell-Prozess;
Benutzer- und Systemeinstellungen bleiben unverändert. Organisatorisch
erzwungene Richtlinien haben weiterhin Vorrang.

`package-plugin.ps1` erstellt ein ZIP mit Anleitung, Build-Metadaten und Hashes.
`restore-plugin.ps1` nimmt eine Installation anhand der gesicherten Quittung zurück.
`test-installation.ps1 -PreviousPackage <Ordner>` prüft Vorschau, Update, Rücknahme
und Konflikterhalt ausschließlich unter `.local/installation-tests`.

`test-linux-core.ps1 -Distribution <Name>` erzeugt einen Linux-Crossbuild und
führt ihn in einer vorhandenen WSL-Distribution aus. `linux-environment-probe.py`
prüft ausschließlich Verbindungen und Fähigkeitsflags, ohne Tastaturerfassung.
