# Zen-Plus 500 → Xenology conversion notes (for the v1.2.6 build)

Status: PREPARED, NOT SHIPPED — blocked on the v1.2.3 engine source (see
REPORT.md in this folder). Everything below is ready to drop into that
source when Wallace provides it.

## Source bank (verified Nov 26/27)
- `Zen-Plus-500-Preset-Bank_0_zo5x.zip`: 500 SFZ presets, 10 folders × 50,
  100 WAVs (10 timbres × roots 36/48/60/72/84 × 2 velocity layers).
- All 500 SFZs parse clean; every preset uses exactly one timbre and the
  identical region template (roots 36–84, key ranges 24–41/42–53/54–65/
  66–77/78–96, velocity split 1–79 / 80–127, loop_continuous,
  loop_start 7056, loop_end inside the sample). Loop data is identical
  for a given sample across all presets that use it.
- WAVs: mono, 16-bit, 44.1 kHz — already the bank's PCM format.
- No preset name exceeds 24 chars; no duplicate names.

## Waves (DONE, proven)
- New bank groups 82–91, one per timbre, 10 waves each:
  82 Air_Choir · 83 Analog_Lead · 84 Crystal_Bell · 85 Felt_Piano ·
  86 Metal_Perc · 87 Round_Bass · 88 Soft_Strings · 89 Velvet_EP ·
  90 Warm_Pad · 91 Wood_Mallet.
- `work/adapt_append.py` (adapted from bank-rebuild/append_waves.py)
  appends them to the v1.2.5 bank: 1,632 → 1,732 waves, 92 groups.
  Parse-back verified: the first 1,632 index records and the whole old
  PCM region are byte-identical; new PCM is byte-identical to the source
  WAVs; offsets cumulative; no silent/zero-length waves; loops valid.
  Extended bank 244,859,320 B (233.5 MiB), sha256 feeaf58824fc8144…
  (`work/bank_v126.bin`, reproducible in seconds from the script + the
  v1.2.5 release download).
- MANIFEST/pack_summary additions are the script's printed group lines
  ("group 82 ZP500-Air_Choir 10 waves … Zen-Plus 500 Preset Bank
  (Wallace, synthesized)").

## Programs (GENERATOR READY, cannot be built yet)
- `work/presets_zp500.h`: `makeFactoryZP500()` + a 500-row table in
  SFZ-native units, mirroring the existing sample-program form (one PCM
  partial via the `pcm()` helper on the timbre's group; the engine's
  bank lookup resolves root/velocity layers from the index records).
  Syntax- and range-validated against the v1.2.0 API surface (500
  programs build, 0 range violations). MUST be re-verified against the
  v1.2.3 source when it arrives (append-only field discipline in this
  codebase makes drift unlikely, not impossible).
- Required companion changes (listed in the header): waves.h group
  names 82–91 (ZPAirChoir, ZPAnaLead, ZPBell, ZPFelt, ZPMetal,
  ZPBass808, ZPStr, ZPVelvet, ZPPad, ZPMallet; kNumWaveGroups 82 → 92),
  catalog.h kWaveGroupCats 82–91 = 13,3,14,1,11,4,6,18,2,8, and a
  factory() append in presets.h.
- Stored order: Wallace's 10 folder blocks × 50 (Bass & 808 · Bells &
  Plucks · Keys & Electric Pianos · Leads & Synths · Pads & Atmospheres
  · R&B · Strings & Choir · Textures & One Shots · Trap · Trap Soul),
  alphabetical within a folder. Programs 427–926.

## Mapping (SFZ global → program)
- ampeg_attack/decay/release (s) → amp env times via the inverse of
  engine.h envSec() (0.0015 × 9000^(t/1023)).
- ampeg_sustain: the source writes dB (−8…−1) where SFZ expects
  percent. Mapped AS dB → sustain level 1023 × 10^(dB/20) (407…911).
  Not clamped to 0.
- cutoff (Hz) → inverse of cutoffHz() (20 × 1000^(c/1023)).
- resonance: SFZ unit is dB → Q = 10^(dB/20) → engine reso01 via the
  slope filter's Q curve (Q = 0.7071 × (25/0.7071)^reso01) → 0…1023.
- fil_type=lpf_2p (all 500) → kFltLPF, flt_slope 0 (12 dB/oct).
- tune (cents, −4…+4) → partial fine (cents, −50…+50 range).
- volume (dB) → tone volume offset on the family base of −8 dB.

## Unmapped / compromised — read before building
- lfo1_freq + lfo1_depth (158 presets): the SFZ gives the LFO no
  target opcode (no lfo1_pitch / lfo1_cutoff), so it is inert in the
  source format too. NOT mapped. If Wallace wants it as vibrato, the
  honest map is lfo1_rate (inverse lfoHz) + lfo1_pitch in cents —
  his call.
- Categories: the engine has 20 fixed instrument-family categories;
  the bank's folders are genre/use collections (each mixes 4–5
  timbres) and Trap / R&B / Trap Soul have no engine equivalent.
  Rule used: each program takes its TIMBRE family's category
  (Round_Bass→Bass, Crystal_Bell→Bells/Mallets, Wood_Mallet→Plucks,
  Metal_Perc→Drums/Perc, Felt_Piano→Piano, Velvet_EP→Keys/EP,
  Analog_Lead→Synth Lead, Warm_Pad→Synth Pad, Soft_Strings→Strings,
  Air_Choir→Choir/Vox). Folder organisation survives as the stored
  block order. Alternative (folder wins, e.g. every Trap preset under
  one category) is a one-line table change — Wallace's call.
- Resonance mapping assumes the SFZ dB unit; the bank's values
  (0.15–1.35) are small under any reading, so the audible risk is low.
