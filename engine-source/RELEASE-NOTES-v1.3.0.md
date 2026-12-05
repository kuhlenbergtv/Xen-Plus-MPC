# Xen Plus v1.3.0 — release notes

A library-order, preset-arrow and page-order release. No tone, wave or
effect changed. Audio proof (offline renderer, fresh instance per
program, compared by name against a build of the v1.2.12 source):
889 of 926 programs render bit-identical; the other 37 differ only in
free-running detail — every program's peak level is identical (0.000 dB
max difference across all 926) and RMS matches inside the engine's own
run-to-run variation, measured against a baseline-vs-baseline control
(the engine is not bit-deterministic on those programs in v1.2.12
either). The four programs that are silent under the renderer's low
test chord (Piccolo Bright, Glock Sparrow, Hand Drum, Percussion Rack)
are silent in v1.2.12 too; the drum kits were additionally swept across
their full note range and play note-for-note as before.

## Categories: the library is now stored in category order

Through v1.2.12 the factory list was three historical blocks (the
original 196, the v1.2.0 additions, the v1.2.3 additions and the ZP-500
pack) appended in arrival order, so categories were interleaved — 548
category runs across the 926 programs — and stepping through the library
jumped between instrument families. In v1.3.0 the factory list is
regrouped into one unbroken block per category, in the BROWSE page's
category order:

Init 1 · Piano 74 · Keys/EP 85 · Organ 14 · Synth Lead 72 ·
Synth Pad 107 · Synth 40 · Bass 101 · Strings 82 · Brass 17 ·
SynBrass 5 · Woodwind 13 · Guitar 12 · Plucks 67 · Bells/Mallets 90 ·
Choir/Vox 67 · Drums/Perc 42 · Arp 14 · LoFi 6 · FX/Atmos 17.

Every preset keeps the category it already carried (the categories come
from the tones' own data; nothing was re-categorised), the first program
is still Init Tone, and programs from your own WAV files still appear
after the factory list in the User Samples category. The full map is
`LIBRARY-MAP-v1.3.0.txt`; counts and block ranges are in `LIBRARY.md`.

Program *numbers* moved — that is the point of the regrouping. Projects
are safe: a project saved in v1.1.3–v1.2.12 loads onto the same program
by name (the saved number is remapped on load, and a program number the
host re-sends right after loading is mapped once, for two seconds — the
same one-shot pattern the v1.1.3 and v1.2.0 upgrades used; projects from
before v1.1.3 take the older remap as before). When you pick a program
yourself after upgrading, pick it by name, or use Category + Sound.

## Preset arrows now step by tap

The up/down arrows beside the program name were pictures: tapping them
only focused the Program knob. They are now real buttons on every page
(new parameters 871 Prog Prev and 872 Prog Next): one tap steps one
preset — up = next, down = previous — clamped at the first and last
preset, exactly like the Program knob's own behaviour. They scroll in
place and never open the knob overlay; the v1.2.10 overlay-free Program
knob is untouched, and all Q-Link behaviour is unchanged. The chevron
art and its position are the same pixels as before.

## BASIC and BROWSE swap places

BASIC is now the first page and BROWSE the second (function keys 1 and
2). Each page keeps its full contents, control bindings and its own
Q-Link map — the maps travelled with their pages. FX and PARTIALS are
unchanged.

## Housekeeping

Version stamps move to 1.3.0 (`product.h`, `plugin.json`, docs). The
LICENCE still names Xen Plus; the package keeps the browser thumbnail,
zeroed Q-Link boxes, and `uiversion` 0.1.0.0. First load on a real
MPC remains the hardware proof, as with every release.
