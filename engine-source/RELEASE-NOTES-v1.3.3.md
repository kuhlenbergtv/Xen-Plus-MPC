# Xen Plus v1.3.3 — release notes

A polish release on top of v1.3.2: two defects fixed, both in the
touchscreen skin. Sound, the 926 programs, their category order, the
Q-Link maps and project compatibility are unchanged.

## What was wrong

- **A knob-overlay popup was still wired up.** Six knob-card definitions
  (the shared cards behind nearly every knob on all four pages) each
  carried Double Click and Enter Pressed actions that open the MPC's
  generic knob-overlay window, and the skin imported that overlay. The
  construction was left over from an old base skin; the fleet rule is
  that knobs drag only and no control opens a popup — the manual has
  always said "No control opens a pop-up menu or list window", and the
  plug-in's own `tools/no_popup_test.py` failed on exactly these
  actions.
- **The browser tile was stale.** The picture the MPC Instruments
  browser shows for Xen Plus dated from v1.2.11 and no longer matched
  the plug-in's face — it showed an anonymous dark grid with no trace
  of the product.

## The fix

- `tools/skin_v133.py` (the family's skin-transform route) removes all
  12 Show Overlay actions — each knob card keeps exactly its Mouse Down
  → Q-Link action, the same form the no-popup card variants already
  used — and drops the Generic Knob Overlay import. Nothing else in the
  skin moved: tabs, instances, bounds, bindings and images are asserted
  unchanged by the transform, and Q-Links.json is untouched.
- The browser tile is regenerated as the standard centre-crop of the
  current BASIC face (270×110), verified by crop-matching against the
  shipped face plate.

## Proof

- `tools/no_popup_test.py` on the shipped skin: **ALL PASSED** (it
  reported exactly the 2 overlay failures on v1.3.2).
- The SDK validator on the rebuilt package folder: **0 errors,
  0 warnings**.
- `tools/browse_grid_test.py` re-run in full on the rebuilt engine:
  **ALL PASS** — all 926 programs load with unique names and finite
  renders, every category tap lands on its first program, the sound
  grid's picks, page stepper clamps and back button behave, the preset
  arrows step only on ON sets, and the chunk round-trip holds — so the
  v1.3.2 browse grid cannot regress under the new skin.
- The engine is untouched: a clean rebuild of the release source
  reproduces the shipped v1.3.2 arm32 and arm64 binaries byte-for-byte.

## Package census vs v1.3.2

Exactly these entries differ: `Plugin Skins/TUI.json`,
`Plugin Skins/browser_images/soundsmode.png`, `plugin.json`,
`version.xml` (1.3.3.0, uiversion held at 0.1.0.0), `INSTALL.txt`,
`README.md`, `MANUAL.md`. The two binaries, the wave bank, Q-Links.json
and every other file are byte-identical.
