# Xen Plus

**AC3 Technologies MPC synthesizer plugin**

Xen Plus is a sound library and instrument plugin for the Akai MPC plugin format. This repository hosts the finished MPC package.

## Release

- Version: 1.2.12
- Factory library: 926 programs
- Wave-ROM bank: about 234 MB (`Content/waves/bank.bin`, 244,859,320 bytes), included in the zip
- Package: `xen-plus-1.2.12-mpc.zip` (attached to the GitHub release)

Download the ZIP, then install it through the MPC plugin installation flow for your system.

**Upgrading from an older build (called Xenology or Pure Zen): delete the old
plugin folder from `VST2 Plugins` first** — `AC3 Technologies - VST - XENOLOGY` or
`AC3 Technologies - VST - Pure Zen`. The plugin ID is unchanged, so two folders would
fight over the same plugin. Existing projects still load into Xen Plus. If you keep your
own WAVs in the old folder's `Content/user/samples`, move them into
`AC3 Technologies - VST - Xen Plus/Content/user/samples`. See `engine-source/RELEASE-NOTES-v1.2.11.md`.

The zip includes the user manual (`MANUAL.md`), `INSTALL.txt`, `README.md`, `FX_GUIDE.md`, `LIBRARY.md`, `SAMPLE-LOADING.md`, and an empty `Content/user/samples` folder. Drop your own WAV files in that folder and reload Xen Plus; if the folder is missing, create it yourself. The plugin does not create it at runtime.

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
