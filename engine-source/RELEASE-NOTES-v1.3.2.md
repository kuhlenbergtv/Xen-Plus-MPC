# Xen Plus v1.3.2 — release notes

One feature on top of v1.3.1: the BROWSE page's sound library is now a
tappable two-state grid. Sound, the 926 programs, their category order,
the Q-Link maps and project compatibility are unchanged.

## The category / sound grid

The BROWSE page used to show the library only through the CATEGORY,
SOUND and PROGRAM knobs. It now opens on the library itself:

- **State A — categories.** Under a "SOUND LIBRARY - PICK A CATEGORY"
  heading, a 5×4 grid of category buttons with their sound counts (Init
  1, Piano 74, Keys/EP 85, Organ 14, Synth Lead 72, Synth Pad 107, Synth
  40, Bass 101, Strings 82, Brass 17, SynBrass 5, Woodwind 13, Guitar
  12, Plucks 67, Bells/Mallets 90, Choir/Vox 67, Drums/Perc 42, Arp 14,
  LoFi 6, FX/Atmos 17 — 926 in all). The category of the current program
  is lit. Tap a category and the engine loads its first program (the
  same jump the CATEGORY knob has always made) and the grid flips to
  State B. Turning the CATEGORY knob or its Q-Link does the same.
- **State B — sounds.** The category's sounds as a 4×4 grid of tappable
  names, 16 per page, each labelled with its library number (the flat
  001–926 program number, so a sound keeps the number the header and
  the PROGRAM knob use). The current sound is lit. Tap a name to load
  it. The **<** / **>** buttons step pages (the readout between them
  shows "page / pages", clamped at both ends; stepping pages never
  changes the loaded program), and **< CATEGORIES** returns to State A
  with the current category lit. Slots past the end of a category are
  blank and inert.
- **User Samples.** If WAV files are loaded from
  `Content/user/samples`, a **User Samples** button appears beside the
  heading on State A and opens the same sound grid for them. (It sits
  on the heading row rather than in the grid: a fifth grid row would
  collide with the library knobs. The button only exists when the
  category does — the 21st Category step is not in the parameter until
  user WAVs are loaded, so the button is hidden by the data model, the
  one legitimate use of that gate.)
- The header, the three library knobs and the rest of the page are
  untouched, and every existing path still works exactly as in v1.3.1:
  the preset arrows and the PROGRAM knob walk all 926 programs flat
  (the grid follows — the shown page, the lit slot and the title track
  the current program however it changes), the SOUND knob walks inside
  the category clamped, and the data wheel still edits the focused
  PROGRAM control.

## How it is built

- The names in the grid are **rendered by the engine from the real
  program table**, never painted into the artwork (the Gemini browser
  lesson). Twenty-three append-only parameters (873–895, none of them
  automatable) carry the grid: a view state (873), the shown page
  (874), a slot-pick input (875), two momentary page triggers (876/877,
  the v1.3.1 ON-set law with the engine reset), a lit-slot readout
  (878), sixteen slot readouts whose values are program indices and
  whose display strings are "NN Name" (879–894), and a category-title
  readout (895, "Name - N sounds"). Old projects load unchanged — the
  new parameters simply default — and the program order is untouched.
- The two states are plain always-shown components switched by the
  skin's conditional-visibility gate on the view parameter. There are
  no FilterEmptyStrings or data-model Hide gates on the list keys or
  labels; empty slots render as empty labels because the engine says
  so, and tapping one does nothing.
- Category buttons are a 21-step radio group on the Category parameter
  (buttonId = category index), the v1.1.3 cat-button pattern with baked
  name+count art. Slot buttons are a 16-step radio input on the pick
  parameter; the engine loads the slot's program and resets the input
  to idle, so every tap is a fresh change, and the lit state comes only
  from the engine's lit-slot readout.
- **Q-Links are unchanged.** Tab 2 already binds every Q-Link-class
  control exactly once in reading order (Q1 Transpose, Q2 Level, Q3 Rev
  Send, Q4 Category, Q5 Sound, Q6 Program — completed in v1.3.1). The
  grid's controls are tap / momentary / view-state class, which this
  family leaves unbound by design (the WRITE and preset-arrow
  precedent), and the big knob keeps working on the page's PROGRAM
  control. `Q-Links.json` is byte-identical to v1.3.1, as are the other
  three tabs.
- Two placement notes against the approved stage composite: the page
  stepper and the User Samples button sit a little further left than
  drawn, because the drawn positions overlap the REV SEND knob card's
  value readout (its bounds run to y302, and covering a live readout is
  a defect, not a layout choice). Everything else is at the drawn
  geometry, in the drawn palette, with the painted "SOUND LIBRARY"
  heading erased from the background (the heading is a live label now).

## Proof (desk, through the real VST2 entry path)

Driven with the repo's ctypes host (setParameter / getParameter /
effGetParamDisplay / processReplacing, with the MPC's automate echo on):

- All 926 programs load by the Program parameter with unique names and
  finite rendered audio; a chunk round-trip keeps the program.
- Every category tap lands on that category's first program (checked
  against `LIBRARY-MAP-v1.3.0.txt`), flips to the sound view, shows the
  right "Name - N sounds" title, the right first slot and the lit slot.
- Piano walked end to end: slot picks load the right programs and reset
  to idle; the page stepper clamps at page 1 and page 5 of 5 and never
  moves the program; a pick past the category's end (page 5, slot 16 of
  74 sounds) is a no-op; the last slot loads the last Piano program.
- Back returns to the category grid; re-tapping the current category
  reopens its grid on the current program's page; a Program-knob jump
  to another category moves the shown page, title and lit slot with it.
- Regressions: the preset arrows still step on ON sets only and clamp
  at 001/926; the SOUND knob still walks inside the category; the
  no-popup skin test reports exactly the shipped v1.3.1 result (the two
  pre-existing knob-overlay findings in the shared card definitions,
  none from the grid).

First load on a real MPC is still the hardware proof, as with every
release.

## Census vs v1.3.1

Only these package entries differ: the two VST binaries (the grid
engine), `Plugin Skins/TUI.json` (91 added BROWSE instances),
`Plugin Skins/bg_browse.png` (the painted heading erased), the new grid
art (`catbrowse_*`, `usercat_*`, `slotcell.png`, `slothl.png`,
`back_*`, `pageprev/next.png`), `plugin.json` and `version.xml`
(stamps), and the version/feature lines in `README.md`, `MANUAL.md` and
`INSTALL.txt`. The wave bank, `Q-Links.json`, all other skin entries
and the 926 programs are byte-identical to v1.3.1.
