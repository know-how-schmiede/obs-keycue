# Werkzeuge

`check-project.ps1` prüft die Projektstruktur, Versionskonsistenz,
lokale Markdown-Dateiverweise und PowerShell-Syntax. Es liest ausschließlich
Repo-Dateien und verändert weder OBS noch die Rechnerkonfiguration.

Vom Repository-Hauptverzeichnis:

```powershell
powershell -NoProfile -ExecutionPolicy RemoteSigned -File .\tools\check-project.ps1
```

Build-, Paket- und Installationsskripte werden erst mit den zugehörigen
Funktionen ergänzt und gegen die reale Umgebung geprüft.

Die lokale Standardrichtlinie blockiert den direkten Skriptstart. Der Parameter
`-ExecutionPolicy RemoteSigned` gilt nur für den gestarteten PowerShell-Prozess;
Benutzer- und Systemeinstellungen bleiben unverändert. Organisatorisch
erzwungene Richtlinien haben weiterhin Vorrang.
