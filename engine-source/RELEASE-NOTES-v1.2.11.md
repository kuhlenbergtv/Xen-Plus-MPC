# Xen Plus v1.2.11 — renamed, borderless touchscreen, polish

## Rename
The instrument is now **Xen Plus** (it was called Xenology from v1.2.8 to v1.2.10). The name is
changed everywhere the host looks, as the v1.2.9 lesson requires:

| Where | Before | Now |
| --- | --- | --- |
| `src/product.h` kName / kFullName | XENOLOGY | Xen Plus / Xen Plus by AC3 Technologies |
| `src/product.h` kFolder | AC3 Technologies - VST - XENOLOGY | AC3 Technologies - VST - Xen Plus |
| `src/product.h` kSlug (names the .so files) | xenology | xen-plus |
| binaries | xenology-arm32.so / xenology-arm64.so | xen-plus-arm32.so / xen-plus-arm64.so |
| `plugin.json` name, file32, file64 | XENOLOGY, xenology-… | Xen Plus, xen-plus-… |
| header art in every page background | XENOLOGY | XEN PLUS |
| docs, LICENSE, Content/waves notices | Xenology / Pure Zen | Xen Plus |

The plugin ID (`PuZn`) is unchanged, so existing projects load into Xen Plus.
Internal source names (class `PureZen`, `purezen-dsp`/`purezen-fx` folders, source comments) and
git history are untouched; they are not shown to users.

**Install note:** delete the old `AC3 Technologies - VST - XENOLOGY` folder before installing, and
move any WAVs from its `Content/user/samples` into the new folder.

## Touchscreen
The page backgrounds had a dark outer border: a 4 px near-black margin, a 2 px light highlight stroke
on the top and left edge, rounded plate corners of about 12 px, and then the outlines and rounded corners
of the two big panels about 22 px in from the window edge. Every page is now zoomed **1.0475x**
(crop x 29..1251, y 0..599.5 of the old 1280x628 art, scaled to fill 1280x628), which crops all of that
away. The two big panels bleed off the left, right and bottom edges; only the panel under the header and
the separator between the two panels remain. No stroke, margin or rounded corner is left at any window edge.

- The grey plate is gone: the header bar (RGB 38,38,38) and the grey band between the two panels
  (38,38,38 with 58/42 highlight and 0/6 rim rows) are now the panel black (20,20,20), so the screen is
  one dark surface; a 1 px (30,30,30) hairline marks the header edge and the panel split.
- In the "XEN PLUS" wordmark only the P is teal; "XEN" and "LUS" are white.
- **Polish pass** (`tools/polish_xenplus_skin.py`, run on the zoomed skin):
  - The four page backgrounds are redrawn procedurally at native 1280x628 on a flat 20,20,20 surface:
    whole-pixel 1 px hairlines (header edge y=101, panel split y=372), 1 px dividers, a 2 px teal
    rule under the section title, the section titles (Titillium Web SemiBold, one size and tracking),
    PRESET and the FX group titles, tab pills and the PARTIALS OSC > FILTER > AMP/EQ pills. Nothing in the
    background is a resampled edge any more; the wordmark is redrawn with its ink starting exactly at the
    20 px margin (AC3 TECHNOLOGIES, XEN PLUS with only the P teal, FOUR-PARTIAL WORKSTATION).
  - Knob film strips are rendered at the exact size each knob is shown (50, 64 and 100 px,
    `knob_uni_50/64/100.png`, same 127 frames and the same look as before) so the firmware no longer
    rescales an 84 px strip (it used to enlarge it to 101 px). Chevrons are redrawn at 30x21 and shown 1:1.
    The BASIC keyboard strip is shown 1:1 (1232x127, x=24) instead of stretched to 1256x163.
  - One grid: 20 px side margins; tabs equal width (128, 10 px gaps) centred between the wordmark and the
    knobs; the tabs, KEYS, MIDI TRANSPOSE and LEVEL share one centre line (y=36); KEYS, WRITE and the
    section rules end at the same right margin; WRITE sits on the preset "Init" row and the REV SEND knob
    on the big preset-name row; BROWSE preset block moved to the left margin (chevrons at x=20, text at
    x=70) and down 9 px to balance the panel; the lower-panel knobs are vertically centred between the
    teal rule and the window bottom; FX is three equal columns centred on the window (it was 38 px off
    centre); the BASIC mode buttons sit on the 20 px margin.
  - Every knob card uses one rule: knob centred, name and value centred under it with equal gaps; label
    font heights are whole pixels (12/14 top row, 13/15 small knobs, 14/16 large knobs; preset text 19/52,
    tuning 16). Only bounds, font heights, film-strip and chevron file names changed in TUI.json.
  - The off-state bitmaps of the teal buttons (tabs' look-alikes: WRITE, partial, mode, FX and category
    buttons) get a faint 1 px lighter rim (52,92,97) so they read on the black; KEYS is unchanged.
  - Decoded RAM of the referenced skin images: 97.6 MB -> 102.4 MB (+4.8 MB: three exact-size knob strips,
    10.4 MB, replace the single 84 px strip, 3.6 MB; the 80 MB keyboard strip dominates as before).
- The BASIC page section title is **TONE** (over the mode buttons and the CUTOFF / RESONANCE / ATTACK /
  RELEASE / VIBRATO knobs, and over the keyboard view). It used to say LEVEL, which was also the name of
  the header output-level knob.
- QA follow-ups on the polish pass: the FX page's compact knobs are the same 50 px size as in v1.2.10
  (the polish pass had drawn them at 64 px); the "A = 440.0 Hz" tuning readout is one teal colour with a
  clearer gap after "A ="; the FX column dividers sit on equal thirds of the window.
- TUI.json is otherwise identical to v1.2.10 (including the no-popup Program/FX controls); Q-Links.json,
  qlinkBoundsData, parameter handles and `uiversion` are unchanged.
- Stale, unreferenced images that still carried the old name (`approved-studio-mockup.png`,
  `bg_play.png`, `bg_sound.png`, and the four `*-ui-preview.png`) are removed from the skin.
- `tools/make_xenplus_skin.py` then `tools/polish_xenplus_skin.py` reproduce the skin from the v1.2.10 Plugin Skins folder;
  `tools/check_xenplus_skin.py` runs the desk checks (including a no-frame check on the page edges);
  `tools/preview_tab.py` renders a stand-in preview.
  `engine-source/skins/` now holds the shipped skin (the older generator scripts `make_skins.py`,
  `make_studio_ui.py` and `render_preview.py` describe the v1.1.x skin and are no longer the source).

## Audio and engine
Source unchanged except the product identity strings (and the "not a Xen Plus bank." error text).
Verified against the shipped v1.2.10 engine (xenology-arm64.so), both run under qemu-aarch64:

- Parameter dump (host_sim `dump`): 871 parameters and 926 program names identical; only `name`
  (XENOLOGY -> Xen Plus) and `version` (1209 -> 1211) differ.
- SDK validator (`tools/validate.py`): 0 errors, 0 warnings; the name in plugin.json matches the binary.
- Render of all 926 factory programs (4-note chord, 0.5 s held + 0.25 s release, one fresh process per
  program): 568 programs are bit-identical. The other 358 differ, but every one of them also differs
  between two runs of the *shipped* v1.2.10 engine and/or between two runs of the new engine (258 and 208
  of the 358 respectively); none is stable-but-different. The engine is not run-to-run deterministic
  under emulation (an elapsed-time quality governor in `engine.h` reads `steady_clock`), as the v1.2.9
  notes already recorded for 7 programs. Peak levels are the same.
- Build: `python3 tools/build.py engine-source --target all` (stock SDK framework, zig). The final
  binaries are xen-plus-arm32.so sha256 e3120665e3d9eaa40df58729026dc48dbc377780287fd5baa399ce755d4ce3c8 and
  xen-plus-arm64.so sha256 e79e142799402edc76b9a872aa6a512f2e7d0927dd90c1739d5fc798e3710b9f.
  (The shipped v1.2.10 binaries were built against a different SDK framework copy, so the new binaries are
  not byte-identical to them; the parameter dump and renders above are the equivalence evidence.)
