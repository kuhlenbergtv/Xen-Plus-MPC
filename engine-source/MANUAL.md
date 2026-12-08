# Xen Plus

**by AC3 Technologies**

A Fourfold instrument for Akai MPC standalone, built with the official MPC Plugin SDK.

**Version 1.3.4** (this manual)

Xen Plus is a single-timbral synth and sample instrument. One tone plays at a time on one MPC track. A tone holds common (tone-wide) settings plus up to four **partials**. Each partial is a full voice path: oscillator, pitch, filter, amplifier, envelopes, and two LFOs. The in-product engine name is **Fourfold**.

This build ships **982** original factory programs, a Core wave ROM (about 234 MB; 244,859,320 bytes, included in the plugin zip), chorus, delay and hall/room/plate reverb, two multi-effect (MFX) slots with **fifteen** types and **69** original presets (all of them processed), performance macros, a four-slot modulation matrix that can also modulate MFX parameters, selectable 12/18/24 dB filter slopes including the Junction analogue-style filter, a 4-stage envelope with an ADSR switch and optional T1–T4 / L0–L4 controls, a 1–9-saw MultiSaw oscillator, two LFOs with fade, offset, rate keyfollow and tempo sync (including LFO 2), a 16-step LFO with a per-step editor, designable drum kits with per-key editing and six compressors (as parameters, not on the touchscreen), FXM colours 1–4 and a dual-mono PCM right wave (the bank itself is still mono — see §6 and §18), per-partial 3-band EQ, key and velocity fades, pitch keyfollow, stretch tuning and soft pedal, MIDI learn, plugin-side program change, user program slots, optional user WAV loading from `Content/user/samples`, and an optional Eco quality mode (Quality, as a parameter).

> This release was tested in the SDK’s MPC host simulator, not on a real MPC. After you install it, work through the sound on your own unit and watch the MPC’s CPU meter, especially on denser programs.

---

## Contents

1. [Install on the MPC](#1-install-on-the-mpc)
2. [Quick start](#2-quick-start)
3. [Touchscreen pages](#3-touchscreen-pages)
4. [The BASIC page and macros](#4-the-basic-page-and-macros)
5. [Tone and partial editing](#5-tone-and-partial-editing)
6. [Oscillators](#6-oscillators)
7. [Filters](#7-filters)
8. [Envelopes](#8-envelopes)
9. [LFOs](#9-lfos)
10. [The matrix](#10-the-matrix)
11. [Effects](#11-effects)
12. [Eco mode and CPU tips](#12-eco-mode-and-cpu-tips)
13. [MIDI and performance](#13-midi-and-performance)
14. [Factory sound categories](#14-factory-sound-categories)
15. [Wave ROM and licenses](#15-wave-rom-and-licenses)
16. [What is in v0.7, and what is still later](#16-what-is-in-v07-and-what-is-still-later)
17. [Library features: what v0.8 exposes](#17-library-features-what-v08-exposes)
18. [What is in v0.8](#18-what-is-in-v08)
19. [What is in v0.9](#19-what-is-in-v09)
20. [What is in v0.9.1](#20-what-is-in-v091)
21. [What is in v0.9.2](#21-what-is-in-v092)
22. [What is in v0.9.3](#22-what-is-in-v093)
23. [What is in v0.9.4](#23-what-is-in-v094)
24. [What is in v0.9.5](#24-what-is-in-v095)
25. [What is in v0.9.6](#25-what-is-in-v096)
26. [What is in v0.9.7](#26-what-is-in-v097)
27. [What is in v0.9.8](#27-what-is-in-v098)

---

## 1. Install on the MPC

### Requirements

- An Akai MPC Live, Live II, Live III, X, One, Key, Force, or XL
- MPC OS **3.10.1** or later
- In **Preferences → Enhancements**, turn on **Enable Enhancements** and **External Plugin Support**, then restart the MPC. Third-party plugins can freeze or restart the MPC; save your project first.

### What you need

The plugin zip is the complete instrument: ARM 32-bit and 64-bit binaries, touchscreen skins, the wave-ROM bank (`Content/waves/bank.bin`, about **234 MB**; 244,859,320 bytes), this manual, `INSTALL.txt`, `README.md`, `FX_GUIDE.md`, `LIBRARY.md`, `SAMPLE-LOADING.md`, and an empty `Content/user/samples` folder for your own WAV files.

If you skip the bank, Xen Plus still loads and plays a built-in virtual-analog sound. Any factory program that uses samples falls back to that sound until the bank is in place.

**Upgrading from an older build called Xenology or Pure Zen:** delete the old plugin folder from `VST2 Plugins` first — `AC3 Technologies - VST - XENOLOGY` or `AC3 Technologies - VST - Pure Zen`. The plugin ID is unchanged, so existing projects still load. If you keep your own WAVs in the old folder's `Content/user/samples`, move them into `AC3 Technologies - VST - Xen Plus/Content/user/samples`.

### Install from a USB drive or SD card

1. On a computer, make a folder named exactly:

   `VST2 Plugins`

   at the top of the MPC’s internal drive, or at the top of a USB drive or SD card the MPC will see.

2. Unzip the plugin zip into that folder. You should get:

   ```
   VST2 Plugins/AC3 Technologies - VST - Xen Plus/
     VST/xen-plus-arm32.so
     VST/xen-plus-arm64.so
     Plugin Skins/   (or skins/)
     Content/waves/bank.bin
     Content/user/samples/   (empty; drop your own WAVs here)
     plugin.json, INSTALL.txt, README.md, MANUAL.md, FX_GUIDE.md,
     LIBRARY.md, SAMPLE-LOADING.md, …
   ```

3. Confirm `Content/waves/bank.bin` sits inside `AC3 Technologies - VST - Xen Plus`. Keep `ATTRIBUTION.md` and the LICENSE files next to the bank (they are already in this zip).

4. Eject the drive, put it in the MPC if needed, enable External Plugin Support as above, and restart. Xen Plus appears under **External Plugins**.

### User samples

The zip includes an empty `Content/user/samples` folder. To play your own WAV files, drop them in that folder and reload Xen Plus. Each file becomes one program in a **User Samples** category, after the 982 factory programs. If you delete the folder, create it again yourself — the plugin does not create it at runtime. See `SAMPLE-LOADING.md` for the file contract (WAV, 16/24/32-bit PCM or 32-bit float, mono or stereo; stereo is summed to mono).

### Install over the network (optional)

If you have the official MPC Plugin SDK tools and the MPC is on the same network, you can push the built plugin folder with `tools/mpc_remote.py` (see the SDK’s GETTING STARTED). The folder name must stay `AC3 Technologies - VST - Xen Plus`.

`mpc_remote add` and `mpc_remote update` replace the **whole** plugin folder. If your wave-ROM bank is already in that folder, merge or re-add the bank afterwards, or you will lose `Content/waves/bank.bin`. The same is true of `Content/user/samples`.

### After updating

Restart the MPC so it loads the new screens (it keeps skins in memory), then re-add Xen Plus on any existing tracks so the new screens and programs load.

---

## 2. Quick start

1. Create or select a track and load **Xen Plus** from External Plugins.
2. On the **BROWSE** page, tap a category in the **SOUND LIBRARY** grid — the grid flips to that category's sounds; tap a sound name to load it, step through the pages with the **<** / **>** buttons, and tap **< CATEGORIES** to go back. Or turn **CATEGORY** to pick a group, then **SOUND** to step through that group — or turn **PROGRAM** to step through all 982 factory programs (the readout is `Category: Name`). You can also use the MPC’s program list. Start with something simple such as **Init Tone**, **River Ivory** (Piano), or **Simple Saw** (Synth).
3. Play the MPC pads or a MIDI keyboard. You should hear sound. If a sample-based program is thin or clearly synthetic, check that `Content/waves/bank.bin` is in the plugin folder and restart.
4. Go to the **BASIC** page (the main section title is **TONE**). Raise **LEVEL** in the header if needed (it is Volume, an output trim in dB). Try **CUTOFF**, **RESONANCE**, **ATTACK**, and **RELEASE** — these are performance macros that offset the tone without rewriting every partial by hand — and **VIBRATO**, which adds LFO 1 pitch movement.
5. Open the **FX** page. Raise **REV SEND** in the header for space. Under **GLOBAL FX**, set **FX TYPE** to Chorus or Delay and raise **FX MIX**. Under **MULTI FX 1** or **MULTI FX 2**, turn the slot on and pick a type.
6. Save your MPC project to keep the current program and any edits. Reloading the project restores them. Changing programs mid-note does not cut held notes. The **WRITE** button in the header is Save User (parameter 640); user slots are described in [§13](#13-midi-and-performance).

Pitch bend defaults to ±2 semitones and sits at centre at rest. The mod wheel (MIDI CC 1) adds vibrato. Sustain (CC 64) is honoured. **MIDI Transpose** in the header shifts incoming notes by −24 to +24 semitones.

---

## 3. Touchscreen pages

**v1.3.0 layout (current).** There are four function-key pages: **BASIC**, **BROWSE**, **FX** and **PARTIALS** — BASIC is the first page since v1.3.0 (it was second before); each page keeps the controls and Q-Links it always had. They share one dark surface, edge to edge, with a common header. No control opens a pop-up menu or list window. Every choice is on its page as buttons or a stepped knob with a readout. Tapping a control moves the Q-Links and the data wheel to it; the data wheel then steps it. Knobs also follow a vertical drag. The up/down preset arrows beside the program name are buttons: one tap steps one preset (up = next, down = previous), clamped at the first and last preset, exactly like the PROGRAM knob. Since v1.3.0 the factory programs are stored in category order — one unbroken block per category — so stepping walks category by category.

The header on every page shows the program category, program number (`001 / 982`), program name and tuning (440 Hz default), plus these controls:

| Control | Parameter | Screen Mode Q-Link | Role |
|---------|-----------|--------------------|------|
| **MIDI transpose** | 869, MIDI Transpose, −24 to +24 st | Q1 | Shifts incoming notes. |
| **LEVEL** | 0, Volume, −24 to +12 dB (default −8 dB) | Q2 | Output trim. |
| **REV SEND** | 1, Rev Send | Q3 | Send to the dedicated reverb. |
| **WRITE** | 640, Save User | — | Stores the current program in a user slot (see §13). |
| **Preset arrows** | 871 Prog Prev / 872 Prog Next | — | Buttons: one tap steps one preset (down = previous, up = next), clamped at the first and last preset. They never open an overlay. |
| **Keyboard view toggle** | (local, not a parameter) | — | Shows or hides the on-screen keyboard. An animated three-octave keyboard (parameter 870, MIDI Key) is drawn on the BASIC page. |

| Page | Section titles (painted) | On-screen controls | Screen Mode Q-Links |
|------|--------------------------|--------------------|---------------------|
| **BASIC** | TONE | **MONO**, **UNISON**, **LEGATO** and **PORTAMENTO** buttons (parameters 7 Mode, 8 Unison, 11 Legato, 12 Porto), plus **CUTOFF**, **RESONANCE**, **ATTACK**, **RELEASE** and **VIBRATO** knobs, and the animated keyboard. | Q4 CUTOFF (2), Q5 RESONANCE (3, parameter name Reso), Q6 ATTACK (4), Q7 RELEASE (5), Q8 VIBRATO (6) |
| **BROWSE** | SOUND LIBRARY | A tappable library grid plus the **CATEGORY**, **SOUND**, **PROGRAM** knobs. The page opens on the category grid (the 22 factory categories with their sound counts; the current category is lit). Tap a category — or turn **CATEGORY** — and the grid flips to that category's sounds as tappable names, 16 per page, numbered by their library number; the **<** / **>** buttons step pages, the readout between them shows the page, the current sound is lit, and **< CATEGORIES** returns to the grid. SOUND steps through that category. PROGRAM steps through all 982 factory programs; the readout is `Category: Name`. If you have dropped WAV files into `Content/user/samples`, a **User Samples** button appears beside the SOUND LIBRARY heading and opens the same sound grid for your WAVs. | Q4 CATEGORY (867), Q5 SOUND (868), Q6 PROGRAM (866) |
| **FX** | EFFECTS, with GLOBAL FX, MULTI FX 1 and MULTI FX 2 | **FX TYPE** (Off / Chorus / Delay) and **FX MIX** for the insert effect; **MFX 1 ON** and **MFX 1 TYPE**; **MFX 2 ON** and **MFX 2 TYPE**. The type knobs list the fifteen MFX types (Off, then Phase Lattice, Comb Sweep, Twin Rotor, Edge Drive, Level Press, Tone Bands, Trem Pan, Carrier Ring, Quant Crush, Bloom Chamber, Wah Sweep, Slice Gate, Tape Echo, Pitch Shift, Gate Bloom). Moving FX Type or FX Mix still turns the insert on when Type is Chorus or Delay, and off when Type is Off. There is no on-screen MFX preset knob; presets remain parameters. | Q4 FX TYPE (20), Q5 FX MIX (23), Q6 MFX 1 ON (263), Q7 MFX 1 TYPE (264), Q8 MFX 2 ON (276), Q9 MFX 2 TYPE (277) |
| **PARTIALS** | PARTIALS | **P1–P4 ON** and **P1–P4 LEVEL** for the four partials (on/off parameters 51, 104, 157, 210; level parameters 82, 135, 188, 241). | Q4 P1 LEVEL (82), Q5 P2 LEVEL (135), Q6 P3 LEVEL (188), Q7 P4 LEVEL (241) |

In **Program Mode**, the sixteen Q-Links are the first sixteen parameters: Q1 Volume, Q2 Rev Send, Q3 Cutoff, Q4 Reso, Q5 Attack, Q6 Release, Q7 Vibrato, Q8 Mode, Q9 Unison, Q10 Uni Size, Q11 Uni Det, Q12 Legato, Q13 Porto, Q14 Porto Time, Q15 Porto Type, Q16 Bend Rng.

Off the screen, and still fully usable as parameters (host automation, MIDI learn maps already made, session and program state): kit per-key editing and the six kit compressors; the modulation matrix; MIDI Learn, Clear Learn, program-change enable, user-slot Load and User Slot (WRITE on the header is Save User); Quality (Full / Eco); voice limit; insert FX on/off, reverb on/off and type; each MFX slot’s P-knobs and presets; per-partial oscillator, filter type and slope, EQ, 4-stage envelope, LFO 2, FXM, and the rest of the Part edit buffer; and the former TONE, PIT and SYS controls. Later sections of this manual still describe those parameters. The **Partial** parameter (17) is not on the touchscreen in this layout; it still chooses which partial the Part edit buffer targets.

The history below describes earlier layouts (three pages named PLAY, SOUND and FX, category buttons, a Quality readout in the header, and no on-screen Save User). It is not the current screen.

From v0.9.2 this instrument has **three** function-key pages: **PLAY**, **SOUND** and **FX**. Each page is deliberately light. Every parameter from earlier versions is still there (append-only; 868 in v1.0.1), still works inside factory programs, and still saves with the session. Only the on-screen set is smaller.

From **v0.9.5** those three pages use a charcoal software-synth-style editor: an identity header inside the 1280×628 tab (the **AC3 TECHNOLOGIES** wordmark, **XEN PLUS**, an Init Tone / category bay, a live **QUALITY** readout of parameter 291, and **PROGRAM nnn / 176**), a left rail for PLAY / SOUND / FX, and **PART 1–4** tabs on SOUND that write the existing Partial parameter (param 17, still Q5). The function keys still switch pages; the rail is a visual indicator of the current page. From **v0.9.6** the program name and the PROGRAM index in the header are live Labels (parameters 864 and 865); in v0.9.5 they were baked into the background. Graphics are original (Titillium Web); there are no Roland or other third-party names, logos or assets. Q-Link assignments are unchanged from v0.9.4. From **v0.9.7** each on-screen control shows its Screen-Mode Q-Link caption (Q13, Q9, and so on) on the tab; the left-rail PLAY / SOUND / FX labels are still a visual indicator — the function keys switch pages.

From **v1.0.0** the 176 factory programs are grouped by instrument category in the host program list, and PLAY has a **Library** row: **Category** (parameter 867, Q11) jumps to the first program in that category, and **Program** (parameter 866, Q12) selects among all 176. The header category kicker under the program name is live (parameter 38). You can still use the MPC’s own program list; names there stay the original short titles (`River Ivory`) so they fit the 24-character host limit. A full list of that earlier library, with counts, is in `LIBRARY.md`. Sessions from v0.9.9 still load the same sound. From **v1.0.1**, a project saved in v0.9.9 or earlier has its old program number mapped onto the new list by name, so the header and Program menu show the right program, and if the host re-sends the saved number the right program stays selected. **v1.0.2** makes that redirect one-shot: it closes after 2 seconds, or when you pick another program, so later picks from the program list play what they show. Program *numbers* in the host list have still moved because the bank is grouped, so when you pick a program yourself, pick it by name or use Category + Program. Six programs were recategorised (audio unchanged): Ledger Clavi and Harpsichord Study to Keys/EP; Steel Porch, Worn Six-String, Thumb And Wire and Strumstick Porch to Guitar. Wave IDs are unchanged; the Part PCM menu now shows `Category: Group`.

From **v1.1.3** each page is a 4 × 4 grid of Q-Link cells under the header, and every control sits in its own cell. PLAY has twenty **Category** buttons plus **Sound** (parameter 868) and **Program**. SOUND has Part knobs for the partial chosen by **Partial**. FX has Rev Send, FX Mix, FX Type, **M1 Preset** and **M1 On**. The header shows Quality and `PROGRAM nnn / 196`.

---

## 4. The BASIC page and macros

BASIC is the page to leave up while you perform. Its section title is **TONE**. It shows the voice-mode buttons (MONO, UNISON, LEGATO, PORTAMENTO) and five knobs (CUTOFF, RESONANCE, ATTACK, RELEASE, VIBRATO), plus the animated keyboard. **LEVEL** (Volume) and **REV SEND** sit in the header on every page, including this one.

| Control | Range | Role |
|---------|-------|------|
| **LEVEL** (Volume, param 0) | −24 to +12 dB | Output trim. Default on a new tone is −8 dB. On every page in Screen Mode it is **Q-Link 2**. In Program Mode it is **Q-Link 1**. |
| **CUTOFF** | −512 to +512 | Macro added to every partial’s filter cutoff. Q4 on BASIC. |
| **RESONANCE** (Reso) | −200 to +200 | Macro added to every partial’s resonance. Q5 on BASIC. |
| **VIBRATO** | 0–127 | Adds LFO 1 pitch movement (on top of each partial’s own LFO 1 pitch depth and the mod wheel). Q8 on BASIC. |
| **ATTACK** | −200 to +200 | Macro added to every partial’s amp attack time. Live: it updates sounding notes. Q6 on BASIC. |
| **RELEASE** | −200 to +200 | Macro added to every partial’s amp release time. Live: it updates sounding notes. Q7 on BASIC. |

Cutoff, Resonance, Attack, and Release are **macros**. They offset the tone; they do not replace the per-partial filter and envelope settings (those remain parameters; the PARTIALS page shows each partial’s on/off and level). Zero on a macro means “leave the programmed value alone.” **Vibrato** is a performance control, not a macro: it adds LFO 1 pitch movement on top of each partial’s own LFO 1 pitch depth and the mod wheel. Zero means no added vibrato.

**Quality** (Full / Eco, parameter 291) is not on the touchscreen in this layout. It is still stored with the program and can be changed from the host. Eco drops unison sides and caps a new note at two partials — see [Eco mode](#12-eco-mode-and-cpu-tips).

---

## 5. Tone and partial editing

### What a tone is

A **tone** is the playable program. It has tone-wide settings (level, pan, tune, mode, structure, effects, macros, matrix) plus up to four **partials**. Init Tone starts with partial 1 on and partials 2–4 off.

Each partial can be switched on or off, given its own oscillator, pitch, filter, amplifier, and LFOs, and limited to a key range (**Key Lo** / **Key Hi**, MIDI 0–127) and a velocity range (**Vel Lo** / **Vel Hi**, 1–127). Use those ranges — they are in the parameter list — to layer, split the keyboard, or velocity-switch. Each range can also have a fade width (**KFade Lo / KFade Hi**, **VFade Lo / VFade Hi**, 0–127, on the parameter list and used by the factory **Key Crossfade** and **Vel Layers** programs). A fade of 0 is a hard edge, the same as in earlier versions.

### TONE parameters (not on the touchscreen)

These tone-wide controls are no longer on a dedicated page. They still exist as parameters and are stored with the program.


| Control | Range | Role |
|---------|-------|------|
| **Tune** | 415–466 Hz | Master pitch of the tone. Default 440 Hz. |
| **Tone Lvl** | 0–127 | Tone level, applied to every partial. Default 120. |
| **Tone Pan** | −64 to +63 | Tone pan. |
| **Analog** | 0–127 | Slow pitch and level instability. |
| **Uni Size** | 2–8 | Unison voices per partial when Unison is on. |
| **Uni Det** | 0–100 | Unison detune, in cents across the stack. |
| **Legato** | Off / On | In Mono, a new note can take over a still-held voice without retriggering envelopes. A note that arrives during release retriggers, so a legato line is not silent. |
| **Porto Time** | 0–1023 | Glide time (same time scale as the envelopes: roughly 1.5 ms to 13.5 s at the extremes). |
| **Porto Type** | Rate / Time | **Rate**: glide time depends on the interval. **Time**: a constant glide time. |
| **ADSR** | Off / On | ADSR-style envelope switch (see [Envelopes](#8-envelopes)). Default On. |
| **Str 1-2** | Off, Sync, Ring, X-Mod | Structure pairing for partials 1 (modulator) and 2 (carrier). |
| **Str12 Dep** | 0–127 | Depth of that pairing. |
| **Str 3-4** / **Str34 Dep** | same | The same pairing for partials 3 and 4. |
| **Priority** | Last / Loudest | When the voice cap is reached: steal the oldest voice, or steal the quietest. Released voices are preferred as victims. Stolen voices fade out in about 8 ms. |
| **Partial** | 1–4 | Selects which partial the Part edit buffer edits. This parameter is not on the touchscreen in the v1.2.12 layout; the PARTIALS page shows each partial’s on/off and level. |

Portamento glides when Porto is on. In this build the glide source is used in Mono, or when Legato is on.

### Structure

Partials 1+2 and 3+4 can be paired. Both partials of a pair should be on for the effect to be heard. Depth below a very small amount is treated as off.

| Mode | Behavior |
|------|----------|
| **Off** | Independent (layer or split only). |
| **Sync** | The carrier oscillator is reset on the modulator’s period. Effective when the carrier is VA or PCM Sync. |
| **Ring** | Modulator and carrier amplitudes are multiplied, mixed with the carrier by depth. |
| **X-Mod** | Pitch / FM cross-modulation: the modulator moves the carrier’s phase (and nudges a PCM position), at audio rate. Depth scales the amount. X-Mod also reaches MultiSaw (and Tri 2 / Tri 3 / Sine 2). |

### Voice limit and polyphony

**Voices** (a parameter, not on the touchscreen) sets a hard cap on sounding partial-voices: Light 8, Mid 16, Heavy 24. Each unison side counts as its own partial-voice. Fading (stolen) voices can occupy leftover slots up to 32 and do not count toward the cap.

---

## 6. Oscillators

Each partial has an oscillator type:

| Type | What it is |
|------|------------|
| **VA** | Calculated virtual-analog waves, PolyBLEP-bandlimited on the main (non-unison-side) voice. |
| **PCM** | A wave from the Core wave ROM, chosen by group. If the bank is missing, the partial falls back to built-in VA. |
| **PCM Sync** | A PCM wave that can be the sync slave when Structure is Sync. |
| **MultiSaw** | A stacked, detuned saw. |
| **Noise** | White noise. |

### VA waves

Saw, Square, Triangle, Sine, Ramp, Mov Saw, Tri 2, Tri 3, and Sine 2.

- **Gain** is −18 to +12 dB.
- **PW** (pulse width) is 0–127. Around 64 is a 50% duty. Width applies to more than just Square.
- **PWM** is −63 to +63, taken from LFO 2 (together with **LFO2 PW**).
- **Invert** (parameter list) flips the oscillator polarity.
- **Mov Saw** is two slightly wandering saws.
- **Tri 2**, **Tri 3**, and **Sine 2** are bandlimited folded-triangle, triangle-plus-third, and sine-plus-second shapes. Tri 2 in Full costs about twelve times a single saw, so heavy programs should use Eco on that path. The factory **Tri2 Lead** ships with Eco on **intentionally** for that reason — leave it there unless you have the CPU to spare.

Unison *side* voices use a cheaper, non-PolyBLEP path. The centre voice stays bandlimited.

### PCM and the wave ROM

**PCM** selects a wave **group** (60 groups; see [Wave ROM](#15-wave-rom-and-licenses)). The engine picks a layer by note and velocity. Looped waves sustain; one-shots run to the end of the sample. Playback is 16-bit mono at 44.1 kHz, linearly interpolated.

**FXM** (0–16) is a light frequency modulation from a second calculated wave, applied to PCM playback. **FXM On** and **FXM Color** (1–4) are parameters; with On off (the default), the historical 1.5× sine wobble is used. **PCM Wave R** selects a second mono group as a dual-mono right channel — the Core bank itself is still mono, so this is not a true stereo file. See §17 and §18.

**One Shot** (a parameter, default Off) makes a PCM partial ignore note-off and run the envelope (and the sample) to the end. Existing programs leave it Off, so they release as before. Factory PCM kits such as **Side Kit** and **Close Kit** have it on.

### MultiSaw

**Saws** (1–9, default 7) sets how many detuned saws are in the stack, and **Saw Mix** (0–1, default 0.55) is the side-to-centre mix. Both are parameters. Existing programs keep the v0.5 defaults (7 / 0.55). The factory **Five-Saw Stack** now really plays five saws; **Super Saw Pad** stays at seven. Unison side voices and Eco quality use a cheaper path.

### Pitch

| Control | Range |
|---------|-------|
| **Coarse** | −48 to +48 semitones |
| **Fine** | −50 to +50 cents |
| **Octave** | −3 to +3 |
| **Delay** | 0–1023 (parameter list) — postpones the partial after note-on |

A pitch envelope (depth −100 to +100, attack / decay / sustain / release) is also in the parameter list. Sustain for the pitch envelope is −511 to +511. See [Envelopes](#8-envelopes).

### Oscillator parameters (off-screen)

These oscillator controls are parameters for the partial chosen by **Partial** on SOUND: On, Osc, Wave, PCM, Gain, PW, PWM, Detune, Coarse, Fine, Octave, FXM, Invert, Delay, Pit Dep, and LFO 1 shape. SOUND itself shows Part Cutoff, Part Reso, Part LFO1 Rt, Part LFO1Amp, and the amp ADSR for that partial; the oscillator fields above are not on the touchscreen.


---

## 7. Filters

Each partial has a filter and a filter envelope.

### Types

| Type | Role |
|------|------|
| **Off** | Filter bypassed. |
| **LPF** | Low-pass. |
| **BPF** | Band-pass. |
| **HPF** | High-pass. |
| **Peak** | Peaking. |
| **LPF 2** | Warmer low-pass, gentler slope. Resonance is ignored. |
| **LPF 3** | Acoustic-friendly low-pass (some dry signal is kept). Resonance is ignored. |
| **Ladder** | Analogue-style low-pass model. |
| **Cascade** | Two-stage low-pass model. |
| **Open** | Open, slightly mixed low-pass model. Resonance is ignored. |
| **Junction** | Analogue-style 4-stage low-pass that can self-oscillate at full resonance. Full costs about 4.5× the Ladder, so Eco is used on unison-side voices, on Heavy voice limits, and whenever Quality is Eco. The factory **Junction Lead** and **Junction Pad** programs use Eco. Junction has no built-in HPF; the partial’s HPF knob still runs a one-pole high-pass in front of it. |

### Slope, cutoff, and resonance

- **Slope:** 12 dB, 18 dB, or 24 dB per octave. The slope switch is honoured on every filter type, including Cascade, LPF 2, LPF 3, Open, and Junction. The 18 dB path tracks the same cutoff (an SVF plus a one-pole, or Junction’s 18 dB mode). LPF 2, LPF 3, and Open still ignore Resonance and mix in a little dry signal. The factory **Iron Root** program (Cascade) is set to 24 dB so it keeps the sound it had when Cascade was forced to 24 dB. **Slope Sweep** and **Step Ladder** use a 24 dB Ladder.
- **Cutoff** and **Reso** are 0–1023. Cutoff maps logarithmically from 20 Hz (0) to 20 kHz (1023). The BASIC Cutoff and Resonance macros are added on top.
- **HPF** (0–1023) is a separate one-pole high-pass in front of the main filter, using the same frequency map. It is off when left at 0.
- **Flt KF** (keyfollow) is −200 to +200. At 100, cutoff tracks the keyboard around middle C.
- **Flt Vel** is −100 to +100.

24 dB and the modelled types cost more CPU than a 12 dB LPF. Prefer 12 dB or Eco when the meter is high.

### Filter envelope

**Flt Dep** (−63 to +63) is how much the envelope moves cutoff. **Flt A / D / S / R** are 0–1023 (sustain is a level, not a time). The BASIC Attack and Release macros do **not** offset the filter envelope — only the amp envelope.

### Filter parameters (off-screen)

Filter type, slope, envelope, keyfollow, HPF, velocity, and LFO 1 filter depth / rate / key-trigger / sync are parameters for the partial chosen by **Partial** on SOUND. SOUND shows that partial’s **Part Cutoff** and **Part Reso**; the rest of the filter fields are not on the touchscreen.


---

## 8. Envelopes

Each partial has three envelopes: **amp**, **filter**, and **pitch**. Times use a 0–1023 scale that maps to roughly **1.5 ms to 13.5 s**.

The amp, filter, and pitch envelopes are a four-stage engine (Env4). Attack, Decay, Sustain, and Release in the parameter list (amp A/D/S/R for the selected partial also appear on SOUND) map into that engine, as do the pitch envelope’s A/D/S/R. Sustain (amp and filter) is a level, 0–1023. The pitch envelope’s sustain is bipolar, −511 to +511, and **Pit Dep** (−100 to +100) scales how much it moves pitch.

The **ADSR** switch is stored with the tone (default On). When it is On, Time 2 is skipped and only Level 3 is the sustain, which is the classic ADSR shape. When it is Off, the four-stage path runs (the factory **ADSR Snap** program uses this). Retrigger is click-free, and a stolen or killed voice fades in about 8 ms.

**Env 4stg** (a parameter, default Off) exposes the full T1–T4 and L1–L3 fields (and the pitch envelope’s L0–L4). When it is Off, A/D/S/R still map through `setupAdsr`, so existing programs sound the same. The parameter list also has **Vel Crv** (velocity curve), **Time KF** (time keyfollow), and **T1 Vel** / **T4 Vel**. Those default to 0, which is the v0.5 behaviour.

### Amp envelope

| Control | Range | Role |
|---------|-------|------|
| **Level** | 0–127 | Partial level. |
| **Pan** | −64 to +63 | Partial pan. Unison also spreads pan across the stack. |
| **Width** | 0–100 | Stereo width (mid/side). Off when left at 0. |
| **Amp Vel** | −100 to +100 | Velocity sensitivity for amplitude. Default 50. |
| **Attack / Decay / Sustain / Release** | 0–1023 | Amp envelope. Attack and Release can be offset live by the BASIC macros. |

The parameter list also has On, LFO 1 amplitude depth, and the pitch-envelope Attack and Release for the same selected partial.

Unlooped PCM runs the amp envelope to completion in the usual way, and the sample itself stops at the end of the file. **One Shot** (a parameter) makes the envelope ignore note-off. Factory drum-kit programs use a one-shot path inside the kit voice.

---

## 9. LFOs

Each partial has **two LFOs**. LFO 1 shape, rate, key-trigger, sync, and depths are parameters. SOUND shows **Part LFO1 Rt** and **Part LFO1Amp** for the selected partial. The other LFO controls, including LFO 2, the step editor, and fade/offset, are not on the touchscreen.

### Shapes (both LFOs)

Sine, Tri, Saw Up, Saw Dn, Square, Random, Trapezoid, S&H, Chaos, Var Sine, and Step.

- **Random** eases toward a new value once per cycle.
- **S&H** holds a new random value once per cycle.
- **Chaos** is a logistic-map variation, a new value once per cycle.
- **Var Sine** is a sine whose second half is quieter.
- **Step** is a stepped pattern of 1–16 steps. **Step Pat** (a parameter) chooses among ten factory patterns; the default is the 16-step up/down table that Step Ladder is meant to use. **Step Crv** selects one of 37 curves (default Linear), and **Step Len** is 1–16 (default 16). The per-step editor (**Step Idx** and **Step Val**) is also a parameter, not on the touchscreen. The factory **Step Ladder** program uses this shape on filter cutoff. **Chaos** no longer collapses into a two-value flip.

### LFO 1

| Parameter | Range | Role |
|-----------|-------|------|
| **LFO1** | the 11 shapes | Waveform. |
| **LFO1 Rt** | 0–1023 | Rate. Free-running: about **0.05 Hz to 20 Hz**. |
| **LFO1Sync** | Off / On | When On, rate is a note division of the host tempo, from a 1/24 beat up to 4 beats (fourteen steps). |
| **LFO1Pit** | −100 to +100 | Pitch depth (cents-scale; combined with the Vibrato control and the mod wheel). |
| **LFO1Flt** | −100 to +100 | Filter cutoff depth. |
| **LFO1Amp** | −100 to +100 | Amplitude depth. |
| **LFO1Key** | Off / On | When On (the default), the LFO restarts at note-on. |

### LFO 2

LFO 2 has a shape, a rate (0–1023), **LFO2 Sync** (a parameter; off by default, which matches earlier versions), and **LFO2 PW** (−63 to +63), which, together with the oscillator’s **PWM**, moves pulse width. When LFO2 Sync is on, the rate follows the host tempo, using the same division table as LFO 1.

LFO rate can also be a **matrix destination**. Fade-in, fade-out, bipolar offset, and rate keyfollow are parameters for both LFOs (see §17); they are not on the touchscreen. LFO-to-pan is available as a matrix destination.

---

## 10. The matrix

Four modulation slots per tone (**Mx1**–**Mx4**), edited as parameters (they used to sit on the MTX and MT2 pages). Each slot has a source, a first destination and sensitivity (the original three knobs, so existing programs sound the same), plus three more destination / sensitivity pairs (**Dst2**–**Dst4**, default Off / 0).

| | Choices / range |
|--|-----------------|
| **Source** | Off, ModWhl, Bend, Velocity, Key, LFO 1, LFO 2, Flt Env, Amp Env, Express, Aftertouch, Poly AT, CC 1–3, Step LFO, Pitch Env, Random |
| **Destination** | Off, Pitch, Cutoff, Reso, Amp, Pan, PW, LFO Rate, X-Mod, LFO 2 Rate, LFO 1/2 Depth, Env Atk/Dec/Rel, Struct, EQ Low/Mid/High |
| **Sens** | −63 to +63. Zero = no change. |

- **Key** is centred around MIDI note 60 (middle C).
- **Express** is MIDI CC 11 (expression). Incoming CC 11 is available to the matrix; it does not change level on its own.
- **Aftertouch** is channel aftertouch; **Poly AT** is polyphonic aftertouch on that voice’s note.
- **CC 1–3** read the controllers numbered by **Mx CC1 / CC2 / CC3** (defaults 1, 71, 74).
- **Pitch** sensitivity is in semitones (full sens is 12 semitones).
- **Cutoff** and **Reso** use the same units as those macros (a full-scale push is 400 on cutoff, 200 on resonance).
- **LFO Rate** scales LFO 1 (a power-of-two rate multiplier); **LFO 2 Rate** scales LFO 2.
- **PW** moves pulse width.

The factory **Aftertouch Wah** program maps aftertouch to cutoff and resonance.

---

## 11. Effects

The signal leaves the voices, then runs:

**Insert FX (Chorus or Delay) → MFX 1 → MFX 2 → dedicated reverb → Volume**

On the **FX** page you get **Rev Send**, **FX Mix**, **FX Type**, **M1 Preset** and **M1 On**. The insert **FX** switch, reverb **Rev** / **Rev Type** / Time / Damp, MFX slot 1’s type and P1–P11 knobs, and all of MFX slot 2 are parameters (not on the touchscreen).

### Insert FX (Chorus / Delay)

**FX** (a parameter, not on the touchscreen; default Off on a new tone) is the insert’s on/off switch. **FX Type** (on the FX page, Q15) is Off, Chorus, or Delay. The insert sounds when **FX** is on and **FX Type** is Chorus or Delay. From v0.9.3, a live edit of **FX Type** or **FX Mix** (from the touchscreen or the host) turns **FX** on if Type is Chorus or Delay, and off if Type is Off, so choosing Delay on Init Tone is audible. Program changes and loaded sessions keep the stored **FX** switch, so factory programs and older projects sound as they did until you edit. Four knobs are shared:

| Knob | Range | Chorus | Delay |
|------|-------|--------|-------|
| **FX Rate** | 0–1023 | LFO rate, about 0.15–3.65 Hz | Delay time, **tempo-synced** from an eighth-note (0) to one beat (1023) at the host tempo |
| **FX Depth** | 0–127 | Modulation depth (milliseconds of sweep around a ~9 ms base) | Feedback (capped so the delay stays stable) |
| **FX Mix** | 0–127 | Dry/wet mix | Dry/wet mix |
| **FX Tone** | 0–127 | Not used by Chorus in this build | High-frequency damping in the feedback path |

Chorus is two modulated voices per side, about 7–18 ms, with no feedback. Delay is a slight stereo offset with a ping-pong-style feedback path.

### Dedicated reverb (Hall / Room / Plate)

This is the tone’s reverb slot, separate from the Bloom Chamber MFX type.

| Control | Range | Role |
|---------|-------|------|
| **Rev** | Off / On | Default On. |
| **Rev Type** | Off, Hall, Room, Plate | Default Hall. Room is shorter; Plate sits between Room and Hall and is slightly wetter; Hall is the longest. |
| **Rev Time** | 0–1023 | Decay (feedback of the reverb tank). |
| **Rev Damp** | 0–127 | High-frequency damping. |
| **Rev Send** | 0–127 | Send level into the reverb, on the FX page (Q13). |

### The two MFX slots

Each slot has:

- **M1 On** / **M2 On**
- **M1 Type** / **M2 Type** — Off, plus the fifteen effects below
- **M1 Preset** / **M2 Preset** — **Manual**, then all 69 original preset names (see the [effects guide](FX_GUIDE.md))
- **M1 P1–P11** / **M2 P1–P11** — the current effect’s parameters, as 0–1 knobs. The value display shows the parameter name and a formatted unit (for example `2.24 s` or `+0.0dB`). Unused knobs for a shorter effect show `--`.

Choosing a **preset** turns the slot on, sets the type, and loads that preset’s values. You can still tweak the P knobs afterwards.

In **Manual** (preset 0), changing the effect type loads that effect’s own defaults rather than leaving 0.5 on every knob.

The original ten MFX types have **no tempo sync**. Rate knobs are in Hz (or the effect’s own units). Pack 3’s **Slice Gate** follows the host tempo when Sync is on (the engine calls `setBpm` from the host tempo). Wah Sweep, Slice Gate, Tape Echo, Pitch Shift and Gate Bloom are fully wired in v0.8: choosing any of the 69 presets runs that effect. Starting tips and every preset are in the [effects guide](FX_GUIDE.md).

The **Eighth Chop** Slice Gate preset is applied at 1/8-note (Rate 0.3125, the 0.5-beat step of the sync table). The vendor file stores Rate 0.50 (2/3 of a beat); the plugin overrides it when the preset is applied, without editing the vendor library.

If either slot is set to **Level Press**, Xen Plus reports **1 ms** of latency to the host per active Level Press slot (the effect’s lookahead). The dry side of that effect’s Mix is delayed by the same amount so dry and wet stay aligned.

### The fifteen shipping MFX types

All `setParam` values are normalised 0–1. The Display column is what the formatter produces at 0 / the default / 1.

#### Phase Lattice — 8 parameters

A multi-stage allpass phaser (4/6/8/12 stages) with stereo LFO spread.

| Knob | Name | Default (norm) | Display at 0 / default / 1 |
|-----:|------|---------------:|----------------------------|
| P1 | Rate | 0.350 | `0.05 Hz` / **`0.34 Hz`** / `12.0 Hz` |
| P2 | Depth | 0.700 | `0%` / **`70%`** / `100%` |
| P3 | Center | 0.400 | `200 Hz` / **`663 Hz`** / `4000 Hz` |
| P4 | Feedback | 0.420 | `0%` / **`40%`** / `95%` |
| P5 | Stages | 0.550 | `4` / **`8`** / `12` |
| P6 | Spread | 0.500 | `0.0 deg` / **`90.0 deg`** / `180.0 deg` |
| P7 | Color | 0.450 | `0%` / **`45%`** / `100%` |
| P8 | Mix | 0.500 | `0%` / **`50%`** / `100%` |

#### Comb Sweep — 8 parameters

A modulated short-delay flanger, with bipolar feedback and optional through-zero.

| Knob | Name | Default (norm) | Display at 0 / default / 1 |
|-----:|------|---------------:|----------------------------|
| P1 | Rate | 0.320 | `0.05 Hz` / **`0.27 Hz`** / `10.0 Hz` |
| P2 | Depth | 0.550 | `0%` / **`55%`** / `100%` |
| P3 | Manual | 0.590 | `0.2 ms` / **`2.0 ms`** / `10 ms` |
| P4 | Feedback | 0.680 | `-95%` / **`34%`** / `95%` |
| P5 | Spread | 0.500 | `0.0 deg` / **`90.0 deg`** / `180.0 deg` |
| P6 | ThruZero | 0.000 | `0%` / **`0%`** / `100%` |
| P7 | Tone | 0.350 | `0%` / **`35%`** / `100%` |
| P8 | Mix | 0.500 | `0%` / **`50%`** / `100%` |

Feedback is bipolar (negative around the lower half of the knob). ThruZero delays the dry path so the wet delay can cross it.

#### Twin Rotor — 8 parameters

A horn + drum rotary cabinet (Doppler, amplitude, inertia, and an LR4 crossover).

| Knob | Name | Default (norm) | Display at 0 / default / 1 |
|-----:|------|---------------:|----------------------------|
| P1 | Speed | 0.000 | `Slow` / **`Slow`** / `Fast` |
| P2 | Ramp | 0.450 | `0.20 s` / **`0.85 s`** / `5.00 s` |
| P3 | Balance | 0.550 | `0%` / **`55%`** / `100%` |
| P4 | Drive | 0.180 | `0%` / **`18%`** / `100%` |
| P5 | Width | 0.700 | `0%` / **`70%`** / `100%` |
| P6 | Distance | 0.500 | `0%` / **`50%`** / `100%` |
| P7 | Crossover | 0.602 | `200 Hz` / **`800 Hz`** / `2000 Hz` |
| P8 | Mix | 1.000 | `0%` / **`100%`** / `100%` |

Speed is continuous. Slow is about 0.8 Hz horn / 0.67 Hz drum; Fast is about 6.7 / 5.5 Hz, with inertia. The horn ramps faster than the drum. Mid-knob positions show the horn rate in Hz.

#### Edge Drive — 8 parameters

Overdrive / distortion.

| Knob | Name | Default (norm) | Display at 0 / default / 1 |
|-----:|------|---------------:|----------------------------|
| P1 | Drive | 0.400 | `+0.0dB` / **`+19.2dB`** / `+48.0dB` |
| P2 | Tone | 0.650 | `400 Hz` / **`4034 Hz`** / `14000 Hz` |
| P3 | Mode | 0.120 | `Warm` / **`Warm`** / `Fold` |
| P4 | Tight | 0.250 | `20.0 Hz` / **`44.7 Hz`** / `500 Hz` |
| P5 | Presence | 0.250 | `0%` / **`25%`** / `100%` |
| P6 | Output | 0.667 | `-24.0dB` / **`+0.0dB`** / `+12.0dB` |
| P7 | Mix | 1.000 | `0%` / **`100%`** / `100%` |
| P8 | Bias | 0.000 | `0%` / **`0%`** / `100%` |

Modes: **Warm** (tanh), **Tube** (asymmetric), **Clip** (cubic soft clip), **Fold** (bounded wavefolder). A DC blocker sits after the shaper.

#### Level Press — 8 parameters

A stereo-linked compressor / limiter, with 1 ms lookahead, Peak or RMS detection.

| Knob | Name | Default (norm) | Display at 0 / default / 1 |
|-----:|------|---------------:|----------------------------|
| P1 | Threshold | 0.700 | `-60.0dB` / **`-18.0dB`** / `+0.0dB` |
| P2 | Ratio | 0.500 | `1.0:1` / **`4.5:1`** / `Lim` |
| P3 | Attack | 0.667 | `0.1 ms` / **`10 ms`** / `100 ms` |
| P4 | Release | 0.451 | `10 ms` / **`80 ms`** / `1000 ms` |
| P5 | Knee | 0.200 | `+0.0dB` / **`+6.0dB`** / `+30.0dB` |
| P6 | Gain | 0.333 | `-12.0dB` / **`+0.0dB`** / `+24.0dB` |
| P7 | Detect | 0.000 | `Peak` / **`Peak`** / `RMS` |
| P8 | Mix | 1.000 | `0%` / **`100%`** / `100%` |

Ratio at 1.0 is a limiter (`Lim`, infinite ratio, very fast attack). The fixed 1 ms lookahead delays the wet path; Mix uses a linear parallel blend with the dry side delayed to match. This is the 1 ms of latency reported to the host.

#### Tone Bands — 11 parameters

A four-band parametric EQ: low shelf, two peaks, high shelf, plus output.

| Knob | Name | Default (norm) | Display at 0 / default / 1 |
|-----:|------|---------------:|----------------------------|
| P1 | Lo Freq | 0.400 | `20.0 Hz` / **`72.5 Hz`** / `500 Hz` |
| P2 | Lo Gain | 0.500 | `-24.0dB` / **`+0.0dB`** / `+24.0dB` |
| P3 | Mid1 Freq | 0.400 | `100 Hz` / **`437 Hz`** / `4000 Hz` |
| P4 | Mid1 Gain | 0.500 | `-24.0dB` / **`+0.0dB`** / `+24.0dB` |
| P5 | Mid1 Q | 0.200 | `0.50` / **`1.00`** / `16.00` |
| P6 | Mid2 Freq | 0.450 | `500 Hz` / **`1741 Hz`** / `8000 Hz` |
| P7 | Mid2 Gain | 0.500 | `-24.0dB` / **`+0.0dB`** / `+24.0dB` |
| P8 | Mid2 Q | 0.200 | `0.50` / **`1.00`** / `16.00` |
| P9 | Hi Freq | 0.550 | `2000 Hz` / **`6277 Hz`** / `16000 Hz` |
| P10 | Hi Gain | 0.500 | `-24.0dB` / **`+0.0dB`** / `+24.0dB` |
| P11 | Output | 0.500 | `-24.0dB` / **`+0.0dB`** / `+24.0dB` |

#### Trem Pan — 7 parameters

Tremolo, auto-pan, or circular motion; five LFO shapes.

| Knob | Name | Default (norm) | Display at 0 / default / 1 |
|-----:|------|---------------:|----------------------------|
| P1 | Mode | 0.000 | `Tremolo` / **`Tremolo`** / `Circle` |
| P2 | Rate | 0.700 | `0.10 Hz` / **`4.08 Hz`** / `20.0 Hz` |
| P3 | Depth | 0.500 | `0%` / **`50%`** / `100%` |
| P4 | Shape | 0.000 | `Sine` / **`Sine`** / `Trap` |
| P5 | Symmetry | 0.500 | `0%` / **`50%`** / `100%` |
| P6 | Phase | 0.000 | `0.0 deg` / **`0.0 deg`** / `360.0 deg` |
| P7 | Mix | 1.000 | `0%` / **`100%`** / `100%` |

Modes: **Tremolo** (same-gain amplitude modulation), **Auto-Pan** (equal-power opposite channels), **Circle** (quadrature pan plus a little radius motion). Shapes: Sine, Tri, Square, Ramp, Trap.

#### Carrier Ring — 7 parameters

A ring modulator, with envelope-follow and stereo width.

| Knob | Name | Default (norm) | Display at 0 / default / 1 |
|-----:|------|---------------:|----------------------------|
| P1 | Freq | 0.677 | `1.00 Hz` / **`439 Hz`** / `8000 Hz` |
| P2 | Fine | 0.500 | `-100ct` / **`+0ct`** / `+100ct` |
| P3 | Amount | 0.500 | `0%` / **`50%`** / `100%` |
| P4 | Wave | 0.000 | `Sine` / **`Sine`** / `Saw` |
| P5 | Tone | 0.800 | `200 Hz` / **`6660 Hz`** / `16000 Hz` |
| P6 | Follow | 0.000 | `0%` / **`0%`** / `100%` |
| P7 | Width | 0.000 | `0%` / **`0%`** / `100%` |

Follow lets the input envelope push the carrier up to +2 octaves. Width detunes the right-channel carrier slightly.

#### Quant Crush — 7 parameters

Bit-depth and sample-rate reduction, with dither and hold or linear interpolation.

| Knob | Name | Default (norm) | Display at 0 / default / 1 |
|-----:|------|---------------:|----------------------------|
| P1 | Bits | 0.570 | `2.0 bit` / **`10.0 bit`** / `16.0 bit` |
| P2 | Rate | 1.000 | `200 Hz` / **`Full`** / `Full` |
| P3 | Mix | 1.000 | `0%` / **`100%`** / `100%` |
| P4 | Filter | 0.500 | `0%` / **`50%`** / `100%` |
| P5 | Drive | 0.000 | `+0.0dB` / **`+0.0dB`** / `+24.0dB` |
| P6 | Dither | 0.000 | `0%` / **`0%`** / `100%` |
| P7 | Mode | 0.000 | `Hold` / **`Hold`** / `Lerp` |

Rate at 1.0 is the native sample rate (no decimation), displayed as `Full`. Filter is a pre/post anti-alias blend. **Hold** is classic sample-and-hold; **Lerp** interpolates between held samples.

#### Bloom Chamber — 10 parameters

A plate and a hall reverb, in addition to the dedicated Rev slot.

| Knob | Name | Default (norm) | Display at 0 / default / 1 |
|-----:|------|---------------:|----------------------------|
| P1 | Type | 0.000 | `Plate` / **`Plate`** / `Hall` |
| P2 | Time | 0.590 | `0.20 s` / **`2.24 s`** / `12.00 s` |
| P3 | Predelay | 0.100 | `0.0 ms` / **`20 ms`** / `200 ms` |
| P4 | Damp | 0.400 | `0%` / **`40%`** / `100%` |
| P5 | Low Damp | 0.200 | `0%` / **`20%`** / `100%` |
| P6 | Size | 0.500 | `0%` / **`50%`** / `100%` |
| P7 | Diffuse | 0.800 | `0%` / **`80%`** / `100%` |
| P8 | Spread | 0.800 | `0%` / **`80%`** / `100%` |
| P9 | Tone | 0.500 | `-100` / **`+0`** / `+100` |
| P10 | Mix | 0.300 | `0%` / **`30%`** / `100%` |

**Plate** is a stereo tank; **Hall** is an 8-line feedback delay network with early reflections. Time is RT60 in seconds. Size scales the delay network (about 0.45×–2.0×). Type only switches the process path; both algorithms are ready once the plugin is prepared.

Mix on every MFX type is equal-power dry/wet, except Level Press, which uses a linear parallel mix.

### Effect presets (69, all processed)

The preset menu starts with **Manual**, then these original presets, grouped here by category. Each preset belongs to one effect type.

**Modulation — Phase Lattice:** Slow Drift Phase, Liquid Keys, Jet Lattice, Pulse Swirl, Wide Glass Phase.

**Modulation — Comb Sweep:** Silver Sweep, Metal Sky, Tape Kiss, Hollow Tube, Doubler Shimmer.

**Organ — Twin Rotor:** Parlor Rotor Slow, Parlor Rotor Fast, Gritty Cabinet, Distant Spin, Soft Wobble.

**Drive — Edge Drive:** Warm Glue, Tube Crunch, Hot Lead, Folded Bass, Parallel Grit, Broken Radio.

**Dynamics — Level Press:** Gentle Level, Punch Press, Squash Pad, New York Blend, Brickwall.

**EQ — Tone Bands:** Air Lift, Warm Body, Telephone, Mud Cut, Bright Pluck, Scooped.

**Motion — Trem Pan:** Vintage Trem, Chop Gate, Lazy Pan, Orbit, Stutter Pan.

**Lo-Fi — Carrier Ring:** Bell Ring, Robot Voice, Tremble Ring, Alien Follow.

**Lo-Fi — Quant Crush:** Twelve Bit Grit, Toy Sampler, Console Dust, Smooth Decimate, Shatter.

**Reverb — Bloom Chamber:** Bright Plate, Vocal Plate, Small Room, Concert Hall, Dark Cathedral, Endless Bloom, Snap Plate, Ambient Wash.

---

## 12. Eco mode and CPU tips

### Quality: Full and Eco

v0.4 added a **Quality** parameter: **Full** (default) or **Eco**. It is append-only (parameter 291), so older projects and programs stay on Full.

Quality (parameter 291) is stored with the program and the project. From v0.5 through v0.9.1 it was on the PLAY page and on Q-Link 2; from v0.9.2 it is a parameter only (not on the touchscreen). In the v1.2.12 layout, Screen Mode **Q-Link 2** on every page is LEVEL (Volume); in Program Mode, Volume is **Q-Link 1**.

At note-on, **Eco**:

- Drops unison side voices (each partial plays as a single voice, even if Unison is on)
- Caps the tone at **two** partials (the first two that are on and that pass the key and velocity ranges)

Already-sounding notes keep the quality they were started with. Change Quality, then play new notes to hear it.

### Voice limit and the CPU safety net

Use **Voices** (Light / Mid / Heavy) as your first CPU control. Light is the safest cap on a busy track.

If a processing block overruns **85%** of real time, Xen Plus fades out the oldest *released* voices (about 8 ms) so the next block is cheaper. **Held notes are left alone.** If you still hear crackles, that safety net has nothing eligible to shed — switch to Eco, lower Voices, thin the tone, or use fewer MFX slots.

### Practical tips for the MPC

This build has not been tested on a real MPC. Desktop simulator figures are only orientation: the simulator is roughly 10–40× faster than a 2013-era ARM MPC. Trust the **MPC’s CPU meter** and your ears.

- Prefer **Light** or **Mid** voice limits while you learn a program’s cost.
- Turn **Unison** off, or use a size of 2, unless you need the width. Unison multiplies partial-voices and CPU.
- Four partials, 24 dB slopes, MultiSaw, and two busy MFX slots all add up. Eco is the fastest way to keep a dense part playable.
- **Open Ah Choir**, **Distant Vespers**, and **Octave Choir** are among the heavier factory programs. In v0.4, Open Ah Choir no longer uses unison (its two partials were already panned). Try them with Eco on and off (Quality is a parameter, not on the touchscreen) and watch the meter. The factory **Tri2 Lead** program already has Eco on, because Tri 2 in Full is costly.
- Sample-based programs need the wave ROM. If the bank is missing they still play, but as virtual-analog fallback, which is a different (usually cheaper) sound, not a missing-file silence.
- After a plugin update, re-add Xen Plus on existing tracks.

Factory drum-kit programs (**Acoustic Kit**, **Percussion Rack**, **Hat Closet**, and **Studio Kit**) are in the Perc category. Eco paths are used inside MultiSaw, Tri 2, the ladder filter, and Junction, on heavy or unison-side voices and whenever Quality is Eco. Junction Full is about 4.5× the Ladder at mid or high resonance (~19 µs per voice on a desktop, not an MPC figure), and about twice as fast at zero resonance, with the same sound. A four-note Junction Pad chord in Full was 4.80% of one desktop core (eight voices); in this build, any tone that uses Junction is capped at **four** voices when Quality is Full, which brings that case to about 2.4%. Eco keeps the programmed voice limit. The factory **Junction Lead** and **Junction Pad** programs still ship Eco — leave them there unless you have the CPU to spare, then play a new note after you switch Quality.

---

## 13. MIDI and performance

| Input | Behavior |
|-------|----------|
| Notes | Standard note on/off, velocity 1–127. |
| Pitch bend | Bipolar, 0 at rest. Range is **Bend Rng** (default ±2 semitones, up to ±48). |
| Mod wheel (CC 1) | Adds vibrato (LFO 1 pitch). |
| Sustain (CC 64) | Values 64 and above hold released notes; values below 64 release them. |
| Expression (CC 11) | Available as the matrix source **Express**. |
| All Notes Off | Releases sounding notes. |
| All Sound Off (CC 120) | Immediate kill with a short fade, not a release tail. |
| Program change | Loads the new program without cutting held notes. The new parameters are picked up on the next block. **Prog Ch** (a parameter, not on the touchscreen) enables this from the plugin side as well. Bank select MSB (CC 0) of 1 or higher addresses the 32 user slots. |

**MIDI Learn** and **Clear Learn** are still parameters; they are not on the touchscreen in this build. They can be automated from the host. With MIDI Learn on, touch an on-screen control (or automate the target) and move a CC. Incoming CCs are scaled across the target parameter’s range: CC 0 is the parameter’s minimum, CC 127 is its maximum (for Volume, that is −24 dB to +12 dB). The plugin does not send MIDI to other tracks (the MPC discards plugin MIDI out).

**Aftertouch** (channel and polyphonic) is a matrix source. **Soft pedal** (CC 67) is scaled by **Soft Pedal** (0–100, default 0, a parameter; previously on the FX and PIT pages): at full sense it drops level by about 6 dB and slightly closes the filter. Existing programs leave the sense at 0, so CC 67 is a no-op on them.

**Bend Mode** (Normal, Catch, Last, CatchLast) and **Fine Up / Fine Dn** (extra cents on top of Bend Rng) are parameters (they used to sit on the PIT page). Default is Normal with no fine offset, which matches earlier versions.

**Stretch** (Off, Mild, Medium, Strong) applies a piano-style stretch-tune curve around middle C. Default Off.

Save and reload your **MPC project** to keep edits. **User slots** (the User Slot, Save User and Load User parameters) store up to 32 programs in the plugin’s session chunk (a `PZ08` extra-state block). Saving a slot updates that memory immediately; writing `Content/user/bank.pz08` is deferred to a background thread so the audio callback never opens a file. The writer retries until the file is written, and it never overwrites a buffer that is mid-write. The MPC Plugin SDK only exposes a read API for plugin files, not a write API, so that file write is still best-effort: it can fail if Content is read-only, and there is no rename, rating, browser, or BANK page. If the file is missing, user slots still come back with the project, because they live in the session chunk. From v0.9.4 that extra-state block also restores MIDI learn maps, kit-key edits and LFO step patterns (as well as the slot bodies themselves). Program change and Load User are also applied at a safe point at the start of the next audio block, not in the middle of rendering.

The header **WRITE** button is the Save User parameter (640). **User Slot** and **Load User** remain parameters, not on the touchscreen.

Your own WAV files go in `Content/user/samples/` inside the plugin folder (the folder is included empty in the zip; create it yourself if it is missing). They are scanned once when the plugin loads; reload Xen Plus to pick up new files. Each WAV becomes a program in the **User Samples** category after the 982 factory programs. See `SAMPLE-LOADING.md`.

---

## 14. Factory sound categories

This build ships **982** original factory programs in **22** categories: Init, Piano, Keys/EP, Organ, Synth Lead, Synth Pad, Synth, Bass, Strings, Brass, SynBrass, Woodwind, Guitar, Plucks, Bells/Mallets, Choir/Vox, Drums/Perc, Arp, LoFi, FX/Atmos, Acoustic and Trap (the last two are new in v1.3.4). Browse them on the **BROWSE** page with the CATEGORY, SOUND and PROGRAM knobs, or from the MPC program list. The **Category** parameter is stored with the tone. If you have dropped WAV files into `Content/user/samples`, a **User Samples** category appears after the factory list.

The category notes below were written for the earlier 176-program library and are kept as a description of those original programs. Counts in the subheadings are for that earlier set, not the current 982.

Sample-based programs need the Core wave ROM. Without the bank they fall back to built-in virtual-analog.

### Init (1)

Init Tone

### Keys (11)

River Ivory, Porch Upright, Low-Lamp Grand, Felt Study, Sunday Parlour, Night Court Keys, Paper Hammer, Warm Landing, Ivory Spindle, Ledger Clavi, Courtyard Double

### Pads (15)

Harbor Glass, Northbound Air, Soft Circuit, Dusk Choir, Slow Mercury, Pale Current, Cloud Ledger, Tide Window, Vowel Horizon, Slow Ember Pad, Glass Meadow, North Choir Bed, Pressed Horizon, Junction Pad, Clockwork Pad

### Leads (16)

Copper Needle, High Wire, Amber Quill, Night Courier, Thin Gold, Signal Fire, Bright Lance, Velvet Edge, Copper Quill, Wire Channel, Saxello Walk, Bright Channel, Tri2 Lead, Junction Lead, Aftertouch Wah, Slice Lead

### Basses (12)

Low Harbor, Round Oak, Sub Pier, Rubber Step, Deep Ledger, Pluck Foundation, Smooth Column, Iron Root, Tuba Floor, Folded Oak, Deep Well, Iron Pedal

### Brass (12)

Open Gallery, West Porch Brass, Muted Corridor, Soft Section, Distant Stands, Warm Low Brass, Evening Horn, Low Brass Floor, Harmon Hall, Low Tuba Stand, Section Warmth, FXM Prism

### Strings (12)

Chamber Midday, Quiet Desk, Pizzicato Porch, Long Bow Hall, Close Quartet, Winter Section, Cello Study, High Desk Violin, Viola Room, Mid Viola Desk, Spiccato Porch, Close Viola Pair

### Winds (13)

Garden Flute, Reed Study, Wood Path, Soft Clarinet, Morning Oboe, Low Bassoon Room, Piccolo Bright, Tenor Walk, Recorder Path, Garden Ocarina, Porch Harmonica, Saxello Study, Soft Recorder

### Plucks (12)

Steel Porch, Harp Well, Kalimba Shelf, Marimba Patio, Glock Sparrow, Tube Hall, Worn Six-String, Thumb And Wire, Tranh Garden, Strumstick Porch, Balafon Yard, Harpsichord Study

### Organs (7)

Organ Loft, Reed Chapel, Drawbar Porch, Stone Gallery, Renaissance Loft, Drawbar Chapel, Stone Rotor

### Synths (17)

Simple Saw, Square Fold, Moving Edge, Analog Pad, Pulse Bed, Five-Saw Stack, Glass Sine, Noise Sweep, Pulse Lattice, Moving Glass, Super Saw Pad, Step Ladder, Chaos Walk, Slope Sweep, ADSR Snap, Key Crossfade, Vel Layers

### Perc (12)

Close Kit, Hand Drum, Shimmer Plate, Two-Drum Floor, Timpani Floor, Side Kit, Gong Terrace, Hand Metal, Acoustic Kit, Percussion Rack, Hat Closet, Studio Kit

The first eight Perc programs are ordinary tones (often layered kit waves). **Acoustic Kit**, **Percussion Rack**, **Hat Closet**, and **Studio Kit** are factory drum-kit programs. A **Kit** parameter (Off, Acoustic, Percussion, Hats, Studio) — not on the touchscreen — sits with per-key editing and **Kit Comp**. When all six kit compressors are off (the default on older programs), a single Level Press still runs on the bus buffers if the Kit Comp mix is up, which is how v0.7 sounded. When any of the six **Comp** switches is on, each bus has its own compressor. **Studio Kit** turns all six on. Hats on the factory kits share a mute group so a closed hat chokes an open one. Closed and pedal hats have a long enough decay to hear the sample’s peak, which sits around 11 ms. Keys are one-shot. Changing program does not drop a ringing kit voice mid-tail.

Factory maps (MIDI note numbers):

- **Acoustic Kit** (GM-ish): 35/36 kick, 38/40 snare, 42 closed hat, 44 pedal hat, 46 open hat, 43/45/47/48/50 toms, 49/51 cymbal, 37/39 extra, 54 gong.
- **Percussion Rack**: 60/62/64 conga, 65/67/69 timpani, 72 gong, 74/76 extra, 55 cymbal.
- **Hat Closet**: 42 closed hat (two velocity layers), 44 pedal, 46 open, 49/51 cymbal (can layer), 54 gong, 37/39 extra, plus 48/52/55 so notes around middle C also speak.


### Atmos (7)

Far Weather, Echo Terrace, Glass Harbor Night, Wind Over Wire, Glass Weather, Wind Terrace, Far Gong Night

### Choir (5)

Hall Vowels, Soft Murmur, Open Ah Choir, Octave Choir, Distant Vespers

Open Ah Choir, Distant Vespers, and Octave Choir are useful CPU stress programs; see [Eco mode and CPU tips](#12-eco-mode-and-cpu-tips).

### Bells (5)

Vibe Porch, Chime Well, Additive Chapel, Xylo Path, Glass Bell

### Arps (5)

Spiccato Steps, Pluck Sequence, Harpsi Run, Bright Steps, Thumb Steps

These are short-envelope, sequence-friendly tones. There is **no built-in arpeggiator** in this version.

### LoFi (5)

Dusty Keys, Toy Parlour, Broken Pavilion, Telephone Hall, Tape Porch

### SynBrass (4)

Brass Ensemble, Fanfare Soft, Analog Horns, Wide Section

### EPiano (5)

Tine Evening, FM Parlour, Suitcase Glow, Warm Tine, Tremolo Tine

---

## 15. Wave ROM and licenses

The Core bank is `Content/waves/bank.bin`: about **234 MB** (244,859,320 bytes), **1,732 waves**, **92 groups**, packed as 16-bit mono 44.1 kHz (PZBN001). It is memory-mapped once and shared by every Xen Plus instance on the machine. It is included in the plugin zip. The original v0.4.1 bank was about 175 MB (1,169 waves, 60 groups); later releases appended groups, and the current file is the rebuilt bank described in `Content/waves/MANIFEST.md`.

If the bank is missing, the engine falls back to built-in virtual-analog.

### Wave groups

Upright, Grand, SteelGtr, EnsStr, Pizzicato, Cello, Violin, Flute, Clarinet, Oboe, Bassoon, Trumpet, Horn, Trombone, Harp, Marimba, Organ, ReedTenor, Kalimba, Tubes, Glock, BassDrum, Snare, Hat, Tom, Cymbal, Conga, Timpani, Contrabass, Piccolo, Viola, Tuba, Vibes, Xylo, Harpsi, FMPiano, Recorder, Ocarina, Harmonica, Saxello, Balafon, Chimes, Glasses, DanTranh, RenOrgan, MuteTpt, Spiccato, Clavi, StrumStk, Gong, KitXtra, ChoirAh, ChoirOo, ChoirMm, TineEP, BellAdd, Drawbar, SynBras, VocalPad, WindNs

v0.3 added many of the later groups, including viola, tuba, vibes, xylophone, harpsichord, FM piano, recorder, ocarina, harmonica, saxello, balafon, chimes, wine glasses, đàn tranh, renaissance organ, muted trumpet, spiccato, clavi, strumstick, gong, extra kit, timpani, and original synthesised choir, tine, bell, drawbar, synth-brass, vocal-pad, and wind-noise waves. v0.4.1 rebuilt this bank (loop crossfades, TineEP retune, ensemble-string gain, and a few tighter key ranges). v0.5 ships the same file.

### Licenses

The plugin software is MIT.

The Grand group is adapted from **Salamander Grand Piano by Alexander Holm**, licensed under Creative Commons Attribution 3.0 Unported (CC BY 3.0):

- License: https://creativecommons.org/licenses/by/3.0/
- Source: https://github.com/sfzinstruments/SalamanderGrandPiano

This copy was adapted by AC3 Technologies for Xen Plus (resampled to 16-bit mono 44.1 kHz and reduced in layer count). It is not endorsed by the original author.

The other groups are CC0 1.0 (VSCO-2-CE, VCSL, Meta Steel Guitar, FreePats Upright Piano KW), plus original synthesised waves. Courtesy credits are in `Content/waves/ATTRIBUTION.md`. See also `MANIFEST.md` and `LICENSE` next to the bank. Those licenses govern the recordings.

---

## 16. What is in v0.7, and what is still later

The earlier sections already describe the shipping behaviour. This section is a summary of what landed in v0.6 and v0.7 versus what is still planned.

Landed in v0.6 (on top of everything in v0.5):

- **Engine::prepare** now prepares every DSP module (Env4, MultiSaw, Step LFO, EQ, Junction, PartialDelay, and the rest). Envelope times, MultiSaw pitch and the 16-step LFO table are correct at 48 kHz and 96 kHz, not only at 44.1 kHz.
- **X-Mod** reaches MultiSaw as well as the VA oscillator.
- Closed and pedal hats on **Acoustic Kit** and **Hat Closet** are at a usable level. `Engine::reset` and program-change keep-alive both see DrumKit voices.
- Level outliers were brought into line: **Side Kit**, **Tranh Garden**, **Close Kit** and **Kalimba Shelf** are louder; **Brass Ensemble**, **Analog Horns** and **Harbor Glass** are quieter.
- **PCM One Shot** is honoured (default Off). Side Kit and Close Kit use it.
- **Tri2 Lead** stays on Eco on purpose, because Tri 2 in Full is about twelve times a single saw.
- **MultiSaw** saw count and mix are adjustable; Five-Saw Stack plays five saws.
- **Step LFO** pattern, curve and length are selectable (default is the 16-step up/down, linear curve).
- **Kit** and **Kit Comp** are on the FX page. Comp is off by default.
- Full **T1–T4 / L0–L4** envelope controls, velocity curves and time keyfollow, behind **Env 4stg** (default Off, so existing programs still use A/D/S/R).
- Filter types, including Cascade, LPF 2, LPF 3 and Open, **follow the slope setting**. Iron Root is set to 24 dB so its Cascade sound is unchanged.
- Per-partial **3-band EQ** (low shelf, mid peak, high shelf, ±24 dB; bypass is bit-exact).
- A larger **mod matrix**: four destinations per slot, aftertouch, poly aftertouch, assignable CCs, envelope and Step LFO sources.
- **Key and velocity fade** widths, phase lock, and extra partial-delay modes (Hold, Key-off).
- The **Junction** analogue-style 4-stage low-pass (Full and Eco). Showcase programs use Eco.
- **Stretch tuning**, random pitch, stereo detune, **soft pedal** (CC 67), and bend modes (Normal, Catch, Last, CatchLast).
- Five new factory programs (**Junction Lead**, **Junction Pad**, **Key Crossfade**, **Vel Layers**, **Aftertouch Wah**), for 172 in total.
- This manual and the effects guide are bundled in the plugin zip.

Landed in v0.7:

- Oneshot voices free their slot when the envelope is idle, even if the key is still held. Close Kit no longer fills the voice cap with silent voices.
- A v0.5 or v0.6 session whose edit buffer had a stale Part On=Off no longer mutes Partial 1; the edit buffer is healed from the real partial after the chunk loads.
- **Analog Horns** is 2 dB quieter (volume −18 to −20), sitting with **Brass Ensemble**. A program change that jumps volume by 1 dB or more now applies the new volume immediately, so the first 15 ms is no longer played at the previous program's level.
- The per-partial EQ only rebuilds its filters when a setting actually changes (the sound is the same).
- Any Junction program is capped at **four** voices when Quality is Full, so a 4-note Junction Pad chord stays near 2.4% desktop instead of 4.80%. When Quality is Eco, that cap is not applied — the programmed Voices limit (Light 8 / Mid 16 / Heavy 24) is kept. Eco is still the recommended mode for Junction and other heavy programs. Factory Junction programs still ship Eco. Junction Full itself is about twice as fast at zero resonance (bit-identical); resonant patches still cost about 19 µs per voice, which is why the cap stays.

Those planned items that landed in **v0.8** are listed in [§18](#18-what-is-in-v08). Still later:

- A built-in arpeggiator (the Arps category is still short-envelope tones only)
- User-wave import, a true stereo wave ROM (see the mono-bank limit in §18), and separate “model” engines
- A full user-bank browser (rename, ratings, a BANK page). User slots in this build are session-chunk + a best-effort file; the SDK has no write API
- Hardware-tuned voice-limit numbers — the 8 / 16 / 24 caps are the current design, to be confirmed on a real MPC

---

## 17. Library features: what v0.8 exposes

The plugin vendors NiNi’s DSP and FX modules from `/workspace/purezen-engine` at commit `1d9b1ac` (a CPU pass on top of batch 3, `2b329b4`), taken from that commit only. The notes below follow the library README, §§11–14, and describe what the live plugin actually exposes. These landed as on-screen controls in v0.8; from v0.9.2 they are parameters (not on the three-page touchscreen), except for the LFO 1 rate and amp-depth knobs that remain on SOUND.

### LFO fade, offset, keyfollow, tempo sync, and the step editor

- LFO 1 rate, shape, key-trigger and **tempo sync** (**LFO1Sync**) are parameters. SOUND shows **Part LFO1 Rt** and **Part LFO1Amp** for the selected partial.
- **LFO2 Sync** is a parameter. It is off by default, which matches the unsynced LFO 2 of earlier versions. When it is on, LFO 2 follows the host tempo.
- Fade-in, fade-out, bipolar offset, and rate keyfollow (−100..+100, relative to C4) are parameters for LFO 1, with matching parameters for LFO 2. Trigger can be Legacy (the previous key-trigger behaviour), Free, Key, or Random. In v0.8 these appeared on the **LFO** page; from v0.9.2 they are off the touchscreen.
- **Step** shape, **Step Pat**, **Step Crv** and **Step Len**, plus the per-step editor **Step Idx** and **Step Val**, are parameters (in v0.8 they appeared on the EQ and LFO pages). Step data is stored with the session.

### FXM colours 1–4 and stereo PCM waves

- **FXM On** and **FXM Color** (1–4) are parameters (in v0.8 they appeared on the FX page). Depth is still **Part FXM** (0–16). With FXM On off (the default), playback uses the historical 1.5× sine wobble, so older programs are unchanged. With FXM On, colours are: 1 = mild 1.5× sine, 2 = brighter even harmonics, 3 = odd/square-like, 4 = inharmonic.
- **PCM Wave R** selects a second wave group for the right channel. The Core bank is still 16-bit **mono** 44.1 kHz: there is no true stereo file in the ROM. The right side is a second mono group played as dual-mono (a mid mix is used where the structure path needs a single source). If you leave Wave R at Off, PCM is mono as before. A genuine stereo wave ROM is not in this release; that is what the mono bank limits.

### Drum kits: per-key filter, envelope, EQ, and six comp buses

- **Kit** (Off, Acoustic, Percussion, Hats, Studio) and **Kit Comp**, plus per-key editing, are parameters (in v0.8 they appeared on the **KIT** page; from v0.9.2 they are not on the touchscreen).
- Per-key editing covers the selected **Kit Key**, **Key User**, level, pan, decay, filter type, cutoff, resonance, EQ, bus and mute. New `DrumKey` filter, envelope and EQ fields default off, so older kit programs are unchanged until you edit a key.
- Six **KitComp** buses each have their own Level Press. They only run when at least one **Comp N On** is enabled; otherwise the engine keeps the v0.7 single Level Press (or the dry path when Kit Comp is 0) so existing programs stay bit-identical. **Studio Kit** is a designed kit with per-key TVF/EQ and all six compressors on.

### Pan modes and hold flags

AmpSpace pan modes (Fixed, Random, Alternate, Keyfollow), bias, and HoldFlags (damper-free, redamper, receive flags) are tone parameters in v0.8. Defaults are Fixed pan, no bias, and redamper off, so older programs — including sustain re-press — behave as they did. Independent **Bend Up** / **Bend Dn** (parameters; in v0.8 they appeared on SYS) default to “link to Bend Rng” (−1).

MIDI learn, user slots, and program change are parameters (in v0.8 they appeared on the **SYS** page; see §13 and §18). Incoming program-change messages still load the new program without cutting held notes.

---

## 18. What is in v0.8

v0.8 wires NiNi’s third batch of modules (LfoCore, FxmPcm, DrumVoice / KitComp, MFX pack 3, AmpSpace and HoldFlags) and the engine and UI items from the gap list. Parameters are append-only: a v0.5, v0.6 or v0.7 session loads into this build, new features default off or neutral, and Partial 1 is still healed if an older edit buffer had it muted. This build has **864** parameters (627 of them from v0.7, then 237 appended), **176** factory programs, **16** touchscreen pages, and **69** effect presets.

Landed in v0.8:

- All fifteen MFX types are processed, including Wah Sweep, Slice Gate (tempo-synced via `setBpm`), Tape Echo, Pitch Shift and Gate Bloom. Every listed preset works. The plugin description says 69 presets, not 54.
- **LFO2 Sync** is real. Fade, offset, rate keyfollow, trigger modes, and a per-step LFO editor are on the **LFO** page.
- **Eighth Chop** is applied at a 1/8-note division (Rate 0.3125), not 2/3 of a beat.
- A **KIT** page holds Kit, Kit Comp, per-key editing, and six compressor buses. The single-compressor path is kept when all six are off.
- **FXM On** / **FXM Color** (1–4) and **PCM Wave R**. Because the bank is mono, R is a second group in dual-mono, not a stereo file.
- **Pitch keyfollow** (**Part Pit KF** on PIT).
- The modulation matrix can target MFX 1 and MFX 2 parameters P1–P8.
- **SYS**: MIDI learn, plugin-side program change, 32 user slots (session chunk plus a best-effort `Content/user/bank.pz08`; the SDK has no write API, Content may be read-only, and there is no BANK browser), independent bend up/down, legato interval, a second X-Mod depth, portamento start, an optional PCM unison cap and a 24 dB voice-limit flag (both off by default).
- Four new factory programs: **FXM Prism** (FXM colour 3 and a dual-mono trombone right wave), **Studio Kit** (designed kit, six comps), **Clockwork Pad** (LFO 2 tempo sync and a step LFO), **Slice Lead** (Eighth Chop).
- The DSP/FX library is vendored from commit `1d9b1ac`. That commit is a CPU pass on top of `2b329b4` with no API changes. Isolated module cost is lower (for example Bloom Chamber Plate 25.8 → 14.0 µs and Gate Bloom 13.9 → 7.0 µs, on NiNi’s computer). Whole-program desktop CPU of the factory bank stays around 2–3% at 44.1 kHz / 128; Junction Pad Full remains capped at four voices, as in v0.7. Eco still keeps each program’s own 8 / 16 / 24 limit.

The wave-ROM bank is unchanged from v0.4.1 (175.09 MB). You do not need to download it again.

This release was tested on a desktop computer and in the SDK host simulator, not on a real MPC.

## 19. What is in v0.9

v0.9 is a review pass on v0.8. Parameters are still append-only (864, no new ones). Sessions from v0.5 through v0.8 load, and user slots still round-trip. The wave-ROM bank is unchanged from v0.4.1. The DSP/FX library is still vendored from commit `1d9b1ac`.

- **MIDI Learn** writes CC 0–127 across each parameter’s normalised range (CC 0 = minimum, CC 127 = maximum), as this manual describes. v0.8 wrote the raw CC value as the plain parameter, so Volume jumped to unexpected levels.
- **Program change**, **Load User** and **Save User** no longer run file I/O or allocate on the audio thread. The in-memory slot is updated at a safe point at the start of the next audio block; writing `Content/user/bank.pz08` is done on a background thread.
- **Clockwork Pad** routes LFO 2 to filter cutoff, so it sounds different at 60 BPM and 120 BPM. v0.8 turned LFO 2 tempo sync on but routed it nowhere.
- **Structure Sync** resets the FXM phase and the right-channel PCM position, matching the vendored `FxmPcm::syncReset` (snap to loop start, or to 0 for a one-shot wave).
- **Pluck Sequence**, **FXM Prism** and **Clockwork Pad** sit between −24 and −18 dBFS on a fresh engine at C4, velocity 100.
- A back-to-back pass through the bank now matches an isolated render of each program to within about 1 dB. v0.8 left Analog Horns and Brass Ensemble 6–9 dB hotter in a bank pass, because a program change snapped the MFX parameter smoothers to the *previous* program’s drive and EQ, and oscillator random seeds were left over from the previous program. `Engine::reset` now primes every MFX to its default targets (the same starting point a fresh engine uses) and restores those seeds. Other programs’ designed levels are unchanged.

This release was tested on a desktop computer and in the SDK host simulator, not on a real MPC.

---

## 20. What is in v0.9.1

v0.9.1 is a single fix on v0.9. Parameters, programs, pages and the wave-ROM bank are unchanged, and sessions from v0.5 through v0.9 still load.

The background thread that writes `Content/user/bank.pz08` could skip a write: if it noticed a new snapshot while the audio callback was running, it marked that snapshot done and never retried. The in-memory slot and the session chunk were still saved. The writer now retries until the file is written, and the audio callback never overwrites a buffer that is mid-write.

---

## 21. What is in v0.9.2

v0.9.2 is a UI-only change on v0.9.1. Parameters, programs, audio and the wave-ROM bank are unchanged (864 parameters, append-only). Sessions from v0.5 through v0.9.1 still load and sound the same.

The touchscreen is cut from sixteen pages to **three**: **PLAY**, **SOUND** and **FX**, so it fits the MPC’s function keys without overflow. Each page shows only the essential controls (six on PLAY, nine on SOUND, five on FX). **Q-Link 13** remains Volume on PLAY and in Program Mode. Everything that left the screen — kit editing, the matrix, MIDI learn, user slots, Quality, and the rest — is still a parameter, still stored with the program and the session, and still automatable from the host. There is no on-screen Save User control; user slots still save with the MPC session.

This release was tested on a desktop computer and in the SDK host simulator, not on a real MPC.

---

## 22. What is in v0.9.3

v0.9.3 is a small fix on v0.9.2. Parameters, programs, the three-page layout and the wave-ROM bank are unchanged (864 parameters, append-only). Sessions from v0.5 through v0.9.2 still load and sound the same, and factory programs render bit-identically to v0.9.2.

The on-screen **FX Type** and **FX Mix** controls now turn the insert on and off for you. In v0.9.2 the insert’s **FX** switch was off-screen and defaulted to Off (including on Init Tone), so choosing Chorus or Delay did nothing. A live edit of FX Type or FX Mix (from the touchscreen or the host) sets that switch on if Type is Chorus or Delay, and off if Type is Off. Program changes and loaded sessions keep the stored switch, so existing sounds do not change until you edit.

**Vibrato** on PLAY is a performance control that adds LFO 1 pitch movement; it is not a macro. **M1 Preset** has 70 steps: Manual, then the 69 named presets.

This release was tested on a desktop computer and in the SDK host simulator, not on a real MPC.

---

## 23. What is in v0.9.4

v0.9.4 is a small reliability fix on v0.9.3. Parameters, programs, the three-page layout and the wave-ROM bank are unchanged (864 parameters, append-only). Sessions from v0.5 through v0.9.3 still load and sound the same, and factory programs render bit-identically to v0.9.3.

The on-screen **FX Type** and **FX Mix** controls still turn the insert on and off when you edit them. Program changes, session and chunk loads, and user-slot loads now wrap their parameter writes in an explicit loading flag (`Plugin::LoadGuard`) rather than relying on a short timing window, so those official paths keep the stored insert switch even if Type or Mix is written slowly or out of index order (170 of the 176 factory programs store Type on and the switch off). A live edit of FX Type or FX Mix still couples as in v0.9.3. If a host recalls parameters one at a time without entering that load window, those writes still look like live edits.

User slots, MIDI learn maps, kit-key edits and LFO step patterns now come back from `bank.pz08` (and from the session extra blob) on the next launch, when that file is present and valid. A missing or damaged file is ignored and does not crash. Saving the file on a standalone MPC is still best-effort, because the SDK gives plugins no official way to write files. Your sounds still save with the MPC session either way.

Desktop checks in this release include new `fx_sw_load_test` and `userbank_roundtrip_test` coverage, and a soak of all 176 factory programs. The highest desktop CPU figure reported for that soak was about 9.8% (**Five-Saw Stack**). This release has not been tested on a real MPC; treat desktop CPU figures as orientation only.

---

## 24. What is in v0.9.5

v0.9.5 is a touchscreen and MFX-level release on v0.9.4. Parameters and programs are unchanged (864 parameters, append-only; 176 factory programs). Sessions from v0.5 through v0.9.4 still load. `Plugin::LoadGuard` behaviour is unchanged.

The three pages — PLAY, SOUND and FX — are drawn as a charcoal software-synth-style editor. The identity header sits at the top of the 1280×628 tab (the host still draws its own 110 px bar above that), with the AC3 TECHNOLOGIES wordmark, XEN PLUS, an Init Tone / category bay, a live QUALITY readout, and PROGRAM nnn / 176. A left rail marks the current page; the function keys still switch tabs. On SOUND, PART 1–4 tabs on the rail write param 17 (Q5) and replace the Partial knob. Volume, Attack, Release, the Part ADSR, Rev Send and FX Mix are knobs, matching the rest of the editor. Font is Titillium Web. Art is original; there are no Roland or other third-party names, logos or assets. Q-Link assignments are the same as v0.9.4.

Known limits of this skin: the Init Tone name and the PROGRAM index in the header do not update when you change program (the MPC’s own program list is the live name). The left-rail PLAY / SOUND / FX labels are not themselves tappable. Q-Link captions are not painted on the device UI — the firmware does not draw them.

The DSP/FX library is now vendored from purezen-engine commit `f7f2fa5` (“Cap MFX output at −0.3 dBFS and trim hot factory presets”), taken from that commit only, as a drop-in on `1d9b1ac`. There are no new EffectIds, no new parameters, and still 69 MFX presets. A hard −0.3 dBFS (0.966) safety ceiling sits on the comb, phaser, drive, wah, Bloom Chamber and Tone Bands outputs. Eight hot factory presets are trimmed:

| Preset | What changed |
|--------|----------------|
| Broken Radio | Output 0.75 → 0.61 (−5.04 dB) |
| Telephone | Output 0.65 → 0.56 (−4.32 dB) |
| Tube Crunch | Output 0.55 → 0.35 (−7.20 dB) |
| Hot Lead | Output 0.48 → 0.30 (−6.48 dB) |
| Warm Glue | Output 0.62 → 0.54 (−2.88 dB) |
| Folded Bass | Output 0.50 → 0.42 (−2.88 dB) |
| Parallel Grit | Output 0.55 → 0.33 (−7.92 dB) |
| Gritty Cabinet | Drive 0.65 → 0.58 |

Factory programs that use those presets are quieter or cleaner, by up to about 7 dB, which is intended. They are: **Copper Quill** (Hot Lead), **Saxello Walk**, **Strumstick Porch**, **Tine Evening**, **Warm Tine** and **Chaos Walk** (Warm Glue), **Bright Channel** (Tube Crunch), **Folded Oak** (Folded Bass), **Stone Rotor** (Gritty Cabinet), **Broken Pavilion** (Broken Radio), **Telephone Hall** (Telephone), and **Analog Horns** (Parallel Grit). **Moving Glass** uses Hollow Tube, which was not retrimmed; its clipping is handled by the output ceiling.

Desktop checks in this release include `validate.py` (0 errors, 0 warnings), the existing plugin tests (`purezen_test`, `fx_type_test`, `fx_sw_load_test`, `userbank_roundtrip_test`, `userbank_write_test` — all 0 failures), `chunk_compat` (sessions from v0.5 through v0.9.4 load, with 0 parameter mismatches on a v0.9.4 default chunk), the engine’s DSP (1511/1511), FX (330/330), preset (69/69) and opt (174/174) tests, `host_sim test` (PASS), and a soak of all 176 factory programs. The soak found no NaN or Inf, no stuck voices, and no malloc, locks or fopen on the audio thread during `process()`. At factory settings (4-note chord, 0.5 s, 44.1 kHz / 128) mean desktop CPU was 3.75% against 3.71% in v0.9.4 (Δ +0.05%). The heaviest Full / Heavy figure was 7.83% (**Chamber Midday** and **FXM Prism**); Eco / Heavy reached 10.11% (**Chamber Midday**). Peak level changes for the 13 factory programs that use a trimmed or ceiling-affected MFX preset, measured on that same 4-note comparison (negative is quieter):

| Program | MFX preset | Peak v0.9.5 | Peak v0.9.4 | Δpeak |
|---------|------------|-------------|-------------|-------|
| Copper Quill | Hot Lead | −16.21 dBFS | −12.20 dBFS | −4.01 dB |
| Saxello Walk | Warm Glue | −15.52 dBFS | −12.68 dBFS | −2.85 dB |
| Bright Channel | Tube Crunch | −16.45 dBFS | −11.14 dBFS | −5.31 dB |
| Folded Oak | Folded Bass | −14.51 dBFS | −12.80 dBFS | −1.71 dB |
| Strumstick Porch | Warm Glue | −23.45 dBFS | −21.43 dBFS | −2.02 dB |
| Stone Rotor | Gritty Cabinet | −14.14 dBFS | −13.79 dBFS | −0.35 dB |
| Moving Glass | Hollow Tube (ceiling) | −8.48 dBFS | −8.20 dBFS | −0.29 dB |
| Broken Pavilion | Broken Radio | −7.04 dBFS | −2.64 dBFS | −4.40 dB |
| Telephone Hall | Telephone | −6.61 dBFS | −2.64 dBFS | −3.97 dB |
| Analog Horns | Parallel Grit | −26.67 dBFS | −22.94 dBFS | −3.74 dB |
| Tine Evening | Warm Glue | −12.01 dBFS | −9.93 dBFS | −2.07 dB |
| Warm Tine | Warm Glue | −12.24 dBFS | −9.44 dBFS | −2.81 dB |
| Chaos Walk | Warm Glue | −12.45 dBFS | −10.62 dBFS | −1.82 dB |

The exact drop depends on the notes and voicing you play. On a second check (4-note chord from MIDI 36 in minor-third steps, velocity 100, 0.5 s), **Copper Quill** measured −6.4 dB and **Bright Channel** −7.1 dB against v0.9.4, so expect up to about 7 dB on the hottest programs rather than the smaller figures in the table. If a program now sits too low in a mix, raise its Volume or the track level.

A few other programs that use a ceilinged MFX type (for example phasers, comb, bloom or Tone Bands that were not among the eight retrims) are also a little quieter, which is the safety ceiling doing its job. This release has not been tested on a real MPC; treat desktop CPU figures as orientation only.

---


## 25. What is in v0.9.6

v0.9.6 is a fix-only release on v0.9.5, plus live program name and number in the header. The original 864 parameters are unchanged (append-only) and two display-only readouts were appended: **Prog Name** at 864 and **Prog Num** at 865. They are not automatable. There are still 176 factory programs, and they render bit-identically to v0.9.5. Sessions from v0.5 through v0.9.5 still load — the first 864 parameters match, and the new ids are simply not in those chunks.

**User banks.** `bank.pz08` still writes the live kit-key and LFO-step dump first (so a v0.9.5 loader is unchanged). It then appends a `PSLT` tail with each used slot’s own tables. After a restart, Load User restores each slot’s keys and steps, not the defaults and not another slot’s values. A bank saved in v0.9.5 or earlier has no `PSLT` tail; the live dump is copied into every used slot so Load User does not wipe the tables. That is the best an old bank can do, because it never stored per-slot tables. The on-disk buffer is 1 MiB (constructor and worker allocation only; `process()` is untouched).

**FX Type / Mix auto-enable.** Official program, session and user-slot loads still use `Plugin::LoadGuard`. For a host that restores parameters one at a time without that flag:

1. Re-applying Type or Mix at the current value is not treated as a live edit, so it does not turn the insert on.
2. An explicit FX-switch write outside a load window holds off auto-enable for 50 ms. Further parameter writes in that window extend the hold, so a slow host walk cannot override the stored switch.
3. A later standalone Type or Mix *value change* (a touchscreen or Q-Link edit) arrives after the hold expires and still couples.

The 50 ms hold is still a timing window. It is kept because neither the VST2 ABI nor this SDK can reliably tell a touchscreen or Q-Link edit from a host parameter recall. Every change arrives through the same `setParameter(index, value)` call, with no origin flag. The MPC draws the touchscreen itself, so the plugin never sees a gesture begin or end (`audioMasterBeginEdit` is a plugin-to-host call, not the other way around). Thread identity is not a reliable signal either: the host contract says screen and knob edits arrive on the audio thread, while project load, preset load and automation can arrive on the UI thread, but a host may also recall on the audio thread. Auto-enable is therefore the same-value skip and the 50 ms hold, not a claimed source. A residual remains: a host that writes a *new* Type value as the only write, never sends the FX switch, and is not inside LoadGuard, still looks like a live Type edit and will couple. A complete recall that includes the FX switch is covered. The two header readout parameters (864 and 865) were added only for the live Labels; they do not affect auto-enable or factory audio.

**Docs and the SOUND page description.** `ui.json` on SOUND now matches the skin: PART 1–4 buttons on the Partial parameter (param 17), not a Partial knob. The effects guide’s Output and Drive figures were recomputed from each effect’s own `formatDisplay`. Edge Drive Output is a linear map from 0–1 onto −24…+12 dB, so Broken Radio’s Output of 0.61 displays as −2.0 dB, not 20·log10(0.61). This zip also includes the corrected v0.9.5 manual section (programs on trimmed MFX presets are quieter by up to about 7 dB) and the v0.9.5 release notes.

Desktop checks in this release include `validate.py`, the existing plugin tests plus the new `fx_sw_loadguard_gap_test` and the extended `userbank_roundtrip_test` (including a v0.9.5 `bank.pz08` with no `PSLT` tail), `chunk_compat` (sessions from v0.5 through v0.9.5 load, with 0 parameter mismatches on a v0.9.5 default chunk), `host_sim`, a bit-identical render of all 176 factory programs against v0.9.5, and a short soak for allocations, NaN and stuck voices. This release has not been tested on a real MPC.

---


## 26. What is in v0.9.7

v0.9.7 sits on v0.9.6 and is aimed at three known limits of that release, plus two header fixes from the v0.9.6 review. Parameters (866, append-only: the original 864 plus the two display-only header readouts), programs (176) and factory audio are unchanged, and they render bit-identically to v0.9.6 (and so to v0.9.5). Sessions and user banks from v0.5 through v0.9.6 still load. Q-Link assignments are unchanged from v0.9.4.

**The header follows a restored session.** In v0.9.6, a host that restored only the state chunk (and not also the program index) left the header on the previous program: `currentProgram_` is not stored in the chunk, and the header sync then overwrote the restored readout params. In v0.9.7, if those params come back as a matching, valid program index, the plugin adopts that index without calling `setProgram` — calling it would replace the just-loaded tone with the factory program. Edited values in the chunk are kept. A v0.9.5 chunk has no those ids, so it still needs the host’s program index, as before.

**Load User shows the slot name.** After you load a user slot, the header name is that slot’s name (for example “User 4”) when the slot has one, instead of the factory program name. The program number still follows the current factory program (you have not changed program). Choosing a factory program again puts the factory name back. If you save the session after Load User, that name comes back when the session is restored. A session saved before this, or a v0.9.5 session, shows the factory name, as before.

**Q-Link captions are painted on the touchscreen.** Each on-screen control now shows its Screen-Mode Q-Link index (for example **Q13** next to Volume on PLAY, **Q5** next to PART on SOUND) as a small muted label on the tab background. The assignments themselves are the same as in v0.9.4; only the labels are new. The MPC firmware does not draw these captions on the plugin tab, and `Q-Links.json` has no caption field — the skin paints them. Captions are for Screen Mode (the plugin’s own pages). Program/Track Q-Link mode is still the host’s display, using the parameter names the plugin already reports. This release has not been tested on a real MPC, so how the host’s Q-Link sidebar looks on hardware is still unknown.

**The left rail still cannot switch pages.** The TUI action list is only `Q-Link`, `Show Overlay`, `Toggle Switch` and `Focus Lost`. None of those tell the MPC to change a function-key tab. A Button can only write a plugin parameter (as PART 1–4 already do for param 17). `Local/` handles are UI-only and stay on the current tab. The plugin has no host opcode that selects a tab. Folding the three pages into one tab with a local page parameter would make the rail work, but it would take page switching away from the function keys, which is how the MPC is meant to change tabs. So the PLAY / SOUND / FX labels stay a visual indicator; use the function keys.

**The remaining FX auto-enable gap is still there, and it cannot be closed without a timing guess or a change in live behaviour.** A host that writes only a *new* FX Type, never sends the FX switch, and is not inside LoadGuard, still looks like a live Type edit and will turn the insert on. v0.9.7 re-checked the SDK for a non-timing origin, including the idea of auto-enabling only while a Xen Plus page is focused and only after a UI or Q-Link gesture the plugin can observe:

- Every change arrives as `setParameter(index, value)`, with no origin flag.
- `audioMasterBeginEdit` / `EndEdit` are plugin-to-host, not the other way around. The MPC draws the touchscreen itself, so the plugin never sees a touch or a Q-Link turn begin.
- TUI actions do not notify the plugin. `FromGesture`, `TabLimited` and `Local/` are host-side bindings: they never arrive as a flag on `setParameter`.
- `effVendorSpecific` returns 0. The host contract does not give a reliable automation-state distinction, and thread identity is not reliable (screen and knob edits arrive on the audio thread, but a host may also recall there).

Dropping auto-enable entirely would close the gap, but then a Type or Mix edit from the screen or a Q-Link would no longer turn the insert on, which is the intended live behaviour. Auto-enable only from a timing window around a gesture the plugin cannot actually see is still a timing guess. The v0.9.6 same-value skip and 50 ms hold are therefore unchanged.

Desktop checks in this release include `validate.py`, the existing plugin tests, `chunk_compat` (sessions from v0.5 through v0.9.6 load), `host_sim`, a bit-identical render of all 176 factory programs against v0.9.6, and a short soak for allocations, NaN and stuck voices. This release has not been tested on a real MPC.

---

## 27. What is in v0.9.8

v0.9.8 sits on v0.9.7 and is a small header fix. Parameters (866, append-only), programs (176) and factory audio are unchanged, and they render bit-identically to v0.9.7 (and so to v0.9.6 and v0.9.5). Sessions and user banks from v0.5 through v0.9.7 still load. Q-Link assignments are unchanged from v0.9.4. The painted header version is still taken from the plugin source, and now reads **v0.9.8**.

**A session without a saved user-slot name no longer leaves a stale name in the header.** In v0.9.7, if you had just loaded a user slot (so the header showed, for example, “User 4”) and then restored a session of the same program that was not saved after Load User, the sound came back correctly but the header could keep saying “User 4”. In v0.9.8 that name is cleared, and the factory program name is shown instead. A session that *was* saved after Load User still brings the slot name back, as in v0.9.7.

**FX auto-enable is unchanged.** Changing FX Type or FX Mix still turns the insert on, as in v0.9.7. The remaining Type-only gap is documented in [section 26](#26-what-is-in-v097) and is kept on purpose.

Desktop checks in this release include `validate.py`, the existing plugin tests (including a same-program restore with no saved slot name), `chunk_compat` (sessions from v0.5 through v0.9.7 load), `host_sim`, a bit-identical render of all 176 factory programs against v0.9.7, and a short soak for allocations, NaN and stuck voices. This release has not been tested on a real MPC.

## 28. What is in v0.9.9

v0.9.9 sits on v0.9.8 and is a hardware UI fix. Parameters (866, append-only), programs (176) and factory audio are unchanged, and they render bit-identically to v0.9.8 (and so to v0.9.7, v0.9.6 and v0.9.5). Sessions and user banks from v0.5 through v0.9.8 still load. Q-Link assignments are unchanged from v0.9.4. The painted header version is still taken from the plugin source, and now reads **v0.9.9**.

**The touchscreen skin now has the required key the MPC needs to draw the UI.** A photograph of v0.9.8 on hardware showed the host chrome and Init Tone correctly, with the whole plugin area a solid blue and none of the skin, pages, header or controls drawn. The official SDK (`ui-reference.md` §1.3 and §3.5) says that if `TUI.json` exists but fails to parse — including a missing required key — the plugin still loads, but Program Edit shows no tabs at all, and the default 16-slider skin is not used. That matches the photograph.

The required key that v0.9.8 omitted is `qlinkBoundsData` on each tab. The official `gen_ui.py` always writes it, and Acoustic Guitar, Santana and RI-7 all include it. `validate.py` and `host_sim` do not check for it, which is why the desktop suite passed. v0.9.9 adds the key, in the documented key order, with four vertical rectangles around the knob columns. Everything else in the skin is unchanged: same PNGs (rebaked only so the header reads v0.9.9), same overlay duplicate-`version` keys, same 1280×628 8-bit RGB backgrounds and 8-bit RGBA film strips.

This is the most likely cause, and the only missing required key a full audit of the v0.9.8 `TUI.json` found. It cannot be confirmed without loading v0.9.9 on the same MPC. If the screen is still blank after that, send a new photograph and we will keep looking.

**FX auto-enable is unchanged.** Changing FX Type or FX Mix still turns the insert on, as in v0.9.8. The remaining Type-only gap is documented in [section 26](#26-what-is-in-v097) and is kept on purpose.

Desktop checks in this release include `validate.py`, the existing plugin tests, `chunk_compat` (sessions from v0.5 through v0.9.8 load), `host_sim`, a bit-identical render of all 176 factory programs against v0.9.8, and a short soak for allocations, NaN and stuck voices.

---

*Xen Plus by AC3 Technologies — Fourfold instrument, version 0.9.9. Software MIT; wave ROM under the licenses in Content/waves. DSP and FX library notes use purezen-engine at commit f7f2fa5 (MFX level pass on 1d9b1ac / 2b329b4), vendored from that commit, not the working tree.*

## v1.0.1

v1.0.1 sits on v1.0.0 and maps projects saved in v0.9.9 and earlier onto the categorised program list. Parameters (868, append-only: the original 866 plus Program and Category browsers), programs (176) and factory audio are unchanged, and they render bit-identically to v1.0.0 (and so to v0.9.9, matched by name). Sessions and user banks from v0.5 through v1.0.0 still load. A v0.9.9 session now also shows the right program name and number in the header. Q-Link assignments are unchanged from v1.0.0. The painted header version is still taken from the plugin source, and now reads **v1.0.1**.

## v1.1.3

v1.1.3 removes every pop-up and list window, puts the library on the PLAY page, and removes duplicate sounds.

- **No pop-ups.** The skin-drawn lists of v1.1.2 and the MPC menus are gone. Program, Sound and M1 Preset are stepped knobs with a name readout; Category (20 buttons), Partial (4), FX Type (3) and M1 On (2) are button rows. Every control sits in its own Q-Link cell and that cell's Q-Link turns it. A tap moves the Q-Links and the data wheel to the control.
- **Library on PLAY.** Tap a Category button, then turn **Sound** (Q12, new parameter 868) to step through that category; the readout shows the program name. Program (Q11) still steps through every program.
- **No duplicate sounds.** Four programs that were near-copies of another were removed: Warm Landing (→ Low-Lamp Grand), Square Fold (→ High Wire), Spiccato Steps (→ Spiccato Porch) and Tine Velvet (→ Tine Room). 200 → 196 programs. No sample data was removed. A project saved with one of them still opens with its saved sound, under its twin's name. Program numbers after each removed program moved down; projects from v1.1.2 and earlier are mapped by name, and the host's re-send of the old number right after loading is mapped once.
- **Pulse Strings DC fix.** The PWMStr waves now use a gentle ~10 Hz DC-blocking high-pass across the whole sample instead of subtracting the loop average, so the attack no longer carries a DC step. Output DC is about 0, the low "thump" in the first 400 ms is about half of v1.1.0's and a quarter of v1.1.2's, and the level above 20 Hz is within 0.2 dB of v1.1.0.
- Parameters: 0–867 are unchanged; v1.1.2's four list parameters (868–871) are replaced by **868 Sound**, 869 in total. Every other program renders bit-identically to v1.1.2. The painted header version reads **v1.1.3**.

## v1.1.1

v1.1.1 fixes the Program menu on the PLAY page. In v1.1.0 the menu still listed the original 176 names against 200 programs, so a pick from it could open a different program than the one shown, and programs 177–200 could not be reached from it. The menu now lists all 200 programs in order, and a new build check fails if any menu's labels ever disagree with its parameter. It also sends display updates only after the plugin's internal program bookkeeping is released, which removes a possible freeze with hosts that hold a lock around both program changes and display updates; picking a program right after opening a pre-v1.0.0 project now always plays that pick; and the new looped waves (v1.1.0 groups 60–81) have their DC offset removed, which mostly affects Pulse Strings. The original 176 programs still render bit-identically to v1.0.3, and the original 1,169 waves are byte-for-byte unchanged. Parameters (868), Q-Links and the 3 pages are unchanged. The painted header version reads **v1.1.1**.

**Automation note (since v1.1.0).** The Program menu and the four PCM wave menus grew (176 to 200 programs, 60 to 82 waves). Saved projects are unaffected, because Xen Plus restores these by their stored value. Host automation lanes or parameter-only snapshots recorded on these five menus in v1.0.x store a 0–1 position, which now points at a different entry; re-record those lanes.

## v1.1.2

v1.1.2 fixes the pop-up menus, which opened empty on the MPC. The **Program**, **Category** (PLAY) and **M1 Preset** (FX) fields used the MPC's built-in menu (MenuOverlay). The MPC fills that menu only for its own instruments and never asks an external VST2 plugin for its choices, so the menu always opened empty. The 200 names added to the skin in v1.1.1 couldn't fix this, because the MPC doesn't read them for that menu. Each field now opens a full-screen list that Xen Plus draws itself:

- Tap the field (or press Enter on it) to open the list. The current choice is lit.
- Tap a choice to select it, and the list closes. Tap **X** at the top right to close without a change. Tapping the choice that is already lit does nothing, so use X.
- **Program** shows the 200 programs on four pages (1-50, 51-100, 101-150 and 151-200), using the page buttons at the top. It opens on the page that holds the current program. **Category** shows 20 entries and **M1 Preset** shows 70.
- Only one list is open at a time. A project saved while a list is open reopens with every list closed. Q-Links still step all three values, and turning one closes its open list.

Parameters 0–867 are unchanged. Four UI-only parameters are appended: 868 Program List, 869 Program Page, 870 Category List and 871 M1 Preset List, for 872 in total. They can't be automated and don't change the sound. Programs, waves, Q-Links and the 3 pages are unchanged, and the 176 original programs still render bit-identically to v0.9.9. The painted header version reads **v1.1.2**.

## v1.1.0

v1.1.0 adds 24 factory programs (177–200) and 22 new PCM wave groups (60–81): electric bass (Karoryfer Fashionbass, CC0), clean, jazz and drive electric guitars (FreePats, CC0), multisampled tine, reed and FM electric pianos, tonewheel organs and analog and wavetable synths rendered by AC3's own Meridian engine, FreePats synth brass (CC0), and six band-limited single-cycle waves made from AKWF (CC0). The new programs sit after the original 176, so v1.0.x program numbers still open the same sound. The PCM wave menus now list 82 waves, and saved projects keep their wave. Parameters (868), Q-Links and the 3 pages are unchanged, and the original 176 programs render bit-identically to v1.0.3. The bank is now 222 MB. The painted header version reads **v1.1.0**.

## v1.0.3

v1.0.3 sits on v1.0.2 and fixes three edge cases in how projects saved in v0.9.9 or earlier pick their program. If audio was running while the project loaded, the host's re-sent program number could sometimes land on the wrong program (for example Strumstick Porch or Slow Ember Pad instead of Reed Study); the old-project bookkeeping now never runs at the same moment as a host load. Opening an old project after a v1.0.x project in the same plugin instance now maps the program correctly. A project file the plugin rejects no longer affects the next program you pick. Parameters (868, append-only), programs (176) and factory audio are unchanged and render bit-identically to v1.0.1. Q-Link assignments are unchanged. The painted header version now reads **v1.0.3**.

## v1.0.2

v1.0.2 sits on v1.0.1 and makes the pre-v1.0.0 program-index redirect one-shot. It closes after 2 seconds, or on any later host program change, so picking a program from the list after opening an old project plays the program that is shown. Parameters (868, append-only), programs (176) and factory audio are unchanged, and they render bit-identically to v1.0.1. Sessions and user banks from v0.5 through v1.0.1 still load. Q-Link assignments are unchanged from v1.0.0. The painted header version is still taken from the plugin source, and now reads **v1.0.2**.
