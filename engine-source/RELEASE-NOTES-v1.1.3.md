# Pure Zen v1.1.3

Pure Zen v1.1.3 removes every pop-up and list window, puts a category library on the PLAY page, removes duplicate sounds and fixes Pulse Strings' DC. Use it instead of v1.1.2.

## No pop-ups

- The MPC's own menu (MenuOverlay) opens empty for an external VST2 plugin, and the skin-drawn lists of v1.1.2 were still separate windows. v1.1.3 has neither. Every choice sits on its page:
  - **Button rows:** Category (20 buttons on PLAY), Partial (1–4 on SOUND), FX Type (Off / Chorus / Delay) and M1 On (Off / On) on FX.
  - **Stepped knobs with a readout:** Program (all 196, `Category: Name`), Sound (program name) and M1 Preset (preset name).
- Exactly 3 full-screen pages (PLAY, SOUND, FX). Each page is a 4 × 4 grid of Q-Link cells, and every control sits in its own cell, so the Q-Link in that cell turns it (Bank Direction "Column").
- Tapping a control moves the Q-Links and the data wheel to it (Mouse Down → Q-Link), so the data wheel steps the selected field. Knobs also follow a vertical drag.
- Picking FX Type Chorus or Delay still turns the insert FX on; Off turns it off.

| Page | Q13 | Q14 | Q15 | Q16 | Q9 | Q10 | Q11 | Q12 | Q5–Q8, Q1 |
|---|---|---|---|---|---|---|---|---|---|
| PLAY | Volume | Cutoff | Reso | Vibrato | Attack | Release | Program | Sound | Category buttons (4 per cell) |
| SOUND | Part Cutoff | Part Reso | Part LFO1 Rt | Part LFO1Amp | Part Attack | Part Decay | Part Sustain | Part Release | Q5: Partial 1–4 |
| FX | Rev Send | FX Mix | FX Type | M1 Preset | M1 On | | | | |

## Library on PLAY

- Tap a **Category** button to jump to the first program in that category. The lit button is the current category.
- Turn **Sound** (Q12) to step through the programs of that category. Its readout names the program. Past the last program it stays on the last one.
- **Program** (Q11) still steps through all programs in the grouped order.

## No duplicate sounds (200 → 196 programs)

A parameter-distance check (`tools/near_dups.py`, threshold 0.6) found four programs that were near-copies of another. They are removed from the list. No sample data was removed.

| v1.1.2 # | Removed | Kept twin (v1.1.3 #) | Distance |
|---|---|---|---:|
| 9 | Warm Landing | Low-Lamp Grand (4) | 0.486 |
| 58 | Square Fold | High Wire (26) | 0.529 |
| 160 | Spiccato Steps | Spiccato Porch (94) | 0.090 |
| 178 | Tine Velvet | Tine Room (174) | 0.493 |

The closest remaining pair is 1.0 apart (the drum kits, which play different kit maps). All 196 names are unique. See `LIBRARY.md` for the full list and counts per category.

**Old projects.** Program numbers after each removed program moved down. A project saved in v1.0.0–v1.1.2 has its program number mapped to the same program by name, and the host's re-send of the old number right after loading is mapped once (within 2 seconds). Projects from v0.9.9 and earlier keep their existing name-based map. A project saved on a removed program opens with its saved sound, shown as its twin.

## Pulse Strings DC fix

v1.1.1 removed DC from the PWMStr waves by subtracting the loop average, which pushed the attack to about −0.19 and doubled Pulse Strings' low thump; the group was then re-normalised and lost about 2.8 dB. v1.1.3 starts again from the v1.1.0 PWMStr samples and applies a gentle ~10 Hz DC-blocking high-pass across the whole sample (steady-state through the loop, run backward through the attack, eased in over the first 50 ms), with no re-normalisation. Only those 16 waves changed. Loop seams and the first sample are unchanged, and nothing clips.

Pulse Strings, single notes C2–C7 (NiNi's render metric):

| | v1.1.0 | v1.1.2 | v1.1.3 |
|---|---|---|---|
| Output DC | +0.012…+0.014 | −0.006…−0.007 | +0.0002 |
| <20 Hz peak, first 400 ms (thump) | 0.0115–0.0135 | 0.0233–0.0280 | 0.0027–0.0072 |
| Level above 20 Hz (dB) | −31.3…−33.5 | −33.3…−35.5 | −31.5…−33.5 (within 0.2 dB of v1.1.0) |

Full-band RMS is 2.2–3 dB under v1.1.0 because v1.1.0's included the sub-20 Hz DC step that this fix removes.

## Compatibility

- Parameters 0–867 are unchanged in order, ID and range. v1.1.2's four list parameters (868–871) are replaced by **868 Sound**, so there are 869 parameters.
- Every program except Pulse Strings renders bit-identically to v1.1.2 (195 of 195, matched by name).
- Pitch bend (±2 semitones by default) and the mod wheel (vibrato) work as before.
- Bank: 232,894,280 bytes (same size), sha256 `0d88160da67171b53c0be0c24b4cc640cacc20c34399e7ca4764ea7696cbc9d2`.
- The header reads v1.1.3.

## Tests

- `tools/no_popup_test.py --tabs 3 --qlinks`: no MenuOverlay, Show Overlay or list window anywhere; exactly 3 pages; every control wholly inside one Q-Link cell, driven by that cell's Q-Link. Passes on the repo skins and the built plugin's skins.
- `tools/library_host_test.cpp` (VST2 host): 20/20 category taps, the Sound knob reaches all 196 programs exactly once, readouts follow, v1.1.2 chunks and host re-sends land on the same sound (19/19 each), v1.1.3 chunks are not remapped, FX Type turns the insert on, pitch bend ±2 semitones, mod wheel vibrato.
- `tools/render_all.cpp` + `tools/bitid_compare.py`: every program vs v1.1.2 by name.
- The full desktop suite passes (18 test programs, 0 failures, including chunk compatibility from v0.5, the legacy session and index tests, bit-identity vs v0.9.9 and v1.0.3, the soak, the user-bank round trip, the library host test and every program vs v1.1.2).
- These tests ran on a desktop host simulator, not on an MPC.
