# Pure Zen FX

Header-only C++17 effects library for **Pure Zen by AC3 Technologies**,
an MPC Plugin SDK instrument. Original algorithms and original names —
not affiliated with Roland, BOSS, or any other manufacturer.

Include a single umbrella header:

```cpp
#include "purezen_fx.h"

purezen::fx::BloomChamber rev;
rev.prepare(sampleRate, maxBlock);   // allocates delay memory, sized for 192 kHz
rev.setParam(BloomChamber::kMix, 0.3f);
rev.process(left, right, n);         // in place, no allocation / locks / I/O
```

Every effect is a struct with the same interface:

| Method | Role |
|--------|------|
| `void prepare(double sampleRate, int maxBlock)` | Allocate and set the sample rate. Call from the plugin's `prepare()`, never from `process()`. Safe to call again. |
| `void reset()` | Clear audio state and snap parameter smoothers. |
| `void setParam(int id, float value)` | `value` is normalised 0..1 and clamped. Continuous parameters are one-pole smoothed (~15–25 ms) to avoid zipper noise. Discrete parameters (mode, stages, type) snap from the raw target. |
| `void process(float* L, float* R, int n)` | In-place stereo. No allocation, locks, or I/O. Denormals are flushed (FTZ/DAZ plus feedback-path kills). `n` may be any size (including 0); if you passed `maxBlock` to `prepare`, you may use blocks up to that. |

Static metadata (no instance needed):

```cpp
Fx::name();                 // "Bloom Chamber"
Fx::numParams();            // 10
Fx::paramName(id);
Fx::paramDefault(id);       // normalised 0..1
Fx::paramTable();           // names, defaults, ranges, units, discrete choices
Fx::formatDisplay(id, norm, char* out, int maxLen);  // "2.24 s", "+0.0dB", "Plate", …
```

`formatDisplay` writes a short string (typically 8 characters or fewer) and
returns the `snprintf` length. Pass a buffer of at least 16 bytes.

The library is self-contained: it does **not** depend on the MPC SDK. Grok Bot
can drop `fx/` into `/workspace/purezen-mpc` and include it from the plugin.

## Effects

| Effect | Params | What it is |
|--------|-------:|------------|
| **Phase Lattice** | 8 | Multi-stage allpass phaser (4/6/8/12 stages), stereo LFO spread |
| **Comb Sweep** | 8 | Modulated short-delay flanger, bipolar feedback, optional through-zero |
| **Twin Rotor** | 8 | Horn + drum rotary cabinet (Doppler, amplitude, inertia, LR4 crossover) |
| **Edge Drive** | 8 | Overdrive / distortion: Warm, Tube, Clip, Fold |
| **Level Press** | 8 | Stereo-linked compressor / limiter, 1 ms lookahead, Peak or RMS |
| **Tone Bands** | 11 | Four-band parametric EQ (low shelf, two peaks, high shelf) + output |
| **Trem Pan** | 7 | Tremolo, auto-pan, or circular motion; five LFO shapes |
| **Carrier Ring** | 7 | Ring modulator, envelope-follow, stereo width |
| **Quant Crush** | 7 | Bit-depth and sample-rate reduction, dither, hold or lerp |
| **Bloom Chamber** | 10 | Plate (Dattorro-style tank) and Hall (8-line Hadamard FDN) reverb |
| **Wah Sweep** | 8 | Resonant bandpass sweep: LFO, envelope follower, or manual |
| **Slice Gate** | 8 | Tempo-syncable amplitude slicer, duty / attack / pattern |
| **Tape Echo** | 8 | Multi-head tape delay, wow / flutter, tone, optional ping-pong |
| **Pitch Shift** | 7 | Two-grain (optional third) delay shifter, fine tune, recirculation |
| **Gate Bloom** | 8 | Gated reverb bloom (Gate / Bloom / Spray), threshold and hold |

The core engine already covers a simple chorus / delay / reverb. This set is
the “beyond basic” MFX and system-effect palette, including a tape echo and
a gated bloom that sit alongside Bloom Chamber.

## Parameter tables

All values in `setParam` are **0..1**. The “Display” column is what
`formatDisplay` produces at 0 / the default / 1.

### Phase Lattice  (8 parameters)

| Id | Name | Default (norm) | Display at 0 / default / 1 |
|---:|------|---------------:|----------------------------|
| 0 | Rate | 0.350 | `0.05 Hz` / **`0.34 Hz`** / `12.0 Hz` |
| 1 | Depth | 0.700 | `0%` / **`70%`** / `100%` |
| 2 | Center | 0.400 | `200 Hz` / **`663 Hz`** / `4000 Hz` |
| 3 | Feedback | 0.420 | `0%` / **`40%`** / `95%` |
| 4 | Stages | 0.550 | `4` / **`8`** / `12` |
| 5 | Spread | 0.500 | `0.0 deg` / **`90.0 deg`** / `180.0 deg` |
| 6 | Color | 0.450 | `0%` / **`45%`** / `100%` |
| 7 | Mix | 0.500 | `0%` / **`50%`** / `100%` |

### Comb Sweep  (8 parameters)

| Id | Name | Default (norm) | Display at 0 / default / 1 |
|---:|------|---------------:|----------------------------|
| 0 | Rate | 0.320 | `0.05 Hz` / **`0.27 Hz`** / `10.0 Hz` |
| 1 | Depth | 0.550 | `0%` / **`55%`** / `100%` |
| 2 | Manual | 0.590 | `0.2 ms` / **`2.0 ms`** / `10 ms` |
| 3 | Feedback | 0.680 | `-95%` / **`34%`** / `95%` |
| 4 | Spread | 0.500 | `0.0 deg` / **`90.0 deg`** / `180.0 deg` |
| 5 | ThruZero | 0.000 | `0%` / **`0%`** / `100%` |
| 6 | Tone | 0.350 | `0%` / **`35%`** / `100%` |
| 7 | Mix | 0.500 | `0%` / **`50%`** / `100%` |

Feedback is bipolar (negative around the lower half of the knob). ThruZero
delays the dry path so the wet delay can cross it.

### Twin Rotor  (8 parameters)

| Id | Name | Default (norm) | Display at 0 / default / 1 |
|---:|------|---------------:|----------------------------|
| 0 | Speed | 0.000 | `Slow` / **`Slow`** / `Fast` |
| 1 | Ramp | 0.450 | `0.20 s` / **`0.85 s`** / `5.00 s` |
| 2 | Balance | 0.550 | `0%` / **`55%`** / `100%` |
| 3 | Drive | 0.180 | `0%` / **`18%`** / `100%` |
| 4 | Width | 0.700 | `0%` / **`70%`** / `100%` |
| 5 | Distance | 0.500 | `0%` / **`50%`** / `100%` |
| 6 | Crossover | 0.602 | `200 Hz` / **`800 Hz`** / `2000 Hz` |
| 7 | Mix | 1.000 | `0%` / **`100%`** / `100%` |

Speed is continuous (Slow ≈ 0.8 Hz horn / 0.67 Hz drum, Fast ≈ 6.7 / 5.5 Hz)
with inertia. The horn ramps faster than the drum. Mid-knob positions show the
horn rate in Hz.

### Edge Drive  (8 parameters)

| Id | Name | Default (norm) | Display at 0 / default / 1 |
|---:|------|---------------:|----------------------------|
| 0 | Drive | 0.400 | `+0.0dB` / **`+19.2dB`** / `+48.0dB` |
| 1 | Tone | 0.650 | `400 Hz` / **`4034 Hz`** / `14000 Hz` |
| 2 | Mode | 0.120 | `Warm` / **`Warm`** / `Fold` |
| 3 | Tight | 0.250 | `20.0 Hz` / **`44.7 Hz`** / `500 Hz` |
| 4 | Presence | 0.250 | `0%` / **`25%`** / `100%` |
| 5 | Output | 0.667 | `-24.0dB` / **`+0.0dB`** / `+12.0dB` |
| 6 | Mix | 1.000 | `0%` / **`100%`** / `100%` |
| 7 | Bias | 0.000 | `0%` / **`0%`** / `100%` |

Modes: **Warm** (tanh), **Tube** (asymmetric), **Clip** (cubic soft clip),
**Fold** (bounded wavefolder). A DC blocker sits after the shaper.

### Level Press  (8 parameters)

| Id | Name | Default (norm) | Display at 0 / default / 1 |
|---:|------|---------------:|----------------------------|
| 0 | Threshold | 0.700 | `-60.0dB` / **`-18.0dB`** / `+0.0dB` |
| 1 | Ratio | 0.500 | `1.0:1` / **`4.5:1`** / `Lim` |
| 2 | Attack | 0.667 | `0.1 ms` / **`10 ms`** / `100 ms` |
| 3 | Release | 0.451 | `10 ms` / **`80 ms`** / `1000 ms` |
| 4 | Knee | 0.200 | `+0.0dB` / **`+6.0dB`** / `+30.0dB` |
| 5 | Gain | 0.333 | `-12.0dB` / **`+0.0dB`** / `+24.0dB` |
| 6 | Detect | 0.000 | `Peak` / **`Peak`** / `RMS` |
| 7 | Mix | 1.000 | `0%` / **`100%`** / `100%` |

Stereo-linked. Ratio at 1.0 is a limiter (`Lim`, infinite ratio, very fast
attack). A fixed **1 ms lookahead** delays the wet path; the dry side of Mix
is delayed by the same amount so they stay aligned. This adds 1 ms of latency.

### Tone Bands  (11 parameters)

| Id | Name | Default (norm) | Display at 0 / default / 1 |
|---:|------|---------------:|----------------------------|
| 0 | Lo Freq | 0.400 | `20.0 Hz` / **`72.5 Hz`** / `500 Hz` |
| 1 | Lo Gain | 0.500 | `-24.0dB` / **`+0.0dB`** / `+24.0dB` |
| 2 | Mid1 Freq | 0.400 | `100 Hz` / **`437 Hz`** / `4000 Hz` |
| 3 | Mid1 Gain | 0.500 | `-24.0dB` / **`+0.0dB`** / `+24.0dB` |
| 4 | Mid1 Q | 0.200 | `0.50` / **`1.00`** / `16.00` |
| 5 | Mid2 Freq | 0.450 | `500 Hz` / **`1741 Hz`** / `8000 Hz` |
| 6 | Mid2 Gain | 0.500 | `-24.0dB` / **`+0.0dB`** / `+24.0dB` |
| 7 | Mid2 Q | 0.200 | `0.50` / **`1.00`** / `16.00` |
| 8 | Hi Freq | 0.550 | `2000 Hz` / **`6277 Hz`** / `16000 Hz` |
| 9 | Hi Gain | 0.500 | `-24.0dB` / **`+0.0dB`** / `+24.0dB` |
| 10 | Output | 0.500 | `-24.0dB` / **`+0.0dB`** / `+24.0dB` |

RBJ cookbook biquads (low shelf, two peaks, high shelf). Coefficients rebuild
every 32 samples while parameters are moving.

### Trem Pan  (7 parameters)

| Id | Name | Default (norm) | Display at 0 / default / 1 |
|---:|------|---------------:|----------------------------|
| 0 | Mode | 0.000 | `Tremolo` / **`Tremolo`** / `Circle` |
| 1 | Rate | 0.700 | `0.10 Hz` / **`4.08 Hz`** / `20.0 Hz` |
| 2 | Depth | 0.500 | `0%` / **`50%`** / `100%` |
| 3 | Shape | 0.000 | `Sine` / **`Sine`** / `Trap` |
| 4 | Symmetry | 0.500 | `0%` / **`50%`** / `100%` |
| 5 | Phase | 0.000 | `0.0 deg` / **`0.0 deg`** / `360.0 deg` |
| 6 | Mix | 1.000 | `0%` / **`100%`** / `100%` |

Modes: **Tremolo** (same-gain AM), **Auto-Pan** (equal-power opposite channels),
**Circle** (quadrature pan + a little radius motion). Shapes: Sine, Tri, Square,
Ramp, Trap.

### Carrier Ring  (7 parameters)

| Id | Name | Default (norm) | Display at 0 / default / 1 |
|---:|------|---------------:|----------------------------|
| 0 | Freq | 0.677 | `1.00 Hz` / **`439 Hz`** / `8000 Hz` |
| 1 | Fine | 0.500 | `-100ct` / **`+0ct`** / `+100ct` |
| 2 | Amount | 0.500 | `0%` / **`50%`** / `100%` |
| 3 | Wave | 0.000 | `Sine` / **`Sine`** / `Saw` |
| 4 | Tone | 0.800 | `200 Hz` / **`6660 Hz`** / `16000 Hz` |
| 5 | Follow | 0.000 | `0%` / **`0%`** / `100%` |
| 6 | Width | 0.000 | `0%` / **`0%`** / `100%` |

Follow lets the input envelope push the carrier up to +2 octaves. Width
detunes the right-channel carrier slightly.

### Quant Crush  (7 parameters)

| Id | Name | Default (norm) | Display at 0 / default / 1 |
|---:|------|---------------:|----------------------------|
| 0 | Bits | 0.570 | `2.0 bit` / **`10.0 bit`** / `16.0 bit` |
| 1 | Rate | 1.000 | `200 Hz` / **`Full`** / `Full` |
| 2 | Mix | 1.000 | `0%` / **`100%`** / `100%` |
| 3 | Filter | 0.500 | `0%` / **`50%`** / `100%` |
| 4 | Drive | 0.000 | `+0.0dB` / **`+0.0dB`** / `+24.0dB` |
| 5 | Dither | 0.000 | `0%` / **`0%`** / `100%` |
| 6 | Mode | 0.000 | `Hold` / **`Hold`** / `Lerp` |

Rate at 1.0 is the **native sample rate** (no decimation), displayed as `Full`.
Filter is a pre/post anti-alias blend. Mode **Hold** is classic sample-and-hold;
**Lerp** interpolates between held samples.

### Bloom Chamber  (10 parameters)

| Id | Name | Default (norm) | Display at 0 / default / 1 |
|---:|------|---------------:|----------------------------|
| 0 | Type | 0.000 | `Plate` / **`Plate`** / `Hall` |
| 1 | Time | 0.590 | `0.20 s` / **`2.24 s`** / `12.00 s` |
| 2 | Predelay | 0.100 | `0.0 ms` / **`20 ms`** / `200 ms` |
| 3 | Damp | 0.400 | `0%` / **`40%`** / `100%` |
| 4 | Low Damp | 0.200 | `0%` / **`20%`** / `100%` |
| 5 | Size | 0.500 | `0%` / **`50%`** / `100%` |
| 6 | Diffuse | 0.800 | `0%` / **`80%`** / `100%` |
| 7 | Spread | 0.800 | `0%` / **`80%`** / `100%` |
| 8 | Tone | 0.500 | `-100` / **`+0`** / `+100` |
| 9 | Mix | 0.300 | `0%` / **`30%`** / `100%` |

**Plate** is a Dattorro-style stereo tank (JAES 1997 topology, delay lengths
scaled to the current rate; the user-facing name is “Plate”). **Hall** is an
8-line Householder / Hadamard FDN with early reflections. Time is RT60 in
seconds. Size scales the delay network (0.45×–2.0×). Both algorithms are
allocated in `prepare()`; Type only switches the process path.

### Wah Sweep  (8 parameters)

| Id | Name | Default (norm) | Display at 0 / default / 1 |
|---:|------|---------------:|----------------------------|
| 0 | Mode | 0.000 | `LFO` / **`LFO`** / `Manual` |
| 1 | Rate | 0.550 | `0.05 Hz` / **~1.0 Hz** / `12.0 Hz` |
| 2 | Depth | 0.700 | `0%` / **`70%`** / `100%` |
| 3 | Center | 0.450 | `200 Hz` / **~630 Hz** / `2000 Hz` |
| 4 | Resonance | 0.550 | `0%` / **`55%`** / `100%` |
| 5 | Sweep | 0.600 | `6.0 st` / **`24.0 st`** / `36.0 st` |
| 6 | Drive | 0.150 | `0%` / **`15%`** / `100%` |
| 7 | Mix | 1.000 | `0%` / **`100%`** / `100%` |

Mode is LFO, Env (envelope follower; Rate sets follow speed), or Manual.
The wet path is softly clipped so a resonant sweep stays bounded.

### Slice Gate  (8 parameters)

| Id | Name | Default (norm) | Display at 0 / default / 1 |
|---:|------|---------------:|----------------------------|
| 0 | Sync | 0.000 | `Free` / **`Free`** / `Sync` |
| 1 | Rate | 0.550 | `0.25 Hz` / **~2.0 Hz** / `16.0 Hz` (or a note division when Sync is on) |
| 2 | Duty | 0.600 | `5%` / **`62%`** / `95%` |
| 3 | Attack | 0.250 | `0.20 ms` / **~1.4 ms** / `40.0 ms` |
| 4 | Release | 0.300 | `0.20 ms` / **~2.5 ms** / `80.0 ms` |
| 5 | Pattern | 0.000 | `All` / **`All`** / `Accent` |
| 6 | Shape | 0.000 | `Smooth` / **`Smooth`** / `Ramp` |
| 7 | Mix | 1.000 | `0%` / **`100%`** / `100%` |

Call `setBpm(bpm)` from the engine when Sync is on. Patterns: All, Offbeat,
16th, Accent. Shapes: Smooth, Tight, Ramp.

### Tape Echo  (8 parameters)

| Id | Name | Default (norm) | Display at 0 / default / 1 |
|---:|------|---------------:|----------------------------|
| 0 | Time | 0.450 | `8.0 ms` / **~80 ms** / `800 ms` |
| 1 | Feedback | 0.400 | `0%` / **`38%`** / `95%` |
| 2 | Wow | 0.200 | `0%` / **`20%`** / `100%` |
| 3 | Flutter | 0.150 | `0%` / **`15%`** / `100%` |
| 4 | Tone | 0.550 | `0%` / **`55%`** / `100%` |
| 5 | Mode | 0.000 | `Mono` / **`Mono`** / `Ping-Pong` |
| 6 | Drive | 0.150 | `0%` / **`15%`** / `100%` |
| 7 | Mix | 0.400 | `0%` / **`40%`** / `100%` |

A short slap head (≤ 80 ms) sits in front of the main Time head. Feedback
is taken from the main head only. Wow is a slow pitch wander, flutter a
faster one; Tone is a lowpass on the feedback path.

### Pitch Shift  (7 parameters)

| Id | Name | Default (norm) | Display at 0 / default / 1 |
|---:|------|---------------:|----------------------------|
| 0 | Semitone | 0.500 | `-12 st` / **`0.0 st`** / `+12 st` |
| 1 | Fine | 0.500 | `-100 ct` / **`0 ct`** / `+100 ct` |
| 2 | Grain | 0.450 | `20.0 ms` / **`47.0 ms`** / `80.0 ms` |
| 3 | Feedback | 0.000 | `0%` / **`0%`** / `80%` |
| 4 | Mode | 0.000 | `Tight` / **`Tight`** / `Smooth` |
| 5 | Width | 0.300 | `0%` / **`30%`** / `100%` |
| 6 | Mix | 1.000 | `0%` / **`100%`** / `100%` |

Two Hann grains, 180° apart; Smooth adds a third at 90°. Width offsets the
right-channel grain delay. Feedback is capped at 80%.

### Gate Bloom  (8 parameters)

| Id | Name | Default (norm) | Display at 0 / default / 1 |
|---:|------|---------------:|----------------------------|
| 0 | Type | 0.000 | `Gate` / **`Gate`** / `Spray` |
| 1 | Time | 0.400 | `0.08 s` / **~0.35 s** / `1.80 s` |
| 2 | Predelay | 0.100 | `0.0 ms` / **`8.0 ms`** / `80.0 ms` |
| 3 | Threshold | 0.350 | `-60 dB` / **`-39 dB`** / `0 dB` |
| 4 | Hold | 0.400 | `10.0 ms` / **~50 ms** / `400 ms` |
| 5 | Size | 0.500 | `0%` / **`50%`** / `100%` |
| 6 | Tone | 0.550 | `0%` / **`55%`** / `100%` |
| 7 | Mix | 0.350 | `0%` / **`35%`** / `100%` |

A 4-line FDN. The output is opened when the input crosses Threshold, held,
then shut (classic gated reverb). Bloom / Spray use a softer gate and a
slightly nonlinear injection.

### Wiring into `engine.h`

Append the five new `EffectId` values (they were added at the end, before
`kCount`, so existing saved IDs stay valid). Slot processing is unchanged:
`prepare(sr, maxBlock)`, `setParam`, `process`. For Slice Gate, also call
`setBpm(bpm)` when the host tempo is known and Sync is on. Factory presets
live in `presets.h` (`applyPreset`); there are three new ones per effect.


## Rules and constraints

- **Audio thread:** `process()` never allocates, locks, or does I/O. Delay
  buffers are `std::vector` members filled in `prepare()`, always sized for a
  design rate of **192 kHz** so a later rate change within 8–192 kHz does not
  need a bigger buffer.
- **Denormals:** `detail::NoDenormalsScope` enables FTZ/DAZ on x86 (MXCSR) and
  FZ on AArch64 / ARM-NEON for the duration of `process()`. Feedback paths
  also call `flushDenorm()`.
- **Stability:** Feedback is capped below 1 (typically 0.95). Filter cutoffs
  are clamped below Nyquist. Output of Bloom Chamber has a gentle soft-clip
  safety. The offline harness checks finite output, bounded peaks, decaying
  tails, and no denormal tax at 44.1 kHz and 96 kHz.
- **Smoothing:** Continuous parameters glide; discrete ones (Mode, Stages,
  Type, Detect, Wave, Shape) use the unsmoothed target so a mode change is
  immediate.
- **Threading:** `setParam` is not internally synchronized. Call it from the
  same thread as `process()`, or publish the float yourself.
- **Mix:** Equal-power dry/wet on every effect except Level Press, which uses
  linear parallel mix (standard for compression) with lookahead-aligned dry.
- **Tempo sync.** Most effects have no tempo sync; the host can map a
  tempo-synced 0..1 value onto Rate if it wants to. Slice Gate is the
  exception: `setBpm(bpm)` plus the Sync parameter uses an internal
  note-division table (default 120 BPM). The harness does not call `setBpm`.
- **C++17**, header-only, `-Wall -Wextra -O2` clean on x86_64, AArch64, and
  armv7 (hard-float).

## Building the tests

```bash
cd tests
./build.sh            # builds and runs; default CXX is `zig c++`
./build.sh compile-arm64
./build.sh compile-arm32
# or, if you have GNU make:
make
make CXX=g++
make compile-arm64 compile-arm32
```

The harness renders an impulse and a 440 Hz sine through every effect at
44.1 kHz and 96 kHz, plus a parameter sweep, 20 randomised settings (seed
`0xC0FFEE`), extreme corners, odd block sizes, a display/API check, a
denormal-timing comparison, and CPU per 128-sample block (µs and % of real
time). Every test must pass.


## CPU (desktop x86_64, 44.1 kHz, 128-sample block, defaults)

Isolated median of 40 runs of 512 blocks, same harness before and after
the coefficient-hoist pass (13 November 2026). These are **not** MPC
numbers. When parameters have settled, expensive `physicalValue` /
`pow` / `exp` / equal-power mappings run once per block instead of
every sample. Audio-rate LFOs, wow/flutter delay modulation, and
signal-dependent gain computers still run every sample. Output is
bit-identical to the previous process, or at worst about −96 dB
relative (Twin Rotor's hoisted `1/fastTanh` and one Carrier Ring
follow setting that splits a `pow`). Junction is unchanged. Old
implementations used for the check live under `tests/ref/`;
`tests/opt_test` compares them at 44.1 and 96 kHz.

| Effect | before µs | after µs | % RT after |
|--------|----------:|---------:|-----------:|
| Gate Bloom | 13.902 | 6.990 | 0.241 % |
| Tape Echo | 10.322 | 7.038 | 0.242 % |
| Level Press | 7.453 | 3.933 | 0.136 % |
| Bloom Chamber (Plate) | 25.838 | 13.952 | 0.481 % |
| Pitch Shift | 7.796 | 5.813 | 0.200 % |
| Twin Rotor | 15.491 | 9.950 | 0.343 % |
| Phase Lattice | 12.577 | 10.279 | 0.354 % |
| Wah Sweep | 6.690 | 4.986 | 0.172 % |
| Slice Gate | 5.943 | 3.592 | 0.124 % |
| Edge Drive | 8.135 | 3.727 | 0.128 % |
| Comb Sweep | 7.094 | 5.174 | 0.178 % |
| Carrier Ring | 5.917 | 3.126 | 0.108 % |
| Quant Crush | 4.993 | 4.720 | 0.163 % |

`Smoother::isSmoothing()` plus `tickSmoothers` is the shared hook. Mix
uses precomputed equal-power gains (`mixEqualPowerGains`). Bloom Chamber
also caches tank geometry, decay gains, and output taps while Time /
Size / Diffuse are settled.

## File map

```
fx/purezen_fx.h          umbrella
fx/detail/dsp.h          shared primitives (smoother, delay, biquad, LFO, FTZ)
fx/phase_lattice.h
fx/comb_sweep.h
fx/twin_rotor.h
fx/edge_drive.h
fx/level_press.h
fx/tone_bands.h
fx/trem_pan.h
fx/carrier_ring.h
fx/quant_crush.h
fx/bloom_chamber.h
fx/wah_sweep.h
fx/slice_gate.h
fx/tape_echo.h
fx/pitch_shift.h
fx/gate_bloom.h
fx/README.md             this file
tests/opt_test.cpp       old vs new output, −60 dB bar
tests/ref/               test-only copies of the previous process
```

SPDX-License-Identifier: MIT

## Factory presets

`presets.h` holds 69 original presets for the two effect slots
(`kFxPresets`, `kNumFxPresets`). Each one has a name, a category (Modulation,
Organ, Drive, Dynamics, EQ, Motion, Lo-Fi, Reverb, Echo), an `EffectId`, and
normalised values in the effect's parameter order. `applyPreset(fx, preset)`
only calls `setParam`. `tests/presets_test.cpp` renders every preset at
44.1 and 96 kHz and checks for finite output, peaks under 4.0, a tail that
decays below -60 dB, and that there's signal.
