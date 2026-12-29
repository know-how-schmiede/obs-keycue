# KeyCue OBS – Bilddateien und Generierung

Die beiden Projektbilder wurden am 2026-12-29 mit dem eingebauten Imagegen-Werkzeug erstellt. Die generierten PNGs wurden unverändert ins Repository übernommen.

- [Logo mit transparentem Außenbereich](keycue-logo.png): Tastenkappe mit cyanfarbenem K und warmem Schmiede-Akzent. Qt erzeugt die benötigten Fenster-/Anzeigengrößen direkt aus diesem Master.
- [README-Banner](keycue-banner.png): breite Fassung mit Projektname, Funktionsbeschreibung und Know-How-Schmiede-Verweis. Keine Versionsnummer im Bild.

Der Website-Verweis lautet https://know-how-schmiede.de/ und wurde anhand des [offiziellen Impressums](https://know-how-schmiede.de/impressum/) dem Projektinhaber zugeordnet.

Das Logo wird über `src/ui/keycue_branding.qrc` in die DLL eingebettet. Banner und Original-Logo liegen zusätzlich im ZIP unter `images/`, damit die README auch entpackt funktioniert. Das Plugin lädt keine Bilddateien aus dem Internet. Der Website-Link wird erst nach Benutzerklick geöffnet.

## Logo-Prompt (verbatim)

```text
Use case: logo-brand. Asset type: production application icon for KeyCue OBS, a native keyboard-shortcut overlay plugin by Know-How-Schmiede. Create one original, polished, compact square logo mark, not a presentation sheet. Genuine transparent background outside the mark. A dark navy rounded keyboard keycap with a bold, beautifully balanced cyan abstract K; the K combines a vertical keyboard-key stem and two directional cue/play-like cuts. A single small warm amber forge-spark accent near the upper right suggests the Schmiede, understated. Flat geometric graphics with crisp edges, excellent legibility at 16, 24 and 32 pixels, generous but not excessive clear space (mark fills about 84% of square). Palette navy #121823, cyan #38D9E8, off-white #EEF3F8, amber #FFB454. Front-facing, no perspective, no photo, no 3D mockup, no tiny details, no gradients, no checkerboard, no watermark, no frame outside the keycap. The mark must work on both dark and light UI. No typography other than the abstract K, no words, no OBS swirl, no imitation of an existing logo.
```

## Banner-Prompt (verbatim)

Als Identitätsreferenz wurde das zuvor generierte Logo verwendet.

```text
Use case: logo-brand. Asset type: a finished GitHub README banner for the native OBS plugin KeyCue OBS. Use the immediately preceding generated square keycap/K/cyan/amber-spark logo as the exact visual identity reference; preserve its recognizable K silhouette, navy rounded keycap and single amber forge spark. Create one polished wide panoramic banner, approximately 3:1 aspect ratio, suitable as a README header. Deep midnight navy background #121823 with very subtle precise circuit/shortcut connection lines, spacious clean professional layout. Large logo on the left, very large clean off-white sans-serif title to its right reading exactly "KeyCue OBS". Under title a smaller cyan line reading exactly "Tastenkürzel-Overlay für OBS Studio". At lower right discreet attribution reading exactly "Ein Projekt der Know-How-Schmiede". Spell all words accurately including ü and hyphens; no other text. On the far right only a restrained pair of keyboard keycaps suggesting a shortcut, not a screenshot. Flat graphic, crisp elegant typography, high readability, no visual clutter, no mockup, no photographic texture, no watermark, no OBS swirl. Keep generous safe margins, entire title and attribution fully inside frame. No version number, so banner stays valid across releases.
```

