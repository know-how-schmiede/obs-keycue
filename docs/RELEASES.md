# GitHub-Releases erstellen

## Stand und Freigabe

Der Workflow [Windows build and release draft](../.github/workflows/windows-release.yml)
ist lokal eingerichtet. Der erste Lauf auf GitHub und der erste dort angelegte
Release-Entwurf sind noch offen. Die Plugin-Version bleibt **0.8.0**: Dieser
Nachtrag ergänzt die Release-Werkzeuge und ändert kein Plugin-Verhalten.
Der installierte und bisher paketierte Stand bezieht sich weiterhin auf Code-Commit
`90262c8`. Ein GitHub-Build erhält die Commit-ID des dort ausgecheckten Standes.

Push, das Übertragen eines Versionstags und die öffentliche Veröffentlichung
werden gemäß [Arbeitsregeln](../AGENTS.md) separat beauftragt. Der Workflow
legt einen **Entwurf** an, sobald ein freigegebener Versionstag
auf GitHub vorhanden ist. Die öffentliche Freigabe erfolgt anschließend bewusst
unter **Releases → Entwurf bearbeiten → Publish release**.

## Was automatisch geschieht

| Auslöser | Ergebnis nach erfolgreichen Prüfungen |
| --- | --- |
| Push auf `main` oder Pull Request | Windows-Build und herunterladbares Actions-Artefakt, kein Release |
| Manueller Lauf auf einem Branch | Windows-Build und Actions-Artefakt, kein Release |
| Push eines Tags `vMAJOR.MINOR.PATCH` | Windows-Build, Actions-Artefakt und Release-Entwurf |
| Manueller Lauf mit vorhandenem Versionstag als Ref | Derselbe Ablauf wie beim Tag-Push |

Der Tag muss exakt `v` plus [VERSION](../VERSION) heißen und auf den
ausgecheckten Commit zeigen; auch annotierte Tags werden auf ihren Commit aufgelöst.
Abweichungen werden vor dem Download der Build-Abhängigkeiten abgewiesen.
Versionen `0.x.y` erhalten das GitHub-Merkmal **Pre-release**. Alle Entwürfe
werden zunächst mit `latest=false` angelegt. Eine spätere stabile Freigabe
erfordert die vollständige Windows-Abnahme aus dem [Prüfplan](PRUEFPLAN.md).

Der Build läuft auf `windows-2022` mit Visual Studio 2022, den in
`buildspec.json` festgelegten und SHA256-geprüften OBS-/Qt-Abhängigkeiten,
`KEYCUE_TEST_DIAGNOSTICS=OFF` und den sechs nativen Testprogrammen.
Er installiert nur nach `dist/` im Runner-Arbeitsverzeichnis, niemals in eine
OBS-Installation. Release-Prüfungen arbeiten mit isolierten Testdateien.

Das Actions-Artefakt enthält das Windows-x64-ZIP, dessen `.zip.sha256`,
`release-notes.md` und `release-info.json`; es wird 30 Tage aufbewahrt.
Der Release-Entwurf erhält das ZIP und die Prüfsummendatei als Downloads.
Die Beschreibung stammt aus dem aktuellen Versionsabschnitt von `timeline.md`
und enthält Version, Commit, SDK-/Qt-Angaben sowie die Vorabversionsgrenzen.
Ein erfolgreicher CI-Lauf ist keine neue reale OBS-/Tastaturabnahme.

## Ersten Release vorbereiten

1. Änderungen prüfen, Tests ausführen und lokal committen. `VERSION`, erster
   Timeline-Eintrag, Dokumentation und gewünschter Tag müssen zusammenpassen.
2. Push des geprüften Commits separat freigeben lassen. Nach dem Push auf `main`
   unter **Actions → Windows build and release draft** den ersten Build prüfen.
3. Erst nach erfolgreichem Branch-Build einen Tag für den freigegebenen Commit
   anlegen und dessen Push freigeben lassen. Für den aktuellen Versionsstand:

   ```powershell
   git tag -a v0.8.0 FREIGEGEBENE_COMMIT_ID -m "KeyCue OBS 0.8.0"
   git push origin v0.8.0
   ```

   Die Platzhalter-ID vor Ausführung durch den tatsächlich geprüften Commit
   ersetzen. Bestehende Tags nicht verschieben. Ältere Meilensteine werden nicht
   rückwirkend als installierbare Releases angelegt.
4. Nach dem Tag-Build unter **Releases** den Entwurf öffnen. **Pre-release**,
   Beschreibung, ZIP, Prüfsumme und Installationsanleitung kontrollieren.
5. Öffentliche Veröffentlichung separat beauftragen beziehungsweise selbst
   ausdrücklich über **Publish release** ausführen. Für 0.8.0 bleibt das
   Merkmal **Pre-release** gesetzt.

Für einen späteren manuellen Lauf muss die Workflowdatei auf dem Standardbranch
vorhanden sein. Mit GitHub CLI lässt sich ein vorhandener Tag ausdrücklich wählen:

```powershell
gh workflow run windows-release.yml --ref v0.8.0
```

## Lokale Prüfung und Fehlerbehandlung

```powershell
powershell -NoProfile -ExecutionPolicy RemoteSigned -File .\tools\test-release.ps1
powershell -NoProfile -ExecutionPolicy RemoteSigned -File .\tools\prepare-release.ps1 -ValidateOnly
```

`-ValidateOnly` prüft Version, Timeline und optional `-Tag`, ohne Dateien zu
schreiben. Ohne diesen Schalter verlangt das Skript einen sauberen Git-Stand
sowie ein ZIP für genau dessen Commit. Nach einem frischen Build und Paketlauf:

```powershell
powershell -NoProfile -ExecutionPolicy RemoteSigned -File .\tools\prepare-release.ps1 -Tag v0.8.0
```

Ein vorhandenes lokales Versionsarchiv wird nicht überschrieben; das historische
ZIP mit Commit `90262c8` kann nicht als Paket eines neueren Commits ausgegeben
werden. Der CI-Runner erstellt das Paket in seinem frischen Checkout neu.

Geprüft werden ZIP-SHA256, alle Manifest-Dateien, zusätzliche oder doppelte
Dateien, unsichere Pfade, notwendige Ressourcen, Paketversion, Commit und
ausgeschaltete Testdiagnose. Die SHA256-Datei nutzt ASCII mit LF-Zeilenende,
damit derselbe Nachweis im Windows-Build und im Linux-Releasejob geprüft wird.
Der Buildjob hat nur Leserechte; ausschließlich der Tag-Releasejob erhält
`contents: write`. Actions sind an vollständige Commit-IDs gebunden.

Bei fehlgeschlagenem Build wird kein Entwurf angelegt. Ein Fehler während des
Uploads kann einen unvollständigen Entwurf hinterlassen. Vor einem erneuten
Tag-Lauf diesen eigenen Entwurf prüfen und gegebenenfalls ausdrücklich löschen.
Der Workflow verwendet kein `--clobber` und überschreibt keine bestehenden
Release-Downloads. Bereits veröffentlichte Releases und Tags bleiben erhalten;
Korrekturen bekommen eine neue Version.

Grundlagen: [GitHub: Releases verwalten](https://docs.github.com/en/repositories/releasing-projects-on-github/managing-releases-in-a-repository),
[GitHub CLI: gh release create](https://cli.github.com/manual/gh_release_create),
[Workflow-Auslöser](https://docs.github.com/en/actions/reference/workflows-and-actions/events-that-trigger-workflows).
