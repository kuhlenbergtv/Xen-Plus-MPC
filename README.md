![Xen Plus — face](<ui-source/Plugin Skins/studio-ui-preview.png>)

# Xen Plus

**AC3 Technologies MPC synthesizer plugin**

Xen Plus is a sound library and instrument plugin for the Akai MPC plugin format. This repository hosts the finished MPC package.

## Release

- Version: 1.3.5
- Factory library: 982 programs
- Wave-ROM bank: about 234 MB (`Content/waves/bank.bin`, 244,859,320 bytes), included in the zip
- Package: `xen-plus-1.3.5-mpc.zip` (attached to the GitHub release)

Download the ZIP, then install it through the MPC plugin installation flow for your system.

**Upgrading from an older build (called Xenology or Pure Zen): delete the old
plugin folder from `VST2 Plugins` first** — `AC3 Technologies - VST - XENOLOGY` or
`AC3 Technologies - VST - Pure Zen`. The plugin ID is unchanged, so two folders would
fight over the same plugin. Existing projects still load into Xen Plus. If you keep your
own WAVs in the old folder's `Content/user/samples`, move them into
`AC3 Technologies - VST - Xen Plus/Content/user/samples`. See `engine-source/RELEASE-NOTES-v1.2.11.md`.

The zip includes the user manual (`MANUAL.md`), `INSTALL.txt`, `README.md`, `FX_GUIDE.md`, `LIBRARY.md`, `SAMPLE-LOADING.md`, and an empty `Content/user/samples` folder. Drop your own WAV files in that folder and reload Xen Plus; if the folder is missing, create it yourself. The plugin does not create it at runtime.

## v1.3.5 — Xen+ rebrand finished

- The last traces of the retired **Zen+** name are swapped for **Xen+**: this page's face preview now shows the current Xen Plus face (it still showed the old Zen+ face), the leftover Zen+ readme is renamed and retitled, the wave bank's provenance labels and the plugin description now say Xen-Plus 500, and the keys filmstrip files are renamed from `zenplus_keys*` to `xenplus_keys*` to match.
- The MPC browser tile is regenerated as the true centre-crop of the current BASIC face.
- Sound, the 982-program library, categories and Q-Links are unchanged from v1.3.4; the plugin ID (PuZn) is unchanged. See `engine-source/RELEASE-NOTES-v1.3.5.md`.

## v1.3.4 — Acoustic + Trap: 56 new factory programs

- Two new categories designed on the engine itself: **Acoustic** (28) — plucked, strummed and struck acoustic voices from the Core wave ROM's own acoustic groups — and **Trap** (28) — pitched 808 basses, bells, plucks, mono leads, dark pads and keys, orchestral stabs. Library: 926 → 982 programs, 20 → 22 categories.
- The new categories are appended at the end of the browse order, so every v1.3.0 program keeps its index and all v1.3.x projects load unchanged. The BROWSE category grid reflows from 5 to 6 columns to fit all 22 categories in the same band. See `engine-source/RELEASE-NOTES-v1.3.4.md`.

## v1.3.3 — knob-overlay popup removed, browser tile regenerated

- The knobs drag only: the double-click / Enter knob-overlay popup left over from an old base skin is removed from all six knob-card definitions, and the Generic Knob Overlay import it needed is dropped — no knob on any page can open a popup (the fleet no-popup rule; the product's own `no_popup_test.py` now passes in full).
- The MPC browser tile is regenerated as a centre-crop of the current BASIC face; the old tile dated from v1.2.11 and no longer matched the plug-in's face.
- Sound, the 926 programs, their category order, the Q-Link maps and project compatibility are unchanged from v1.3.2. See `engine-source/RELEASE-NOTES-v1.3.3.md`.

## v1.3.2 — the tappable category/sound library on BROWSE

- The BROWSE page now opens on a grid of the 20 factory categories with their sound counts, the current category lit. Tap a category and the grid flips to that category's sounds: a tappable name grid, 16 sounds per page, each numbered by its library number, the current sound lit; the < / > buttons step pages and < CATEGORIES goes back. Tap a sound and it loads.
- The sound names in the grid are rendered live by the engine from the real program table — never painted into the artwork — and the grid follows the program however it changes: the preset arrows and the PROGRAM knob still walk all 926 programs flat, the CATEGORY knob still jumps to a category's first sound (and opens its grid), and the SOUND knob still walks inside the category.
- If you keep WAV files in `Content/user/samples`, a User Samples button appears beside the SOUND LIBRARY heading and opens the same sound grid for your files.
- Sound, the 926 programs, their category order, the Q-Link maps and project compatibility are unchanged from v1.3.1. See `engine-source/RELEASE-NOTES-v1.3.2.md`.

## v1.3.1 — true tap arrows, MONO unstuck, Q-Links completed

- The preset arrows are now true tap targets: the engine steps only on an ON set (an OFF set never steps) and resets the trigger after each step, so one tap on ˄ steps one preset forward and one tap on ˅ steps one back (clamped at 001/926), and holding or dragging an arrow no longer scrolls. v1.3.0 stepped on every host set, which is why the arrows felt like a slide control on hardware.
- The MONO button on BASIC toggles cleanly both ways again — it shipped as the only member of a 2-button radio group, so it could latch onto Mono with no way back to Poly.
- BASIC stays the first page the plug-in opens on, and the Q-Links now cover every control: BASIC's Mode/Unison/Legato/Portamento buttons ride Q9–Q12 and PARTIALS' four partial On buttons ride Q8–Q11. Sound, programs and categories are unchanged from v1.3.0. See `engine-source/RELEASE-NOTES-v1.3.1.md`.

## v1.3.0 — category order, tapping preset arrows, BASIC first

- The 926 factory programs are now stored in category order — one unbroken block per category (Init, Piano, Keys/EP, Organ, Synth Lead, Synth Pad, Synth, Bass, Strings, Brass, SynBrass, Woodwind, Guitar, Plucks, Bells/Mallets, Choir/Vox, Drums/Perc, Arp, LoFi, FX/Atmos) — so the Program knob, the preset arrows and the MPC program list walk category by category instead of jumping between families. No tone changed; every program renders the same as v1.2.12. Program numbers moved (that is the point of the regrouping): projects saved in v1.2.12 or earlier load onto the same program by name, and a program number re-sent by the host right after load is mapped once, the same way older upgrades were handled.
- The up/down preset arrows beside the program name are now real buttons on every page: one tap steps one preset, clamped at the first and last preset, exactly like the Program knob. They never open the knob overlay. The Program knob, Category and Sound controls, and all Q-Links work as before.
- The BASIC page is now the first page and BROWSE the second; each page keeps its controls and its Q-Link map. FX and PARTIALS are unchanged.
- The full program map for this order is in `engine-source/LIBRARY-MAP-v1.3.0.txt`; per-category counts are in `LIBRARY.md`.

## v1.2.12 — help files in the plugin folder

- The install notes, user manual, effects guide, library notes and user-sample notes now ship inside the plugin folder.
- The install notes and manual give the real wave-ROM bank size: about 234 MB (244,859,320 bytes).
- The zip includes `Content/user/samples` with a short readme. Drop your own WAV files there and reload Xen Plus.
- The manual describes the current BROWSE, BASIC (section title TONE), FX and PARTIALS pages.
- Audio, the 926 factory programs, every parameter, the plugin ID `PuZn` and the touchscreen are unchanged from v1.2.11.

## v1.2.11 — renamed Xen Plus, borderless touchscreen

- The plugin is now called **Xen Plus** (package folder `AC3 Technologies - VST - Xen Plus`,
  binaries `xen-plus-arm32.so` / `xen-plus-arm64.so`). The plugin ID `PuZn` is unchanged.
- The touchscreen is zoomed in (1.0475x) so the outer border and the panel outlines at the window edges are gone; the panels run edge to edge on one dark surface (no grey bars).
- A polish pass redraws the four pages sharp at native resolution (whole-pixel hairlines, exact-size knobs, one layout grid). In the XEN PLUS wordmark only the P is teal.
- The BASIC page section title is **TONE** (it used to say LEVEL, which was also the name of the header output knob).
- Audio, programs and parameters are unchanged from v1.2.10. The plugin ID `PuZn` is unchanged.

## v1.2.5 — wave-ROM bank rebuilt

v1.2.4 shipped without the 222 MB sample bank, so sample-based programs
used the built-in VA fallback. The original bank file was lost; the
v1.2.5 package includes a bank rebuilt from the same open sample
libraries (see `bank-rebuild/REBUILD.md` for sources, verification
numbers and the known differences — notably the Grand Piano group's
velocity-layer boundaries). Engine and all 426 programs are unchanged
from v1.2.4.
