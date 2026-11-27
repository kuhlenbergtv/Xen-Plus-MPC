# Pure Zen v1.1.0

Pure Zen v1.1.0 adds new sounds. The original 176 programs and every saved project are unchanged.

## New sounds

- **24 new factory programs** (numbers 177–200), placed after the original 176 so the program numbers saved in v1.0.x projects still open the same sound:
  - Keys/EP: Tine Room, Tine Velvet, Reed Club, Glass FM Keys
  - Organ: Wheel Drawbars, Wheel Perc Jazz
  - Synth Lead / Pad: Stacked Saw Lead, Stacked Saw Pad, Pulse Strings
  - Synth: Cycle Saw, Cycle Square, Cycle FM, Cycle Overtone
  - Bass: Finger Electric, Muted Finger, Mono Analog Low, Growl Table
  - SynBrass: Brass Synth Two
  - Guitar: Clean Electric, Hollow Jazz Box, Drive Rhythm
  - Choir/Vox: Vowel Table Pad, Cycle Formant
  - LoFi: Cycle Chip
- **22 new wave groups** (463 waves) that any partial's PCM wave menu can pick:
  - Electric bass with velocity layers, from Karoryfer Fashionbass (CC0).
  - Clean, jazz and overdriven electric guitars, from FreePats (CC0).
  - Multisampled tine, reed and FM electric pianos, tonewheel organs, and analog and wavetable synths, rendered by AC3 Technologies' own Meridian engine (no third-party audio).
  - Synth brass, from FreePats (CC0).
  - Six band-limited, exactly tuned single-cycle waves made from AKWF (CC0, Kristoffer Ekstrand).
- The sample bank grows from 175 MB to 222 MB. The original 1,169 waves are byte-for-byte unchanged.

## Compatibility

- Parameters are unchanged at 868. The PCM wave menus now list 82 waves instead of 60, and saved projects keep the wave they had.
- All 176 original programs render bit-identically to v1.0.3 and v0.9.9.
- Old projects (v0.9.9 and earlier, and v1.0.x) open on the right program.
- Q-Link assignments and the 3 pages are unchanged. The header now reads v1.1.0.

## Tested

- The full suite passes 15 of 15, including bit-identity, chunk compatibility, legacy sessions, the soak test and the catalogue.
- NiNi's old-project probe passes 10 of 10, with P9 at 300 of 300.
- No program clips. The new programs' levels are in the same range as the existing library.

Credits and licences are in `Content/waves/ATTRIBUTION.md`, `MANIFEST.md` and the `LICENSE-*.txt` files.
