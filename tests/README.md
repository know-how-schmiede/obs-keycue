# Tests

Der [Prüfplan](../docs/PRUEFPLAN.md) trennt Bestandsaufnahme, Kerntests und
reale OBS-Tests. Automatisierte C++-Tests werden mit der Implementierung ergänzt.
Sie sollen Verhalten und Fehlerfälle prüfen; OBS-Aufnahmen ersetzen sie nicht.

Aktuell gibt es ausschließlich die Projektprüfung:

```powershell
powershell -NoProfile -ExecutionPolicy RemoteSigned -File .\tools\check-project.ps1
```

Vom Repository-Hauptverzeichnis ausführen. Das ist kein Plugin-Funktionstest.
