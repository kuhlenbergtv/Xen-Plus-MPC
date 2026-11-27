# Pure Zen v0.9.5 — Release notes

*AC3 Technologies · Pure Zen for MPC · 13 November 2026*

## What's new

**A new three-page touchscreen editor.** Pure Zen now opens on a charcoal software-synth-style editor with three pages: **PLAY**, **SOUND** and **FX**. A header across the top shows the AC3 Technologies wordmark, PURE ZEN, the category bay, a live QUALITY readout and the program number. On SOUND, the PART 1–4 tabs pick which partial you are editing. Volume, Attack, Release, the Part envelope, Rev Send and FX Mix are all knobs. The function keys still switch pages, and your Q-Link assignments are the same as in v0.9.4.

**MFX levels fixed.** Some multi-effect presets were running hot enough to clip. Every drive, comb, phaser, wah, Bloom Chamber and Tone Bands effect now has a safety ceiling at −0.3 dBFS. Eight hot factory presets were turned down: Broken Radio, Telephone, Tube Crunch, Hot Lead, Warm Glue, Folded Bass, Parallel Grit and Gritty Cabinet. No factory program peaks above −0.3 dBFS any more.

Because of this, programs that use those presets are **quieter, by up to about 7 dB**. The biggest drops are Copper Quill (about −6.4 dB) and Bright Channel (about −7.1 dB). Others, such as Broken Pavilion, Telephone Hall and Analog Horns, drop around 4 dB, and the rest drop less. A few other programs that use a ceilinged effect type are slightly quieter too. If a program now sits too low in your mix, turn up its Volume or the track level.

**Your sessions still load.** Projects saved with Pure Zen v0.5 through v0.9.4 open as before. No parameters or programs were removed, so you still get all 176 factory programs and 69 MFX presets.

## Known limits

- **The header program name and number don't change.** "Init Tone" and "PROGRAM 001 / 176" are painted into the page background, so they stay the same when you switch programs. Use the MPC's own program list to see the current program. The QUALITY readout is live.
- **The left rail isn't tappable.** The PLAY / SOUND / FX labels on the left only show which page you're on. Use the function keys to switch pages.
- **Not yet tested on MPC hardware.** This release was checked on desktop only. Please report anything that looks or sounds wrong on a real MPC.

For full details, see section 24 of the manual.
