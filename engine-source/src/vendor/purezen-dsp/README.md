# Pure Zen DSP modules

Header-only C++17 drop-in replacements for parts of the Fourfold engine
in `/workspace/purezen-mpc/plugins/PureZen`. Original algorithms and
original names — Pure Zen by AC3 Technologies, not affiliated with Roland.

These modules sit in this folder, which is a sibling of `fx/`. They do
**not** include `engine.h`, `tone.h`, or the MPC SDK. Grok Bot can copy
`dsp/` into the plugin tree (the same way `fx/` was vendored into
`src/vendor/purezen-fx/`) and wire them into v0.5.

Include the umbrella, or any one header:

```cpp
#include "purezen_dsp.h"   // env4, slope_filter, multisaw, step_lfo, drum_kit,
//                            partial_eq, mod_matrix, key_vel_fade, vcf_models,
//                            pitch_extras, lfo_core, fxm_pcm, drum_voice,
//                            amp_space
```

Every module follows the same rules as the effects library:

- No allocation, locks, or I/O in the per-sample / per-block path.
- Coefficients and time constants are computed in `prepare()` / `set()` /
  `setup()` / `noteOn()` (control rate, typically every 16 samples, matching
  `engine.h`'s `kCtrl`). `tick()` and `process()` are adds and muls only —
  no `exp`, `tan`, `pow`, or `sin` on the audio path.
- NaN-safe and denormal-safe (`NoDenormalsScope` plus `flushDenorm` on
  feedback state).
- Times in **0..1023** use the same `envSec` mapping as `engine.h`:
  `0.0015 * 9000^(t/1023)` ≈ 1.5 ms .. 13.5 s. Cutoff and LFO-rate
  mappings match `cutoffHz` and `lfoHz` exactly, including the tempo-sync
  note-division table.

```bash
./tests/build.sh            # FX harness + presets + DSP tests, then run all three
./tests/build.sh compile-arm64
./tests/build.sh compile-arm32
```

## 1. `Env4` — four-stage envelope  (`env4.h`)

Replaces `struct Env` in `engine.h`. Covers SPEC 5.4–5.6 and review
items 7, 4 and 10.

| Method | Role |
|--------|------|
| `prepare(sr)` | Store the sample rate, default kill fade 8 ms. |
| `setup(t1,t2,t3,t4, l0,l1,l2,l3,l4, adsr, pitchLike)` | Full 4-stage setup. Times 0..1023. Pitch levels **L0–L4** are −511..+511 (output −1..1). Amp/filter levels **L1–L3** are 0..1023 (output 0..1); L0 and L4 are 0. Safe at control rate (live Attack/Release macros). |
| `setupAdsr(a,d,s,r, adsr, pitchLike)` | Convenience while `tone.h` still has only a/d/s/r. |
| `setVelocity(vel01, curve, levelSens, t1VelSens, t4VelSens, releaseVel01=0.5)` | Curve 0 = FIXED, 1–7 as below. Sens −100..+100. |
| `setKeyfollow(midiNote, timeKf)` | Time KF on **T2–T4** (not T1), relative to C4. +100 halves times two octaves above C4. |
| `setOneshot(bool)` | Skip the sustain hold; T3 goes straight to T4 (looped one-shots). |
| `setLegatoHold(bool)` | See trigger(), below. |
| `setKillMs(ms)` | 5–10 ms window, default 8. |
| `trigger()` | Click-free retrigger from the **current** level. With legato hold on and the envelope still held (T1–Sustain), this is a no-op. If the previous note is already releasing, it retriggers from the current level so a mono legato is not silent (review item 4). |
| `triggerHard()` | Start from L0 (pitch) or 0 (amp/filter). |
| `release()` | Enter T4. One-shot ignores note-off. |
| `kill()` | Linear fade to 0 in the kill window. Use this for voice steal and CC120; prefer it over `forceOff()`. |
| `tick()` / `tickN(n)` | One sample, or `n` samples (use `tickN(kCtrl)` at control rate). |
| `value()`, `stage()`, `idle()`, `sounding()`, `held()` | State. Stages: `kT1, kT2, kT3, kSustain, kT4, kKill, kIdle`. |

**ADSR switch.** When `adsr` is on, T2 is skipped and only L3 is the
sustain, matching the manuals. Amp/filter attack goes to a velocity-scaled
peak of 1; pitch attack goes to +1 and a negative L3 is ignored (also
matching the manuals).

**Shape.** Each segment is a 4th-power ease-out (fast, then settles)
that hits the target **exactly** on the last sample, so stage timing is
`round(envSec(T)·sr)` — within 0.2 % of the requested time at 44.1 and
96 kHz, well inside the 2 % budget. No per-sample `exp()`.

**Velocity curves.** 0 FIXED (ignore velocity), 1 linear, 2 soft (²),
3 hard (√), 4 very soft (³), 5 very hard (v^0.35), 6 late, 7 early.

### Wiring into `engine.h`

In `PartialVoice`, replace `Env amp, flt, pit` with `dsp::Env4 amp, flt, pit`.

- `amp.prepare(sr)` from `PartialVoice::prepare`.
- Until `tone.h` grows T1–T4 / L0–L4 fields, call
  `amp.setupAdsr(amp_a+attack_mac, amp_d, amp_s, amp_r+release_mac, adsr_sw, false)`
  (and the same for filter and pitch, with `pitchLike=true` on `pit`).
  `updateCtrl` already re-calls `setup` for the Attack/Release macros —
  `setup` / `setupAdsr` are safe mid-segment.
- At note-on: `setVelocity`, `setKeyfollow`, `setOneshot`,
  `setLegatoHold(t.legato)`, then `trigger()` (or `triggerHard()` on a
  fresh voice).
- Voice steal and CC120: `amp.kill()` instead of `forceOff()` or a hard
  zero of the gain (review item 10). The existing 8 ms `steal_g` ramp
  in `renderOsc` can be removed once the envelope does the fade.
- At control rate: `amp.tickN(period)` in place of the
  `for (k=0;k<period;k++) amp.tick()` loop.

## 2. `SlopeFilter` — 12 / 18 / 24 dB slopes  (`slope_filter.h`)

Replaces the 18 dB and ladder paths in `struct Filt`. Covers SPEC 5.5
and review item 8.

```cpp
SlopeFilter f;
f.prepare(sr);
f.setMode(SlopeFilter::kLPF);          // also kBPF, kHPF, kPeak
f.set(cutoffHz, reso01, slope, topology, hpfHz);  // control rate
y = f.process(x);                      // per sample
```

- **Slope** 0/1/2 = 12/18/24 dB/oct.
- **Topology** `kSvf` or `kLadder`.
  - SVF 12: one TPT state-variable filter (Simper).
  - SVF 18: that 12 dB SVF **plus a one-pole whose**
    `g = 1-exp(-2π·fc/sr)` **tracks the same cutoff**. This is the
    review-item-8 fix — the engine currently uses a fixed `g = 0.5`
    (~4.9 kHz) and Ladder/Cascade/Open ignore slope.
  - SVF 24: two SVFs, the second at `1.02·fc` with a slightly lower Q.
  - Ladder 12/18/24: 2 / 3 / 4 one-pole stages with the same tracking
    `g`, tanh (Full) or a cheap rational clip (Eco) in the feedback path.
    Resonance is reduced near 0.48·sr so a high-reso note stays bounded
    at 44.1, 48 and 96 kHz.
- **`reso01`** 0 = Butterworth Q (√2/2); 1 ≈ Q of 25, just shy of
  oscillation.
- **Separate HPF.** `hpfHz > 20` turns on a one-pole high-pass in front
  of the main filter, with `g` also computed in `set()` (today
  `applyFiltPan` recomputes `exp` every sample). `hpfHz ≤ 20` disables it.
- **`setQuality(kEco)`** skips the Padé tanh on the ladder (uses the
  rational clip only). Use this in an Eco voice path.

Measured slopes at 44.1 kHz, 500 Hz cutoff, around 4×fc (2 kHz vs 8 kHz),
resonance 0: SVF −12.4 / −18.1 / −24.4 dB/oct; ladder −11.5 / −17.2 /
−22.9 dB/oct. All within 3.5 dB of the design figures.

### Wiring into `engine.h`

Replace `Filt` with `SlopeFilter`, or call one from the `slope == 1`
branch and from the `kFltLadder` / `kFltCascade` cases.

- In `updateCtrl`, where `filt.set(...)` is today:
  `filt.set(cutoffHz(cut), reso, pp.flt_slope, isLadder ? kLadder : kSvf, cutoffHz(pp.hpf))`.
- Drop the per-sample HPF in `applyFiltPan`; the module already does it.
- `process(x)` is a drop-in for `Filt::process`.

## 3. `MultiSaw` — detuned stack, 3–9 (default 7)  (`multisaw.h`)

Replaces `Osc::renderMulti` and the naive Tri 2 / Tri 3 / Sine 2 cases
in `renderVa`. Covers SPEC 5.3. `setCount` also accepts 1, so a single
bandlimited Tri 2 / Tri 3 / Sine 2 can replace those VA shapes.

```cpp
MultiSaw s;
s.prepare(sr);
s.setCount(7);                // 1..9; 3, 7, 9 are the usual stacks
s.setDetune(pp.ssaw_det);     // 0..127, same units as tone.h
s.setMix(0.55f);              // 0 = centre-heavy, 1 = sides-heavy
s.setWave(MultiSaw::kSaw);    // also kTri2, kTri3, kSine2
s.setQuality(cheap ? MultiSaw::kEco : MultiSaw::kFull);
s.setFreq(c_freq);            // control rate
s.noteOn(seed);               // random free-running phases, seeded
sample = s.tick();            // or s.render(buf, n)
```

- **Detune curve** is slow at first, then opens: at 127 the outer pair
  is about ±50 cents, with a slight L/R asymmetry so the stack does not
  sound static. **Mix curve** turns the sides up and the centre down,
  then RMS-normalises.
- **Full** quality is a PolyBLEP saw on every oscillator. **Eco** is a
  raw saw (the same cheap path `engine.h` already uses for unison side
  voices). At 7 saws, Full is about 4× a single PolyBLEP saw on this
  desktop — less than 7× because the per-osc work is small — and Eco is
  cheaper still. Use Eco for unison-side voices or an Eco program mode.
- **Tri 2** is a bandlimited triangle at 2× frequency (integrated
  PolyBLEP square). **Tri 3** is a bandlimited triangle plus a 3rd
  harmonic, muted when 3f exceeds 0.48·sr. **Sine 2** is a cheap
  Bhaskara sine plus a 2nd harmonic, similarly muted. Eco Tri 2 is the
  naive fold (aliased), kept as a cheap option.
- **Aliasing** (inharmonic / total energy, detune = 0 so side
  oscillators do not count as inharmonic), 44.1 kHz:

  | Config | C7 | C8 |
  |--------|---:|---:|
  | 7-saw Full (PolyBLEP) | 0.30 % | 0.12 % |
  | 7-saw Eco (raw) | 7.46 % | 10.01 % |
  | 1-saw Eco (raw reference) | 5.79 % | 11.02 % |
  | Sine 2 Full | 0.00 % | 0.00 % |
  | Tri 2 Full | 0.01 % | 0.42 % |
  | Tri 2 Eco (naive fold) | 0.07 % | 1.45 % |
  | Tri 3 Full | 0.00 % | 0.01 % |

### Wiring into `engine.h`

Add a `MultiSaw ssaw` member on `Osc` (or `PartialVoice`).

- `ssaw.prepare(sr)` once; `ssaw.noteOn(rng)` from `Osc::trigger`.
- At control rate: `setDetune(pp.ssaw_det)`, `setFreq(c_freq)`,
  `setQuality(uni > 0 ? kEco : kFull)`.
- `renderMulti` becomes `return ssaw.tick()`.
- For `kTri2` / `kTri3` / `kSine2` in `renderVa`, a one-oscillator
  MultiSaw (`setCount(1)`, `setWave(...)`, `setFreq`, `tick()`) is a
  bandlimited drop-in for the current naive shapes.

## 4. `StepLfo` and `ChaosGen`  (`step_lfo.h`)

Replaces the `kLfoStep` (a fixed 8-step table) and `kLfoChaos` (a
period-2 collapse) branches of `struct Lfo`. Covers SPEC 5.7 and review
item 6.

```cpp
StepLfo lfo;
lfo.prepare(sr);
lfo.setSteps(values, length, curves);   // values -1..1, length 1..16, curves 0..36 or null
lfo.setRate(pp.lfo1_rate, pp.lfo1_sync, bpm);  // or setRateHz(hz)
lfo.setSmooth(amount01);                // 0 = follow the curve, 1 ≈ half-step TC
lfo.setFade(t0123);                     // fade-in, envSec-mapped; or setFadeSec
lfo.setOffset(off);                     // -1..1, or -100..100 (auto-scaled)
lfo.setKeyTrigger(pp.lfo1_keytrig);
lfo.trigger(seed);                      // key-on: optional phase reset, fade restart
v = lfo.tickN(period);                  // control rate
```

- **37 per-step curves** (0–36): hold, linear, ease in/out, smoothstep,
  delayed, 2/3/4-stair, sine, charging, overshoot, pulse, tent, and
  variants. Polynomials only, no per-sample `exp()`.
- **Tempo-sync helper** `lfoHzSync(r, bpm)` uses the same 14-entry
  note-division table as `engine.h`.
- **`ChaosGen`** is a logistic map `x := 3.99 x (1-x)` with `x0` in
  (0, 1) and **not 0.5**. A period-2, a collapse to 0 or 1, or a
  non-finite state kicks the orbit, so 64 ticks produce 64 distinct
  values (the previous engine produced 2). `StepLfo` advances the
  chaos generator on each cycle wrap; you can also call
  `ChaosGen::tick()` directly, once per LFO period.

### Wiring into `engine.h`

Add a `StepLfo step` on `Lfo` or `PartialVoice`.

- Once `tone.h` has a 16-step table, `setSteps(table, length, curves)`
  at program load. Until then, `setSteps` with a per-tone array of
  your choosing replaces the hard-coded 8-step pattern.
- `setRate(pp.lfo1_rate, pp.lfo1_sync, bpm)`, `setFade`, `setOffset`,
  `setKeyTrigger`, then `trigger(seed)` on note-on.
- At control rate: `step.tickN(period)` for the Step shape;
  `step.chaos().tick()` (or `chaosValue()`, already advanced on wrap)
  for the Chaos shape. On `retrig()`, call `chaos().trigger(seed)` —
  `x0` will not be 0.5.

## 5. `DrumKit` — per-key drum voice layer  (`drum_kit.h`)

New path; the engine has no kit mode yet. Covers SPEC 5.10. Sample
playback goes through a callback so this plugs into the existing bank
without depending on `bank.h`.

```cpp
bool lookup(void* ctx, int waveId, int midi, int vel, SampleView& out);
// Fill out.data / frames / rootHz / sampleRate / loopStart / loopEnd.
// Called from noteOn only, never from process().

DrumKit kit;
kit.prepare(sr, maxBlock);
kit.setLookup(&lookup, ctx);
kit.key(42).layer[0].on = true;
kit.key(42).layer[0].waveId = /* bank id */;
kit.key(42).muteGroup = 3;      // 0 = off, 1..31
kit.key(42).compBus   = 2;      // 0 = none, 1..6
kit.key(42).oneshot   = true;
kit.key(42).decay     = 400;    // 0..1023
kit.key(42).assign    = DrumAssign::Single; // or Multi
kit.noteOn(46, 100);            // applies choke / SINGLE first
kit.process(L, R, n, busL, busR);  // ADDS to the buffers; zero them first
```

- **Four wave layers per key** with velocity ranges and inward fade
  widths (`vFadeLo`, `vFadeHi`) for velocity switching and crossfades.
- **Per-key** level, pan, key-offset (−24..+24), fine (−50..+50),
  decay (0..1023 via `envSec`), mute group, output assign, compressor
  bus, one-shot, and MULTI/SINGLE assign.
- **Mute groups** choke every other sounding voice in the group with
  an 8 ms (`Env4::kill`) fade — closed hat cuts open hat within the
  kill window. **SINGLE** does the same for a retrigger of the same
  key. **MULTI** allows overlapping hits.
- **One-shot** ignores note-off; the sound ends with the decay
  envelope (and with the sample, if the wave is unlooped).
- **Routing.** `compBus` 1..6 and `output` are metadata. `process`
  always mixes to main L/R; if you pass `busL` / `busR` (arrays of 6
  float pointers), voices also write to their compressor bus. The
  actual kit compressor (`Level Press` or a dedicated one) is applied
  by the engine on those buses — this module only does the routing
  and the choke logic.
- **`SampleView`** is a non-owning view. A `lookup` that wraps
  `shared_bank()` / `WaveView` is a few lines in the engine.
- **Eco** quality uses nearest-neighbour interpolation instead of
  linear; all active layers still play. 4-layer Full is about 2.5×
  1-layer Full on this desktop.

MIDI range is A0–C8 (21–108, 88 keys), 32 voices, 31 mute groups, 6
compressor buses.

### Wiring into `engine.h`

A `DrumKit` sits beside `Engine` (tone vs kit is a top-level mode,
SPEC 5.10). Implement `SampleLookup` from `WaveView`, call `noteOn` /
`noteOff` from the engine's MIDI, and `process` from the engine's
`process()` before the insert FX. Do not run this on a tone program.

## 6. `PartialEq` — per-partial 3-band EQ  (`partial_eq.h`)

Covers SPEC 6.3 (and the review nice-to-have “no partial EQ”). Low shelf,
mid peak with Q, high shelf. Cheap enough for every partial: three
transposed-form-II biquads, with a bypass fast path.

```cpp
PartialEq eq;
eq.prepare(sr);
eq.set(true,
       250.f,  +3.f,          // low Hz, low dB
       1000.f, 1.2f, -1.5f,   // mid Hz, mid Q, mid dB
       4000.f, +2.f);         // high Hz, high dB
y = eq.process(x);            // per sample; or eq.processBlock(buf, n)
eq.setGains(lowDb, midDb, highDb);   // live, from the matrix
```

- **Gains** ±24 dB (SPEC 6.3); typical programs stay within ±15. Frequencies
  20–16,000 Hz, also capped at 0.48·sr. Mid Q 0.5–16.0.
- **Coefficients** (RBJ cookbook, `sin`/`cos`/`pow`) are computed in `set()`,
  at control rate. `process()` is adds and muls only.
- **Bypass.** `setOn(false)`, or every |gain| under 0.05 dB, skips the
  biquads and returns the input unchanged (bit-exact).
- **Magnitude** at the band centres is within 0.5 dB of the target
  (analytic `magnitudeDb(hz)`, and a sine-RMS check) at 44.1 and 96 kHz.

### Wiring into `engine.h`

Add a `PartialEq eq` on `PartialVoice`. `eq.prepare(sr)` from
`PartialVoice::prepare`. In `updateCtrl`, `eq.set(...)` from the
partial’s `eq_*` fields (and add any matrix EQ amounts from
`ModMatrix::eqLowDb()` etc.). In the voice render, after the filter
and before pan: `x = eq.process(x)`.

## 7. `ModMatrix` — 4-slot (up to 8) modulation matrix  (`mod_matrix.h`)

Covers SPEC 5.8 and the review note “small matrix”. Four slots by
default, configurable to 8. Each slot has one source and up to four
destinations, each at depth −63..+63. Evaluated at control rate into a
flat destination array. No allocation.

```cpp
ModMatrix mx;
mx.setSlotCount(4);
mx.setSource(0, ModMatrix::kLfo1);
mx.setDest(0, 0, ModMatrix::kPitch,  40);
mx.setDest(0, 1, ModMatrix::kCutoff, 30);
mx.setCcNumber(0, 74);          // general CC1 listens on CC 74
mx.setAll(frame);               // or mx.set(src, value) / applyCc(cc, v)
mx.noteOn(seed);                // rolls random-per-note
mx.evaluate();                  // control rate, every kCtrl samples
float semi = mx.pitchSemitones();
float atk  = mx.attackScale();  // 2^dest, ×0.5 .. ×2
```

**Sources:** velocity, key, aftertouch (channel and poly), mod wheel,
pitch bend, four general CCs with assignable CC numbers, LFO1, LFO2,
step-LFO position, pitch / filter / amp envelopes, and random-per-note.

**Destinations:** pitch, cutoff, resonance, level, pan, pulse width,
X-mod / FXM depth, LFO1/2 rate and depth, envelope attack / decay /
release (as a time scale), structure depth, and the three partial-EQ
gains.

`evaluate()` sums `src · (depth/63)` into `dests()` (index by `Dest`),
then clamps each amount to −1..1. Depths themselves are clamped to
±63 on `setDest`. Helpers convert the amounts:

| Helper | +63, src = +1 |
|--------|----------------|
| `pitchSemitones()` | +12 semitones |
| `eqLowDb()` / Mid / High | +15 dB |
| `attackScale()` / `decayScale()` / `releaseScale()` | ×2 (and ×0.5 at −63) |
| `lfo1RateMul()` / `lfo2RateMul()` | ×4 (two octaves, matching `engine.h`) |

`usesSource` / `usesDest` let the engine skip unused work (the same
idea as today’s `need_lfo2`).

### Wiring into `engine.h`

Replace the 4-slot, one-destination loop in `updateCtrl` with a
`ModMatrix` on the tone or the voice. Fill a `SourceFrame` from the
current LFO / envelope / MIDI values (key = `(note-60)/64`, velocity
0..1, bend −1..1), call `evaluate()`, then add `pitchSemitones()` into
the pitch sum, `dest(kCutoff)` into the cutoff, `eqLowDb()` into the
partial EQ, `attackScale()` onto T1, and so on. Until `tone.h` grows
four destinations per slot, `setDest(s, 0, dst, sens)` with the
existing `mx_dst` / `mx_sens` is a drop-in for the one-dest matrix,
and the extra dests stay at 0.

## 8. `KeyVelFade`, `PhaseLock`, `PartialDelay`  (`key_vel_fade.h`)

Covers SPEC 5.1 (key / velocity ranges and fades) and SPEC 5.3
(phase-lock, partial delay), plus the review nice-to-haves.

```cpp
KeyVelFade r;
r.setKey(pp.klo, pp.khi, pp.kfade_lo, pp.kfade_hi);
r.setVel(pp.vlo, pp.vhi, pp.vfade_lo, pp.vfade_hi);
float g = r.gain(note, vel);     // 0 outside either range
```

Fades are **linear inward ramps**, the same shape as
`DrumKit::layerVelGain`. With a fade of 12 from key 48: gain is 0 at
48, 0.5 at 54, 1 at 60. A fade of 0 is a hard gate (edges fully on).
The per-note gain is the product of the key and velocity curves.

```cpp
PhaseLock lock;
lock.setEnabled(t.phase_lock);
lock.setResetOnNote(true);
lock.setResetPhase(0);
float ph[4] = { /* current free-running phases */ };
lock.noteOn(ph, 4, seed);
// locked + reset:      all four are 0 (or resetPhase)
// locked + free-run:   all four equal phases[0]
// unlocked + reset:    each resets to 0
// unlocked + free-run: phases are left alone
```

```cpp
PartialDelay dly;
dly.prepare(sr);
dly.set(PartialDelay::kHold, pp.delay_t, pp.delay_sync, bpm);
dly.noteOn();
// per sample:
if (dly.tick() && dly.sounding()) /* start the oscillators */;
dly.noteOff();
if (dly.enterDecay()) amp.release();   // KeyOffDecay
if (dly.heldThrough()) amp.release();  // Hold, key already up when the sound starts
```

**Modes:**

- **Normal** — silent until Delay after note-on; a note-off during the
  wait cancels the sound.
- **Hold** — like Normal, but a note-off during the wait does **not**
  cancel (guitar-noise / arpeggio-like stagger). `heldThrough()` is
  true if the key was already up when the sound started, so the
  envelope can go straight to release.
- **KeyOffNormal** — silent while held; Delay is measured from
  note-off, then the sound starts (a key-off sample).
- **KeyOffDecay** — sounds from note-on; after note-off, stays at
  sustain for Delay, then `enterDecay()` is true so the envelope can
  start T4.

Times 0..1023 use `envSec`. Tempo-sync uses note values **1/64T–2**
(15-entry table, 1/64 triplet through two whole notes). At 120 BPM a
quarter note is exactly 0.5 s (`PartialDelay::delaySecSync`). Timing
is within 0.2 % at 44.1 and 96 kHz (exact to the rounded sample).

### Wiring into `engine.h`

- At note-on, `if (r.gain(note, vel) <= 0) return;` (don’t start a
  silent partial), and use `g` as a per-note level.
- After `Osc::trigger`, `lock.noteOn` to write the four partial
  phases (or each `Osc`’s `phase`).
- A `PartialDelay` per partial: `noteOn` / `noteOff` from the voice,
  `tickN(period)` at control rate (or `tick()` per sample). Don’t
  render the osc while `!sounding()`. For KeyOffDecay, call
  `amp.release()` when `enterDecay()` goes true, not at raw note-off.

## 9. `JunctionVcf` — analogue-modelled lowpass  (`vcf_models.h`)

A **fourth** VCF model, distinct from `SlopeFilter`’s delayed-feedback
ladder (the review’s “one VCF model short”). Original name:
**Junction**. Four TPT one-pole stages with per-stage nonlinearity
and a zero-delay feedback (Newton) solve. Full uses a slightly
asymmetric saturator (even harmonics, a transistor / diode-junction
lean); Eco uses a cheap rational clip and one iteration.

```cpp
JunctionVcf f;
f.prepare(sr);
f.setQuality(heavy ? JunctionVcf::kEco : JunctionVcf::kFull);
f.set(cutoffHz, reso01, JunctionVcf::k24);   // also k12, k18
y = f.process(x);
```

- **Resonance 0** is unity at DC. **Resonance 1** self-oscillates at
  mid-range cutoffs (tail RMS stays up after an impulse, peak < 1.3
  in the tests). Resonance compensation (`comp = 0.92`) keeps the
  passband from collapsing.
- **Stable** at resonance 1 up to 0.48·sr at 44.1, 48 and 96 kHz,
  Full and Eco, 12/18/24 dB — every case finite, peak under 8.
- **Spectrum.** Driven near cutoff at high resonance, Junction’s 2nd
  harmonic sits about 25 dB above the symmetric ladder’s (which is
  essentially even-free). Impulse responses also differ around the
  resonance peak (ZDF + TPT vs delayed Euler).
- **CPU.** Junction Full is the heaviest module in this folder
  (~4.5× `SlopeFilter` Ladder 24 Full on this desktop, still about
  0.53 % RT). **Use Eco on heavy programs** and on unison-side
  voices; Eco is about a third of Full and about 2× the existing
  ladder Eco.

### Wiring into `engine.h`

Add `Junction` to the VCF type list (alongside Ladder, Cascade, Open).
In `updateCtrl`, when the type is Junction: `junc.set(cutoffHz(cut),
reso, pp.flt_slope)` and `junc.setQuality(eco ? kEco : kFull)`. In
the render, `junc.process(x)` is a drop-in for `Filt::process`. Keep
`SlopeFilter` for the TVF and for the existing ladder path — do not
replace those with Junction; the two are meant to sound different.

## 10. Pitch extras  (`pitch_extras.h`)

Covers SPEC 5.4: stretch tune, random pitch, stereo detune, soft
pedal (CC 67), and pitch-bend Catch / Last. All control-rate or
note-on, no allocation.

```cpp
float cents = stretchCents(note, t.stretch);   // curve 0 = off, 1–3

RandomPitch rp;
rp.setDepth(pp.rand_pit);          // 0..1200 cents
float rc = rp.noteOn(seed);        // uniform in ±depth, deterministic

float L, R;
stereoDetune(t.stereo_det, L, R);  // −cents/2, +cents/2, clamped ±50

SoftPedal soft;
soft.setSense(t.soft_sens);        // 0..100
soft.setCcInt(cc67);               // or setCc(0..1)
amp *= soft.levelGain();           // 1 .. 0.5 (−6 dB at max)
cut *= soft.brightness();          // 1 .. 0.65 at max

PitchBend bend;
bend.setMode(t.bend_mode);         // kNormal, kCatch, kLast, kCatchLast
bend.setRange(t.bend_up, t.bend_dn, t.fine_up, t.fine_dn);
bend.noteOn(voiceId);
bend.setWheel(wheel);              // −1..1
float semi = bend.semitones(voiceId);
```

**Stretch curves** are odd functions of `(note − 60)/48`:

| Curve | Formula (x = (note−60)/48) | C1 | C4 | C8 |
|------:|----------------------------|---:|---:|---:|
| 0 | 0 | 0 | 0 | 0 |
| 1 (mild) | 6x³ + 2x | −4.03 ¢ | 0 | +8 ¢ |
| 2 (medium) | 12x³ + 4x | −8.06 ¢ | 0 | +16 ¢ |
| 3 (strong) | 24x³ + 8x | −16.13 ¢ | 0 | +32 ¢ |

**Bend modes.** Normal: every voice follows the wheel. Catch: a new
note starts at centre and only follows once the wheel passes through
centre. Last: only the most recently `noteOn()`’d voice follows;
earlier voices freeze at the value they had when they lost “last”
status. CatchLast is both: the last voice also uses Catch. Range is
0–48 semitones up and down, plus 0–100 cents of fine. Up to 32 voice
slots, no allocation.

### Wiring into `engine.h`

- Add `stretchCents(note, t.stretch)` and `rp.noteOn(seed)` into the
  pitch sum in `updateCtrl` (with `stereoDetune` on the L/R paths, or
  as two unison-style offsets).
- `SoftPedal` lives on the engine, not the voice: `setCc` from CC 67,
  then every voice’s amp and cutoff read `levelGain()` and
  `brightness()`.
- Replace the raw `bend * t.bend_r` term with
  `bend.semitones(slot)`. Call `bend.noteOn(slot)` from `note_on` and
  `bend.setWheel` from the pitch-bend MIDI handler.

## 11. `LfoCore` — fade, offset, keyfollow, sync, trigger  (`lfo_core.h`)

Wraps `StepLfo` so the 16-step editor and the existing 37 curves stay in
one place, and adds the LFO features the engine was not calling.

| Method | Role |
|--------|------|
| `prepare(sr)` | Store the sample rate and reset fade state. |
| `setRate(r0123, sync, bpm=120)` | 0..1023 via `lfoHz`, including the tempo-sync note-division table. |
| `setRateHz(hz)` / `setBpm(bpm)` | Direct rate, or update BPM when sync is on. |
| `setKeyfollow(midiNote, kfM100)` | Rate keyfollow, −100..+100, relative to C4. +100 doubles the rate one octave above C4. |
| `setOffset(off)` | Added after fade. −100..100 or −1..1 (same rule as `StepLfo`). |
| `setFadeIn` / `setFadeOut` (0..1023 or `*Sec`) | Fade-in on `trigger()`, fade-out on `release()`. Fade-out of 0 leaves the LFO running at full gain. |
| `setTriggerMode(kFree / kKey / kRandom)` | `kKey` resets phase to 0, `kFree` leaves it running, `kRandom` sets phase from the trigger seed. Fade-in always restarts. |
| `setSteps` / `setStep` / `setLength` | Per-step editor data, values −1..1, curves 0..36. |
| `trigger(seed)` / `release()` | Note-on / note-off. |
| `tick()` / `tickN(n)` / `value()` / `fadeGain()` | Audio / control rate. |

### Wiring into `engine.h`

On each partial, replace the raw `lfoHz(pp.lfo2_rate, false, bpm)` call and
the unused `StepLfo` fade/offset with one `dsp::LfoCore` per LFO:

- `lfo.prepare(sr)` from `PartialVoice::prepare`.
- `lfo.setRate(pp.lfo_rate, pp.lfo_sync, bpm)` at control rate (this is
  also how LFO2 picks up tempo sync).
- `lfo.setKeyfollow(midi, pp.lfo_rate_kf)` when the note or KF changes.
- `lfo.setOffset(pp.lfo_offset)`, `lfo.setFadeIn(pp.lfo_fade_in)`,
  `lfo.setFadeOut(pp.lfo_fade_out)`.
- `lfo.setTriggerMode` from the patch's Key / Free / Random switch;
  `lfo.trigger(voiceSeed)` on note-on, `lfo.release()` on note-off.
- For a step LFO, copy the 16 editor values and curves with `setSteps`.
- Read `lfo.tickN(kCtrl)` (or `tick()` at audio rate) as the matrix source.

## 12. `FxmPcm` — FXM colours, stereo views, PCM-sync  (`fxm_pcm.h`)

A PCM oscillator that reads `SampleView` (same non-owning bank view as
`DrumKit`). FXM is a real colour, not a 1.5× sine wobble.

| Method | Role |
|--------|------|
| `setWaveL` / `setWaveR` | Non-owning views. An empty right view plays the left wave in both channels. `waveL()` / `waveR()` are for a stereo wave display. |
| `setPitchHz(hz)` / `setGain(g)` | Playback pitch. `hz <= 0` uses the wave's recorded root. |
| `setFxm(on, color, depth)` | Colour **1–4**, depth 0–16. Colour 1 is a mild 1.5× sine; 2 is brighter even harmonics; 3 is odd/square-like; 4 is inharmonic. |
| `noteOn()` | Reset position and FXM phase. |
| `syncReset()` | PCM-sync slave: snap position to the loop start (or 0) and clear the FXM phase. Call when the master oscillator wraps. |
| `tick(L, R)` | One sample, shared playback phase, independent L/R waves. Linear interpolation in Full, nearest in Eco. |

### Wiring into `engine.h`

Replace the `fxm_dep` sine at ~1.5× on the PCM rate with one `dsp::FxmPcm`
per PCM partial:

- `pcm.setWaveL(view)` from the bank; if the wave (or a paired slot) has
  a right channel, `setWaveR` as well. The bank can stay mono — the
  oscillator will copy L to R.
- `pcm.setPitchHz(hz)` from the same pitch path as the current PCM osc
  (coarse, fine, KF, pitch env).
- `pcm.setFxm(pp.fxm_on, pp.fxm_color /*1–4*/, pp.fxm_dep)`.
- `pcm.noteOn()` on note-on. If this partial is a structure-sync / PCM-sync
  slave, call `pcm.syncReset()` when the master wraps.
- `pcm.tick(L, R)` instead of the current mono `pcm_wave` reader.

## 13. `DrumVoice` and `KitComp`  (`drum_voice.h`, fields on `DrumKey`)

`DrumKey` grows optional per-key TVF, filter envelope, EQ, and time /
cutoff offsets. All default off, so a key that never sets them keeps the
original `DrumKit` path and the existing tests.

| Field | Role |
|-------|------|
| `fltType` | 0 = off, 1 = LPF, 2 = BPF, 3 = HPF (`SlopeFilter` mode). `fltSlope` 12/18/24, `fltTopo` SVF/ladder. |
| `cutoff` / `reso` | 0..1023. `fltDepth` (−63..+63) scales the filter envelope onto cutoff. |
| `fltT1–T4`, `fltL1–L3` | Filter envelope, same `Env4` mapping as amp. |
| `eqOn` plus `eqLo*` / `eqMid*` / `eqHi*` | Per-key `PartialEq`. |
| `atkOff`, `decOff`, `relOff` | −100..+100. Decay/release scale time by `2^(off/100)`. |
| `cutoffOff`, `resoOff` | −100..+100, applied at note-on. |

`DrumKit::process(..., writeMainForBussed=true)` gains a flag so bussed
voices can skip the main mix. `KitComp` holds six `LevelPress` instances
(`bus(0..5)`); `processBuses` compresses enabled buses in place,
`mixTo` sums every non-null bus into main. `DrumVoice` owns a `DrumKit`,
a `KitComp`, and internal bus buffers (up to 2048 frames, no allocation
in `process`). Voices with `compBus` 1–6 go through the comps and are
not written to main first, so they are not doubled.

### Wiring into `engine.h`

- Map the kit-editor TVF / env / EQ fields onto `DrumKey` when loading a
  kit. Leave them at default 0 / off for keys that do not use them.
- Prefer `dsp::DrumVoice` over a raw `DrumKit` when the six comps are
  in use: `voice.prepare(sr, maxBlock)`, `setBusEnabled(i, on)`, and
  `voice.bus(i).setParam(...)` for each compressor. `voice.process(L, R, n)`
  does the bus routing, compression, and mix.
- Or keep `DrumKit` and a standalone `KitComp`: call
  `kit.process(L, R, n, busL, busR, /*writeMainForBussed*/false)`, then
  `comps.processBuses` and `comps.mixTo`.
- Include path: `drum_voice.h` pulls `LevelPress` via `"../fx/level_press.h"`
  so a `-I dsp` compile still works.

## 14. `AmpSpace` and `HoldFlags`  (`amp_space.h`)

Control-rate / note-on only. `AmpSpace` picks a pan and a level bias;
`HoldFlags` is the damper / receive-flag state machine.

| `AmpSpace` | Role |
|------------|------|
| `setMode(kFixed / kRandom / kAlternate / kKeyfollow)` | Pan law. |
| `setPan(panM64)` | Base pan, −64..+63. |
| `setRandomDepth(0..100)` | Random mode: 100 can land anywhere from hard L to R. |
| `setKeyfollow(kfM100)` | +100 is hard-right two octaves above C4. |
| `setBias(levelM100, posM64)` | Level bias −100..+100 is ±12 dB; position is an extra pan shift. |
| `noteOn(midi, seed)` | Compute `pan()`, `gainL()`, `gainR()`, `biasGain()`. `apply(L, R)` multiplies a stereo frame. |

| `HoldFlags` | Role |
|-------------|------|
| `setRecvBend` / `setRecvExpr` / `setRecvHold` / `setRecvRedamper` | Receive flags, default on. |
| `setDamperFree(bool)` | This partial ignores the sustain pedal. |
| `noteOn()` / `noteOff()` / `setSustain(on)` | Gate and pedal. |
| `shouldRelease()` / `held()` / `redamperFired()` | Engine: release the envelope when `shouldRelease()`; on a rising pedal during release, `redamperFired()` means re-enter sustain (then `clearRedamperFired()`). |

### Wiring into `engine.h`

- On note-on, `ampSpace.setMode` / `setPan` / `setRandomDepth` /
  `setKeyfollow` / `setBias` from the tone, then `noteOn(midi, voiceSeed)`
  and use `gainL()` / `gainR()` in place of the current equal-power pan
  (those getters already include the bias).
- Keep one `HoldFlags` per partial. Set the four receive flags and
  damper-free from the tone. On CC64, if `recvHold()`, `setSustain(pedal)`.
  On note-off, call `noteOff()` and only `env.release()` when
  `shouldRelease()`. When the pedal lifts, release if `shouldRelease()`.
  If `redamperFired()`, pull the envelope back into sustain. Skip pitch
  bend or expression on this partial when the matching receive flag is off.

## CPU (desktop x86_64, 44.1 kHz, 128-sample block, per voice)

Median of 40 batches from `./tests/build.sh` on this computer, 13 November
2026. They are **not** MPC numbers; ARM will be several times slower.
The real-time budget for one block is 128/44100 ≈ 2902 µs. Numbers
move a little from run to run; the ratios are stable.

| Module | µs/block | % RT | vs single PolyBLEP saw |
|--------|---------:|-----:|-----------------------:|
| Env4 | 0.054 | 0.0018 % | — |
| SlopeFilter SVF 18 Full | 1.119 | 0.0385 % | — |
| SlopeFilter Ladder 24 Full | 3.413 | 0.1176 % | — |
| SlopeFilter Ladder 24 Eco | 2.418 | 0.0833 % | — |
| Single PolyBLEP saw (baseline) | 0.445 | 0.0153 % | 1.00× |
| MultiSaw 3 Full | 1.052 | 0.0362 % | 2.37× |
| MultiSaw 7 Full | 1.907 | 0.0657 % | **4.29×** |
| MultiSaw 9 Full | 2.307 | 0.0795 % | 5.18× |
| MultiSaw 3 Eco | 0.868 | 0.0299 % | 1.95× |
| MultiSaw 7 Eco | 1.204 | 0.0415 % | 2.71× |
| MultiSaw 9 Eco | 1.498 | 0.0516 % | 3.37× |
| MultiSaw 7 Full Tri 2 | 6.091 | 0.2099 % | 13.7× |
| MultiSaw 7 Eco Tri 2 | 1.814 | 0.0625 % | 4.08× |
| MultiSaw 7 Full Sine 2 | 5.390 | 0.1857 % | 12.1× |
| MultiSaw 7 Eco Sine 2 | 5.383 | 0.1855 % | 12.1× |
| StepLfo | 0.977 | 0.0337 % | — |
| ChaosGen | 0.478 | 0.0165 % | — |
| DrumKit 1 layer Full | 0.813 | 0.0280 % | — |
| DrumKit 4 layer Full | 2.043 | 0.0704 % | — |
| DrumKit 1 layer Eco | 0.750 | 0.0258 % | — |
| DrumKit 4 layer Eco | 1.792 | 0.0617 % | — |
| PartialEq 3-band | 0.892 | 0.0307 % | — |
| PartialEq bypass | 0.221 | 0.0076 % | — |
| ModMatrix eval ×8 | 0.103 | 0.0035 % | — |
| KeyVelFade gain ×128 | 0.402 | 0.0138 % | — |
| PartialDelay tick ×128 | 0.033 | 0.0011 % | — |
| PhaseLock noteOn ×128 | 0.295 | 0.0101 % | — |
| JunctionVcf 24 Full | 15.399 | 0.5305 % | — |
| JunctionVcf 24 Eco | 5.183 | 0.1786 % | — |
| RandomPitch noteOn ×128 | 0.132 | 0.0046 % | — |
| stretchCents ×128 | 0.105 | 0.0036 % | — |
| SoftPedal setCc ×128 | 0.106 | 0.0036 % | — |
| PitchBend setWheel ×128 | 1.255 | 0.0433 % | — |
| LfoCore tick ×128 | 1.074 | 0.0370 % | — |
| FxmPcm colour 1 tick ×128 | 3.141 | 0.1082 % | — |
| FxmPcm colour 4 tick ×128 | 4.321 | 0.1489 % | — |
| DrumVoice 1 layer filter+EQ | 5.898 | 0.2032 % | — |
| DrumVoice 1 layer + KitComp | 9.277 | 0.3196 % | — |
| AmpSpace noteOn ×128 | 1.780 | 0.0613 % | — |
| HoldFlags note/CC ×128 | < 0.01 | < 0.0001 % | — |

LfoCore is in the same class as `StepLfo` (about 1.1 µs, 0.04 % RT). FxmPcm
with FXM colour 1 is about 3.1 µs (0.11 % RT); colour 4 is heavier
(inharmonic terms, 4.3 µs, 0.15 % RT). A one-layer DrumVoice with the
per-key filter and EQ on is about 5.9 µs (0.20 % RT), roughly 4–5× a
plain one-layer DrumKit; adding one Level Press bus takes it to about
9.3 µs (0.32 % RT) after the coefficient-hoist pass — still well under
half a percent. AmpSpace is note-on only (~1.8 µs for 128 calls).
HoldFlags is a tiny state machine; the bench is in the noise.

MultiSaw 7 Full is about **4.3×** a single PolyBLEP saw — in family
with 7 oscillators, not a new class of cost. Eco is cheaper (2.9× at
7 saws). Tri 2 / Sine 2 Full at 7 voices is heavier (integrators /
extra sines, around 12–14×, still under 0.22 % RT on this desktop).
Tri 2 Eco (naive fold) drops to about 4×. Sine 2 Eco is the same cost as
Full: both already use a cheap Bhaskara sine, so Eco has nothing extra
to skip. `tick()` is specialized per wave (and Full/Eco); nyquist flags
and 2× phase increments are computed in `recomputeDt()`, and `sin01Wrapped`
avoids a redundant `floor` after phase has already been wrapped. An
isolated median-of-40 bench of the same settings against the previous
`tick()` was bit-identical; Sine 2 Full dropped from about 7.2 µs to
about 5.4 µs, Saw Full from 2.4 µs to 2.0 µs, Tri 3 Full from 8.1 µs
to 7.6 µs. Tri 2 Full was within run-to-run noise (about 6.5 µs either
side). DrumKit 4-layer Full is about 2.5× one layer; Eco
(nearest-neighbour) is a modest saving.

If a voice is already in Eco mode in the engine (`uni > 0`), pass
`setQuality(kEco)` on MultiSaw, SlopeFilter (ladder), DrumKit and
JunctionVcf.

Junction Full is the heaviest module here (~4.5× SlopeFilter Ladder
24 Full at mid resonance, about 0.53 % RT on this desktop). The second
Newton iteration is skipped when resonance is 0 (it was a no-op); on
this computer that path dropped from about 19.4 µs to about 10.1 µs
per 128-sample block and is bit-identical to the old output (old/new
RMS is −200 dB across reso 0 / 0.5 / 0.95 and 100 Hz / 1 kHz / 8 kHz,
at 44.1 and 96 kHz). Mid and high resonance stay on two iterations, at
the same cost as before. A single iteration, or a cheaper tanh, missed
the −60 dB old/new bar at mid/high resonance — the four-stage ZDF
behaves like a high-Q oscillator, so tiny per-sample errors accumulate.
Eco is unchanged, about a third of Full (0.18 % RT, ~2× the existing
ladder Eco). Use Eco on Junction for heavy programs and unison-side
voices. PartialEq is
cheap enough for every partial (0.03 % RT); its bypass path is
cheaper still. The matrix, fades, delay, stretch, random pitch and
soft pedal are control-rate or note-on and sit well under 0.02 % RT.

## What this folder does not do

It does not edit `/workspace/purezen-mpc`. Structure (ring / X-mod
pairing itself — the matrix can *modulate* structure depth),
program-change handling, the bank-load flag, and the final soft-clip
NaN path stay with Grok Bot's engine. These modules are the drop-in
parts for the envelope, the 18 dB / ladder filter, the multi-saw, the
step / chaos LFO, a drum-kit voice layer (plus per-key TVF / EQ and
six kit comps), the per-partial EQ, the modulation matrix, key /
velocity fades, phase-lock and partial delay, the Junction VCF, the
pitch extras (stretch, random pitch, stereo detune, soft pedal, bend
Catch / Last), LFO fade / offset / keyfollow / trigger, FXM PCM
colours with stereo wave views and a PCM-sync slave, and AmpSpace /
HoldFlags (random, alternate and keyfollow pan, bias, damper-free,
redamper, and receive flags).
