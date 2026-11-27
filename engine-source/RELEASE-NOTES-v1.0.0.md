# Pure Zen v1.0.0

The factory sample library and the 176 factory programs are now
categorised.

## What's new

- 20 instrument categories: Init, Piano, Keys/EP, Organ, Synth Lead,
  Synth Pad, Synth, Bass, Strings, Brass, SynBrass, Woodwind, Guitar,
  Plucks, Bells/Mallets, Choir/Vox, Drums/Perc, Arp, LoFi, FX/Atmos.
  Only categories the library actually contains are used.
- Factory programs are grouped in that order in the host program list.
- PLAY has a Library row: **Category** jumps to the first program in
  that category, **Program** selects among all 176 (labels are
  `Category: Name`). Q11 is Category, Q12 is Program. The header
  category kicker is live, instead of a baked "SYNTH".
- Every wave group has a category. The Part PCM menu shows
  `Category: Group` (for example `Piano: Upright`). Wave IDs are
  unchanged, so the sound of a given wave does not change.
- Six programs were recategorised (Ledger Clavi and Harpsichord Study
  to Keys/EP; Steel Porch, Worn Six-String, Thumb And Wire and
  Strumstick Porch to Guitar). Their audio is unchanged.

## Compatibility

- Parameter IDs 0–865 are unchanged. Program (866) and Category (867) are append-only browse controls. Tone Category (38) is still metadata only and does not jump the program, so v0.9.9 sessions restore safely.
- Sessions from v0.5 through v0.9.9 still load. A v0.9.9 session
  restores the same tone; Category may show a clearer label, and its
  0..1 value can shift because Guitar was appended. The stored index
  is kept.
- Factory audio is bit-identical to v0.9.9 when programs are matched
  by name. Program *numbers* in the host list have changed because
  the bank is now grouped. Pick programs by name, or use Category +
  Program on PLAY.
- FX Type still auto-switches its FX on. The Type-only gap is
  unchanged (see MANUAL §26).
- Licences stay CC0 or CC BY, with credits in Content/waves.

The touchscreen stays three pages: PLAY, SOUND and FX.
