# Xen Plus by AC3 Technologies

A Fourfold instrument for Akai MPC standalone, built with the official
MPC Plugin SDK. Current version: **1.3.3**.

v1.3.3 is the current release: the knob-overlay popup construction left
over from an old base skin is removed (all six knob-card definitions lose
their Double Click / Enter -> Show Overlay actions and the Generic Knob
Overlay import is dropped — knobs drag only), and the MPC browser tile
is regenerated as a centre-crop of the current BASIC face. Sound,
programs, Q-Links and the BROWSE grid are unchanged.
See `RELEASE-NOTES-v1.3.3.md`.
v1.3.2: the BROWSE page gains the tappable sound
library — a category grid (tap a category, its sounds open as a tappable
name grid, 16 per page with a page stepper and a back button; the current
category and sound are lit). The Category/Sound/Program knobs, arrows,
Q-Links and data wheel are unchanged. See `RELEASE-NOTES-v1.3.2.md`.
v1.3.1: the preset arrows are true tap targets
(the trigger parameters step on ON sets only and reset after each step —
v1.3.0 stepped on every host set, so the arrows slid on hardware), the MONO
button toggles both ways (its radio group had no second member), BASIC
stays the first page, and the Screen Mode Q-Link maps now bind every
control (BASIC Q9–Q12 = the mode buttons, PARTIALS Q8–Q11 = the partial
On buttons). See `RELEASE-NOTES-v1.3.1.md`. v1.3.0: the 926 factory programs are stored in
category order (one block per category), the preset arrows on every page
are tap buttons that step one preset (parameters 871/872), and the BASIC
page is the first page with BROWSE second (Q-Link maps travel with their
pages). Projects saved in v1.2.12 or earlier load onto the same program
by name. The product is named Xen Plus (plugin ID `PuZn` unchanged), the
touchscreen is borderless and polished, and the BASIC page section title
is TONE. The wave-ROM bank is about 234 MB (`Content/waves/bank.bin`,
244,859,320 bytes) and ships inside the plugin zip, along with
INSTALL.txt, README.md, MANUAL.md, FX_GUIDE.md, LIBRARY.md,
SAMPLE-LOADING.md, and an empty Content/user/samples folder for user
WAVs. See `RELEASE-NOTES-v1.3.2.md` and the top-level `README.md`.
Delete the old `AC3 Technologies - VST - XENOLOGY` folder before
installing.

The notes below are historical (v1.1.3 and earlier).

Xen Plus is an original instrument. It recreates *behaviour* of a modern
multi-partial rompler/synth — not a particular company's samples, art,
waveforms, effects, or names. The in-product engine name is **Fourfold**.

**Studio UI source update (unreleased):** `tools/make_skins.py` now generates a
single 1280×628 **STUDIO** screen adapted from the approved Xen Plus mockup.
Its controls are live MPC components tied to Xen Plus parameters; the partial
selector and eight on-screen Q-Link slots are mapped in `skins/Q-Links.json`.
Generate it with `MPC_SDK=/path/to/mpc-plugin-builder-sdk python3 tools/make_skins.py`.
This is source UI work and has not yet been packaged or tested on an MPC.

**v1.1.3** removes every pop-up and list window. Each choice is now on
its page as buttons or a stepped knob with a readout, and every control
sits in its own Q-Link cell. PLAY has the library: 20 category buttons
and a **Sound** knob that steps through the chosen category. Four
near-duplicate programs were removed (200 → 196, no samples removed); old
projects still open with their saved sound. Pulse Strings gets a gentle
DC fix (less low thump, same level as v1.1.0). See
`RELEASE-NOTES-v1.1.3.md`.

**v1.1.2** fixed the empty pop-up menus. The MPC's own menu opens
empty for an external plugin, so the Program, Category and M1 Preset
fields now open full-screen lists that Xen Plus draws itself. Program
lists all 200 programs over 4 pages. Tap a choice to pick it, or tap X
to close the list. See `RELEASE-NOTES-v1.1.2.md`.

**v1.1.1** fixes the PLAY page Program menu, which in v1.1.0 still
listed only the old 176 names, so picks from it could land on the wrong
program and programs 177–200 could not be reached from it. It also fixes
a possible freeze with hosts that lock around display updates, a rare
wrong-program pick right after opening a pre-v1.0.0 project, and removes
DC offset from the new looped waves. See `RELEASE-NOTES-v1.1.1.md`.

**v1.1.0** adds 24 programs and 22 new wave groups (electric bass and
guitars, multisampled electric pianos, tonewheel organs, analog and
wavetable synths, single-cycle waves), all CC0 or AC3's own renders. The
bank grows from 175 MB to 222 MB. The original 176 programs are
bit-identical to v1.0.3. See `RELEASE-NOTES-v1.1.0.md`.

**v1.0.3** makes old projects (v0.9.9 and earlier) reliably open on the
program they were saved with, even when audio is already running as the
project loads. Factory audio is unchanged from v1.0.1. See
`LIBRARY.md` and `RELEASE-NOTES-v1.0.3.md`.

**v1.0.1** maps projects saved in v0.9.9 and earlier onto the categorised
program list by name, so the header and Program menu show the right
program, and a host re-send of the old program number plays the right
sound. Factory audio is unchanged from v1.0.0.

**v1.0.0** categorised the factory library. 176 programs in 20 instrument
categories, grouped in the host program list, with a Category + Program
browser on PLAY. Wave display names are `Category: Group`; wave IDs and
factory audio (matched by name) are unchanged from v0.9.9.


## What v0.1 does

- Up to four partials per tone: virtual-analog (PolyBLEP), PCM (mmap wave ROM),
  PCM-sync, multi-saw, and noise.
- Filter (LPF/BPF/HPF/Peak and a few variants, 12/18/24 dB), amp and filter
  envelopes, two LFOs, structure (sync/ring/x-mod), unison, portamento.
- A four-slot modulation matrix and performance macros (cutoff, resonance,
  attack, release, vibrato).
- Effects: the original chorus, delay, and hall/room/plate reverb, plus two
  MFX slots for Phase Lattice, Comb Sweep, Twin Rotor, Edge Drive, Level Press
  (1 ms lookahead, reported to the host), Tone Bands, Trem Pan, Carrier Ring,
  Quant Crush and Bloom Chamber (`src/fx.h` seam, vendored library).
- 158 original factory programs (Init, Keys, Pads, Leads, Basses, Brass,
  Strings, Winds, Plucks, Organs, Synths, Perc, Atmos, plus Choir, Bells,
  Arps, LoFi, SynBrass and EPiano). Twelve v0.2 programs and many of the new
  ones use the two MFX slots; v0.3 adds a preset selector per slot (54 original
  effect presets).
- Pitch bend, default ±2 semitones, 0 at rest. Mod wheel (CC1) adds vibrato.
  Sustain (CC64) is honoured. Program changes do not cut held notes.
- Touchscreen pages and Q-Link mapping for the MPC.
- Core wave ROM, 175 MB (1169 waves, 60 groups), mmap-shared, under the SDK's
  256 MB content warning. v0.3 adds viola, tuba, vibraphone, xylophone,
  harpsichord, FM piano, recorder, ocarina, harmonica, saxello, balafon,
  chimes, wine glasses, đàn tranh, renaissance organ, muted trumpet, spiccato,
  clavisynth, strumstick, gong, extra kit, timpani, and original synthesised
  choir, tine, bell, drawbar, synth-brass, vocal-pad and wind-noise waves.
  If the bank is missing, the engine falls back to built-in virtual-analog.

## What v0.5 adds

- NiNi's first DSP batch (commit `0b8c9c6`) is wired in: Env4 through `setupAdsr`, SlopeFilter at 12/18/24 dB with a tracking 18 dB path and a separate HPF, MultiSaw of 1–9 saws (default 7) plus bandlimited Tri 2 / Tri 3 / Sine 2, a 16-step LFO with a Chaos generator that no longer collapses, and DrumKit (zero the buffer first; factory programs Acoustic Kit, Percussion Rack and Hat Closet).
- Quality (Full / Eco, param 291) is a parameter (not on the touchscreen from v0.9.2). Q13 is still Volume on PLAY and in Program Mode.
- The Partial selector (1–4) on the SOUND page retargets the Part knobs on that page (cutoff, resonance, LFO and envelope) to the chosen partial.
- Structure X-Mod is pitch / FM cross-modulation, not amplitude.
- The ADSR switch selects real Env4 modes (when On, Time 2 is skipped and Level 3 is sustain). Attack / Decay / Sustain / Release still map through `setupAdsr`; T1–T4 / L0–L4 are not yet fields on the tone.
- Nine new factory programs (167 total) show those parts off. Desktop CPU of the existing suite stays around 2.3% at 44.1 kHz / 128.
- The delay-time comment matches the code: insert Delay maps 0–1023 to 1/8 beat through 1 beat at host tempo. The code itself is unchanged.
- INSTALL and this README now warn that third-party plugins can freeze or restart the MPC, and that `mpc_remote add` / `update` replaces the whole plugin folder — merge or re-add the wave-ROM bank afterwards.
- A user manual (`MANUAL.md`) is bundled in the plugin zip.
- The wave-ROM bank is unchanged from v0.4.1 (175 MB). Use that bank, not the v0.3 one.
- NiNi's second DSP batch (commit `3dec0fa`: per-partial EQ, a larger mod matrix, key/velocity fades, Junction filter, pitch extras) is **not** in this release; it is queued for v0.6.

## What v0.4.1 adds

- Ensemble-string waves are normalised at pack time (loudest layer at −6 dBFS,
  about 11 dB of makeup), and the quiet factory programs — including Shimmer
  Plate and everything that sat under −40 dBFS — are brought up to a usable
  level. Chamber Midday, Quiet Desk, Long Bow Hall, Winter Section and Cloud
  Ledger now use different waves, articulations, filters and spaces.
- The packer's loop crossfade aims at the approach into the loop start, so
  seam jumps are small (ChoirOo C4 included). TineEP is retuned so its
  apparent pitch matches the claimed root.
- Pulse/square programs are DC-free. A bank whose waves are all out of range
  is rejected. Timpani Floor, Piccolo, Garden Flute and Horn have tighter
  key ranges; Horn's 14-semitone gap is closed with two zones.
- The wave-ROM bank is new (175 MB). Use this bank, not the v0.3 one.

## What v0.4 adds

- An optional Quality parameter (Full / Eco). Eco is append-only (param 291),
  defaults to Full so older sessions are unchanged, and at note-on drops
  unison sides and caps each note at two partials.
- A CPU safety net: if a block overruns 85% of realtime, the oldest released
  voices are faded out so the next block is cheaper. Held notes are left alone.
- Mid-stream sample-rate changes no longer allocate from `process()`. The
  final soft-clip swallows NaN and Inf. Changing an MFX type in Manual mode
  loads that effect's own defaults instead of 0.5 on every knob. The wave-ROM
  `loaded` flag is atomic.
- Open Ah Choir no longer uses unison (the two partials were already panned);
  desktop cost at 44.1 kHz / 128 is about 2.2%, in line with Distant Vespers
  and Octave Choir. The wave-ROM bank is unchanged from v0.3.

## What v0.6 adds

- NiNi's second DSP batch (commit `3dec0fa`) is wired in: per-partial 3-band EQ, a 4-destination mod matrix with aftertouch, CC and envelope sources, key and velocity fades, the Junction analogue-style filter (Eco on unison, Heavy, and Quality Eco), stretch tuning, random pitch, stereo detune, soft pedal (CC 67), and bend modes.
- `Engine::prepare` prepares Env4, MultiSaw, StepLfo, and every batch-2 module, so envelope times, MultiSaw pitch and the 16-step LFO table are correct at 48 kHz and 96 kHz (the v0.5 host path only called `prepare`, which left those modules at their 44.1 kHz defaults).
- X-Mod reaches MultiSaw. PCM One Shot is honoured (default Off). Closed and pedal hats on Acoustic Kit and Hat Closet, and the quiet/hot program levels NiNi measured, are brought into line. `Engine::reset` and program-change keep-alive see DrumKit voices.
- MultiSaw saw count and mix are adjustable (default 7 / 0.55); Five-Saw Stack plays five saws. Step LFO pattern, curve and length are selectable. Kit and Kit Comp sit on the FX page (comp default Off). Full Env4 T1–T4 / L0–L4, velocity curves and time keyfollow sit behind Env 4stg (default Off). Filter types follow the slope setting; Iron Root is set to 24 dB Cascade. The kit_id comment in tone.h is corrected. Tri2 Lead stays on Eco intentionally.
- Five new programs (Junction Lead, Junction Pad, Key Crossfade, Vel Layers, Aftertouch Wah), for 172 in total. EQ, MTX, ENV and PIT pages. 627 append-only parameters: the first 346 are unchanged, so older chunks load.
- This manual (`MANUAL.md`) and the effects guide (`FX_GUIDE.md`) are bundled in the plugin zip.

## What v0.7 adds

- Oneshot voices are freed when the amp envelope is idle, even if the key is still held, so Close Kit (and other oneshot PCM programs) no longer fill the voice cap with silent slots.
- A v0.5 or v0.6 session chunk whose edit buffer had a stale Part On=Off no longer mutes Partial 1.
- Analog Horns is 2 dB quieter (volume −18 to −20), sitting with Brass Ensemble. A program-change volume jump of 1 dB or more is applied immediately, so the first 15 ms is no longer played at the previous program's level.
- Per-partial EQ coefficients are rebuilt only when a gain, frequency or Q actually changes. The sound is unchanged.
- Junction Pad (and any Junction program) is capped at four voices when Quality is Full, so a 4-note chord stays near 2.4% desktop instead of 4.80%. Factory Junction programs still ship Eco. Junction Full is about twice as fast at zero resonance (bit-identical with the previous vendor); resonant patches still cost about 19 µs per voice, so the cap stays. This is noted in the bundled manual.
- The unused old `Env` struct and `Osc::renderMulti` were removed.

## What v0.8 adds

- NiNi's third DSP/FX batch, vendored from commit `1d9b1ac` (a CPU pass on `2b329b4`; APIs unchanged; taken from the commit, not the working tree): LfoCore, FxmPcm, DrumVoice/KitComp, MFX pack 3 (Wah Sweep, Slice Gate, Tape Echo, Pitch Shift, Gate Bloom), AmpSpace and HoldFlags.
- All 15 MFX types and all 69 presets are processed. Slice Gate follows host tempo. The Eighth Chop preset is applied at a 1/8-note rate (0.3125), not 2/3 of a beat.
- LFO 2 tempo sync is real. LFO fade, offset, rate keyfollow, trigger modes, and a per-step level editor sit on a new **LFO** page.
- A **KIT** page with per-key editing and six KitComp buses. The v0.7 single Level Press path is kept when all six are off. Kit and Kit Comp moved here from the FX page.
- FXM colours 1–4 and a PCM Wave R control. The bank is still 16-bit mono: R is a second group played dual-mono, not a stereo file.
- Pitch keyfollow, matrix destinations to MFX P1–P8, MIDI learn, plugin-side program change, and 32 user slots (session chunk plus a best-effort file; the SDK has no write API).
- Four new factory programs (FXM Prism, Studio Kit, Clockwork Pad, Slice Lead), for 176 in total. 864 parameters (append-only), 16 touchscreen pages. Q13 is still Volume.
- Older v0.5, v0.6 and v0.7 sessions load; new features default off or neutral. The wave-ROM bank is unchanged from v0.4.1.

## What v0.9 adds

- MIDI Learn scales CC 0–127 across each parameter's normalised range (CC 0 = min, CC 127 = max).
- Program change, user-slot load and Save User are deferred off the audio thread. `process()` does no file I/O and no allocation; writing `Content/user/bank.pz08` happens on a background thread.
- Clockwork Pad routes LFO 2 to cutoff, so 60 BPM and 120 BPM sound different.
- Structure Sync resets `fxm_ph` and `pcm_pos_r`, matching vendored `FxmPcm::syncReset`.
- Pluck Sequence, FXM Prism and Clockwork Pad sit in −24..−18 dBFS (fresh engine, C4, velocity 100).
- A back-to-back bank pass matches isolated renders within about 1 dB. The carry-over was leftover MFX parameter-smoother targets (previous program's drive/EQ) and leftover oscillator RNG; `Engine::reset` now primes MFX to defaults and restores seeds. Other programs' designed levels are unchanged.
- Sessions from v0.5 through v0.8 still load. 176 programs, 864 parameters, 16 pages. The bank is still v0.4.1. Vendor is still `1d9b1ac`.

## What v0.9.1 adds

- The background writer for `Content/user/bank.pz08` retries until the write succeeds. v0.9 could skip a write if the worker woke up during `process()`. The audio thread never overwrites a buffer that is mid-fwrite.

## What v0.9.2 adds

- The touchscreen is three light pages — PLAY, SOUND and FX — instead of sixteen. Q13 is still Volume on PLAY and in Program Mode. Audio, parameters (864, append-only) and sessions from v0.5 through v0.9.1 are unchanged. Controls that left the screen remain parameters.

## What v0.9.9 adds

- A hardware UI fix on v0.9.8: 866 parameters (append-only), 176
  factory programs, and factory audio that is bit-identical to
  v0.9.8. Sessions from v0.5 through v0.9.8 still load. The painted
  header version is v0.9.9, still read from the plugin source.
- Each TUI tab now includes the required `qlinkBoundsData` key (SDK
  ui-reference §3.5). v0.9.8 omitted it, so a real MPC found
  `TUI.json`, failed to parse it, and drew no tabs — a solid blue
  Program Edit with the host chrome and Init Tone still visible.
  Acoustic Guitar, Santana, RI-7 and the official generator all
  ship this key. `Q-Links.json` is unchanged.
- FX auto-enable is unchanged (Type and Mix still turn the insert
  on). The Type-only gap stays documented in MANUAL §26.

## What v0.9.8 adds

- A small header fix on v0.9.7: 866 parameters (append-only), 176
  factory programs, and factory audio that is bit-identical to
  v0.9.7. Sessions from v0.5 through v0.9.7 still load. The painted
  header version is v0.9.8, still read from the plugin source.
- Restoring a session of the same program that was not saved after
  Load User now clears a stale slot name (for example “User 4”) and
  shows the factory name. A session saved after Load User still
  brings the slot name back.
- FX auto-enable is unchanged (Type and Mix still turn the insert
  on). The Type-only gap stays documented in MANUAL §26.

## What v0.9.7 adds

- A small UI and docs release on v0.9.6: 866 parameters (append-only),
  176 factory programs, and factory audio that is bit-identical to
  v0.9.6. Sessions from v0.5 through v0.9.6 still load.
- The header follows a restored v0.9.6+ session chunk (it adopts the
  saved program index without calling `setProgram`, so edits are kept).
  After Load User, the header name is the slot’s name when it has one,
  and a session saved in that state brings the name back on restore.
  The painted header version is read from the plugin source.
- Screen-Mode Q-Link captions (Q13, Q9, …) are painted on the
  touchscreen next to each control. `Q-Links.json` is unchanged.
- The left-rail PLAY / SOUND / FX labels are still not tappable: the
  TUI has no action that switches function-key tabs, and the plugin
  cannot tell the host to change page. Use the function keys.
- The remaining FX Type-only auto-enable gap is still there. The SDK
  has no reliable, non-timing way to tell a UI or Q-Link edit from a
  host recall (see MANUAL §26). The v0.9.6 same-value skip and 50 ms
  hold are unchanged.

## What v0.9.6 adds

- A fix-only release on v0.9.5: the original 864 parameters are unchanged
  (append-only), two display-only header readouts were appended (864, 865),
  176 factory programs, and factory audio that is bit-identical to v0.9.5. Sessions
  from v0.5 through v0.9.5 still load. The live program-name and PROGRAM
  index in the header are live Labels, bound to two display-only
  parameters appended after the original 864 (864 Prog Name, 865 Prog Num).
  They are not automatable; old sessions still load.
- User-bank `bank.pz08` now appends a backward-compatible `PSLT` tail
  with each used slot’s own kit-key and LFO-step tables, so Load User
  after a restart restores those tables per slot. The live dump is still
  written first, so a v0.9.5 loader is unchanged. A bank saved in v0.9.5
  or earlier has no `PSLT` tail; the live dump is copied into every used
  slot so Load User does not wipe the tables.
- FX Type / Mix auto-enable: official program, session and user-slot
  loads still use `Plugin::LoadGuard`. For a host that restores
  parameters one at a time without that flag, re-applying Type or Mix at
  the current value does not couple, and an explicit FX-switch write
  holds off auto-enable for 50 ms (extended by further parameter writes
  in the same walk). Live Type or Mix value changes after the hold
  expires still couple. The 50 ms hold is kept because the VST2
  `setParameter` path and this SDK have no origin flag that can tell a
  touchscreen or Q-Link edit from a host recall (the MPC draws the
  touchscreen itself; `audioMasterBeginEdit` is plugin-to-host).
- `ui.json` on SOUND now matches the skin: PART 1–4 buttons on the
  Partial parameter (param 17), not a Partial knob. The effects guide’s
  Output and Drive figures were recomputed from the library’s own
  `formatDisplay`. The corrected v0.9.5 manual section (up to about 7 dB)
  and the v0.9.5 release notes are bundled, plus a short v0.9.6 section.

## What v0.9.5 adds

- A charcoal three-page touchscreen in the style of a software-synth editor:
  an identity header inside the 1280×628 tab (AC3 TECHNOLOGIES wordmark,
  XEN PLUS, an Init Tone / category bay, a live QUALITY readout of
  parameter 291, and PROGRAM nnn/176), a left rail for PLAY / SOUND / FX,
  and PART 1–4 tabs on SOUND that write the existing Partial parameter
  (param 17, Q5). The function keys still switch pages. Original art and
  Titillium Web only — no Roland or other third-party names, logos or assets.
  Q-Link assignments are unchanged. The Init Tone name and the PROGRAM
  index in the header are baked visuals; the live program name still
  comes from the MPC’s own list.
- NiNi’s MFX level fixes, vendored from purezen-engine commit `f7f2fa5`
  (a drop-in on `1d9b1ac`: no new EffectIds, no new parameters, same 69
  presets). A hard −0.3 dBFS (0.966) safety ceiling sits on the comb,
  phaser, drive, wah, Bloom Chamber and Tone Bands outputs. Eight hot
  factory presets are trimmed (Broken Radio, Telephone, Tube Crunch,
  Hot Lead, Warm Glue, Folded Bass, Parallel Grit, Gritty Cabinet).
  Factory programs that use those presets sound a little quieter or
  cleaner, which is intended. 864 parameters (append-only) and 176
  programs are unchanged. Sessions from v0.5 through v0.9.4 still load.
  LoadGuard behaviour is unchanged.

## What v0.9.4 adds

- FX Type / FX Mix auto-enable uses an explicit loading flag around program, session, chunk and user-slot loads, so a host that recalls parameters slowly or out of order cannot turn the insert on for the 170 factory programs that store it off. Live edits still couple as in v0.9.3.
- `loadExtraState` restores user-slot values, MIDI learn maps, kit keys and LFO steps from `bank.pz08` and the session extra blob. A missing or corrupt file is ignored.

## What v0.9.3 adds

- A live edit of FX Type or FX Mix turns the insert FX switch on (Chorus or Delay) or off (Off). Program and session loads keep the stored switch, so factory audio is bit-identical to v0.9.2. On Init Tone, setting FX Type to Delay is now audible.
- Vibrato is documented as LFO 1 pitch depth, not a macro. M1 Preset is Manual plus 69 named presets (70 steps). Quality is a parameter, not on the PLAY page.

## What is deferred (not in v0.9.6)

- A built-in arpeggiator, model engines, user-wave import, and a true stereo wave ROM (the Core bank is still 16-bit mono 44.1 kHz; PCM Wave R is dual-mono).
- A user-bank browser (rename, ratings, a BANK page). User slots are in the session chunk; a Content file write is best-effort because the SDK has no write API.
- Iowa MIS samples (eligible, still not on the build machine).
- Testing on a real MPC. Every check in this release was run in the SDK's
  host simulator on a desktop CPU. The simulator is roughly 10–40× faster
  than a 2013-era ARM MPC, so CPU figures here are orientation only.

## Wave ROM licenses

See `Content/waves/ATTRIBUTION.md`, `Content/waves/LICENSE`, and `MANIFEST.md`.

The Grand group is adapted from **Salamander Grand Piano by Alexander Holm**,
licensed under Creative Commons Attribution 3.0 Unported (CC BY 3.0).
License: https://creativecommons.org/licenses/by/3.0/
Source: https://github.com/sfzinstruments/SalamanderGrandPiano
This copy was adapted by AC3 Technologies for Xen Plus (resampled to 16-bit
mono 44.1 kHz and reduced in layer count). It is not endorsed by the original
author.

The other groups are CC0 1.0 (VSCO-2-CE, VCSL, Meta Steel Guitar, FreePats
Upright Piano KW). Courtesy credits are in ATTRIBUTION.md.

## Install

See `INSTALL.txt` in the plugin zip. In short: unzip into a `VST2 Plugins`
folder at the top of the MPC drive (or a USB drive), unzip the wave-ROM bank
into the same plugin folder, turn on **Enable Enhancements** and
**External Plugin Support** in Preferences → Enhancements, and restart the
MPC. Third-party plugins can freeze or restart the MPC; save your project
first.

If you install over the network with `tools/mpc_remote.py`, `add` and
`update` replace the **whole** plugin folder. Merge or re-add the wave-ROM
bank afterwards, or you will lose `Content/waves/bank.bin`.

Requires MPC OS 3.10.1 or later.

## Rename

The product name, manufacturer and UID live in `src/product.h` and
`plugin.json` only.

## License (software)

The plugin software is MIT. The wave ROM is third-party material under CC0
and CC BY 3.0 as above — those licenses govern the recordings.
