# Xen Plus Effects Guide

**by AC3 Technologies**

A companion to the [Xen Plus user manual](MANUAL.md). This guide covers the fifteen multi-effect (MFX) types used by the two MFX slots, and the 69 original factory effect presets.

**Version 0.9.6** (this guide)

The effects library (purezen-engine `fx/`, commit `f7f2fa5`, an MFX level pass on `1d9b1ac` / `2b329b4`) has **fifteen** MFX types and **69** factory presets (the original 54, plus 15 in pack 3). All fifteen types and all 69 presets are processed by the v0.9.6 plugin. A hard −0.3 dBFS (0.966) safety ceiling sits on the comb, phaser, drive, wah, Bloom Chamber and Tone Bands outputs. Eight hot factory presets are trimmed (see the catalogue below); factory programs that use them sound a little quieter or cleaner, which is intended. Output and Drive figures in this guide were recomputed in v0.9.6 from each effect’s own `formatDisplay` (the same formatter the plugin uses). Edge Drive Output is a linear map from 0–1 onto −24…+12 dB, so Broken Radio’s Output of 0.61 displays as **−2.0dB** (physical −2.04 dB), not 20·log10(0.61). Tone Bands Output is linear −24…+24 dB. Twin Rotor Drive is 0–100%.

Xen Plus also has a separate insert effect (Chorus or Delay) and a dedicated reverb (Hall, Room, or Plate). Those are not part of this MFX library. On the v1.2.12 **FX** page (section title EFFECTS) the insert is **GLOBAL FX** (**FX TYPE**, **FX MIX**), the two MFX slots are **MULTI FX 1** and **MULTI FX 2** (each with an on/off and a type knob), and reverb send is **REV SEND** in the header. The 69 MFX presets remain parameters; there is no on-screen preset knob. See the user manual for the page layout.

The signal order is:

**Insert FX → MFX 1 → MFX 2 → dedicated reverb → Volume**

> **What the v0.9.6 plugin runs.** All fifteen types (Phase Lattice through Gate Bloom) and all 69 presets are wired. Choosing a Wah Sweep, Slice Gate, Tape Echo, Pitch Shift or Gate Bloom preset runs that effect. Slice Gate follows the host tempo when Sync is on.

> **Tempo sync.** Slice Gate is the exception: with **Sync** on, Rate is a note division of the host tempo (the engine must call `setBpm`). The other fourteen effects have no host-tempo mode. The insert Delay, on the FX page, is a separate, already-shipping tempo-synced delay.

---

## Contents

1. [How the MFX slots work](#1-how-the-mfx-slots-work)
2. [Phase Lattice](#2-phase-lattice)
3. [Comb Sweep](#3-comb-sweep)
4. [Twin Rotor](#4-twin-rotor)
5. [Edge Drive](#5-edge-drive)
6. [Level Press](#6-level-press)
7. [Tone Bands](#7-tone-bands)
8. [Trem Pan](#8-trem-pan)
9. [Carrier Ring](#9-carrier-ring)
10. [Quant Crush](#10-quant-crush)
11. [Bloom Chamber](#11-bloom-chamber)
12. [Wah Sweep](#12-wah-sweep)
13. [Slice Gate](#13-slice-gate)
14. [Tape Echo](#14-tape-echo)
15. [Pitch Shift](#15-pitch-shift)
16. [Gate Bloom](#16-gate-bloom)
17. [Factory presets](#17-factory-presets)

---

## 1. How the MFX slots work

Each slot (MFX and MF2) has On, Type, Preset, and up to eleven parameter knobs (**P1–P11**). Values on those knobs are normalised **0–1**. The value display shows the parameter name and a formatted unit (for example `0.34 Hz` or `+0.0dB`). Unused knobs for a shorter effect show `--`.

Choosing a **preset** turns the slot on, sets the type, and loads that preset’s values. You can still tweak the P knobs afterwards. **Manual** (preset 0) means you are setting the type and knobs yourself. In Manual, changing the effect type loads that effect’s own defaults rather than leaving 0.5 on every knob. The preset list has all **69** names, and every one of them is processed.

Continuous parameters are smoothed (about 15–25 ms) so they do not zipper. Discrete ones (Mode, Stages, Type, Detect, Wave, Shape) snap immediately.

Every effect except Level Press uses an equal-power dry/wet **Mix**. Level Press uses a linear parallel mix, which is the usual way to blend a compressor, and keeps the dry side aligned with its 1 ms lookahead.

If either slot is set to **Level Press**, Xen Plus reports **1 ms** of latency to the host per active Level Press slot.

The sections below list every parameter with its range, the factory default, and what the display shows at 0, at the default, and at 1. Do not invent values between those points unless a later preset table gives one; the display column is taken from the effect’s own formatter.

---

## 2. Phase Lattice

A multi-stage allpass phaser. An LFO sweeps a cluster of notches across the spectrum, and you can spread the two channels out of phase so the image moves. Stage counts are 4, 6, 8, or 12.

Use it to add slow movement to pads and electric-piano tones, or a faster swirl on keys and plucks. High feedback and a high stage count get close to a jet-like sweep.

| Knob | Name | Range (display) | Default (norm) | Display at 0 / default / 1 |
|-----:|------|-----------------|---------------:|----------------------------|
| P1 | Rate | 0.05–12.0 Hz | 0.350 | `0.05 Hz` / **`0.34 Hz`** / `12.0 Hz` |
| P2 | Depth | 0–100% | 0.700 | `0%` / **`70%`** / `100%` |
| P3 | Center | 200–4000 Hz | 0.400 | `200 Hz` / **`663 Hz`** / `4000 Hz` |
| P4 | Feedback | 0–95% | 0.420 | `0%` / **`40%`** / `95%` |
| P5 | Stages | 4, 6, 8, or 12 | 0.550 | `4` / **`8`** / `12` |
| P6 | Spread | 0–180 deg | 0.500 | `0.0 deg` / **`90.0 deg`** / `180.0 deg` |
| P7 | Color | 0–100% | 0.450 | `0%` / **`45%`** / `100%` |
| P8 | Mix | 0–100% | 0.500 | `0%` / **`50%`** / `100%` |

**Starting tips**

- Begin with **Slow Drift Phase** or **Liquid Keys**, then raise or lower Rate. Keep Feedback under about 50% until you know how sharp you want the notches.
- For a wider stereo swirl, turn Spread toward 180 deg and drop Stages to 4, as in **Wide Glass Phase**. For a deeper, more aggressive sweep, use 12 stages and more Feedback, as in **Jet Lattice**.

---

## 3. Comb Sweep

A modulated short-delay flanger. **Manual** sets the base delay time (0.2–10 ms). **Feedback** is bipolar: the lower half of the knob is negative feedback, the upper half is positive (the range is −95% to +95%). **ThruZero** delays the dry path so the wet delay can cross it, which gives that hollow through-zero whoosh.

| Knob | Name | Range (display) | Default (norm) | Display at 0 / default / 1 |
|-----:|------|-----------------|---------------:|----------------------------|
| P1 | Rate | 0.05–10.0 Hz | 0.320 | `0.05 Hz` / **`0.27 Hz`** / `10.0 Hz` |
| P2 | Depth | 0–100% | 0.550 | `0%` / **`55%`** / `100%` |
| P3 | Manual | 0.2–10 ms | 0.590 | `0.2 ms` / **`2.0 ms`** / `10 ms` |
| P4 | Feedback | −95% to +95% | 0.680 | `-95%` / **`34%`** / `95%` |
| P5 | Spread | 0–180 deg | 0.500 | `0.0 deg` / **`90.0 deg`** / `180.0 deg` |
| P6 | ThruZero | 0–100% | 0.000 | `0%` / **`0%`** / `100%` |
| P7 | Tone | 0–100% | 0.350 | `0%` / **`35%`** / `100%` |
| P8 | Mix | 0–100% | 0.500 | `0%` / **`50%`** / `100%` |

**Starting tips**

- **Silver Sweep** is close to the defaults and is a safe first flanger. Raise Feedback and Depth toward **Metal Sky** if you want a more metallic edge.
- Turn **ThruZero** up (as in **Tape Kiss**) for a through-zero crossing. For a softer doubling rather than a sweep, use a longer Manual time, less Depth, and a lower Mix, as in **Doubler Shimmer**. Negative Feedback, as in **Hollow Tube**, thins the comb instead of reinforcing it.

---

## 4. Twin Rotor

A two-rotor cabinet: a high **horn** and a low **drum**, split by an LR4 crossover. Each rotor has Doppler and amplitude motion, and **Speed** ramps with inertia — the horn speeds up and slows down faster than the drum. Speed is a continuous knob: Slow is about 0.8 Hz horn / 0.67 Hz drum, Fast is about 6.7 / 5.5 Hz. Mid-knob positions show the horn rate in hertz.

| Knob | Name | Range (display) | Default (norm) | Display at 0 / default / 1 |
|-----:|------|-----------------|---------------:|----------------------------|
| P1 | Speed | Slow–Fast (continuous) | 0.000 | `Slow` / **`Slow`** / `Fast` |
| P2 | Ramp | 0.20–5.00 s | 0.450 | `0.20 s` / **`0.85 s`** / `5.00 s` |
| P3 | Balance | 0–100% | 0.550 | `0%` / **`55%`** / `100%` |
| P4 | Drive | 0–100% | 0.180 | `0%` / **`18%`** / `100%` |
| P5 | Width | 0–100% | 0.700 | `0%` / **`70%`** / `100%` |
| P6 | Distance | 0–100% | 0.500 | `0%` / **`50%`** / `100%` |
| P7 | Crossover | 200–2000 Hz | 0.602 | `200 Hz` / **`800 Hz`** / `2000 Hz` |
| P8 | Mix | 0–100% | 1.000 | `0%` / **`100%`** / `100%` |

**Starting tips**

- Start with **Parlor Rotor Slow** or **Parlor Rotor Fast** — they share the same cabinet and differ only in Speed. Flip Speed and listen to the ramp (default 0.85 s).
- For a more distant, wider spin, raise Width and Distance and lengthen Ramp, as in **Distant Spin**. **Gritty Cabinet** adds Drive; **Soft Wobble** lowers Mix to 60% so some dry signal stays in the image.

---

## 5. Edge Drive

Overdrive and distortion, with four shaper modes and a DC blocker after the shaper.

Modes:

- **Warm** — tanh
- **Tube** — asymmetric
- **Clip** — cubic soft clip
- **Fold** — bounded wavefolder

| Knob | Name | Range (display) | Default (norm) | Display at 0 / default / 1 |
|-----:|------|-----------------|---------------:|----------------------------|
| P1 | Drive | +0.0 to +48.0 dB | 0.400 | `+0.0dB` / **`+19.2dB`** / `+48.0dB` |
| P2 | Tone | 400–14000 Hz | 0.650 | `400 Hz` / **`4034 Hz`** / `14000 Hz` |
| P3 | Mode | Warm, Tube, Clip, Fold | 0.120 | `Warm` / **`Warm`** / `Fold` |
| P4 | Tight | 20.0–500 Hz | 0.250 | `20.0 Hz` / **`44.7 Hz`** / `500 Hz` |
| P5 | Presence | 0–100% | 0.250 | `0%` / **`25%`** / `100%` |
| P6 | Output | −24.0 to +12.0 dB | 0.667 | `-24.0dB` / **`+0.0dB`** / `+12.0dB` |
| P7 | Mix | 0–100% | 1.000 | `0%` / **`100%`** / `100%` |
| P8 | Bias | 0–100% | 0.000 | `0%` / **`0%`** / `100%` |

**Starting tips**

- **Warm Glue** is a mild Warm boost (about +9.6 dB of Drive, Mix 100%). Use it to thicken a program without an obvious crunch.
- For a more obvious overdrive, step through **Tube Crunch** (Tube), **Hot Lead** (Clip, more Drive), and **Folded Bass** (Fold, Mix 70%). **Parallel Grit** is a Clip sound with Mix at only 35%, so the dry signal stays in front. Watch Output as you add Drive — several presets drop Output a few dB to make room.

---

## 6. Level Press

A stereo-linked compressor / limiter with a fixed **1 ms lookahead**, Peak or RMS detection, and a variable knee. Ratio at the top of the knob becomes a limiter (`Lim`: infinite ratio and a very fast attack). The lookahead delays the wet path; Mix is a linear parallel blend, and the dry side is delayed by the same 1 ms so the two stay aligned. That 1 ms is reported to the host as latency, once per active Level Press slot.

| Knob | Name | Range (display) | Default (norm) | Display at 0 / default / 1 |
|-----:|------|-----------------|---------------:|----------------------------|
| P1 | Threshold | −60.0 to +0.0 dB | 0.700 | `-60.0dB` / **`-18.0dB`** / `+0.0dB` |
| P2 | Ratio | 1.0:1 to Lim | 0.500 | `1.0:1` / **`4.5:1`** / `Lim` |
| P3 | Attack | 0.1–100 ms | 0.667 | `0.1 ms` / **`10 ms`** / `100 ms` |
| P4 | Release | 10–1000 ms | 0.451 | `10 ms` / **`80 ms`** / `1000 ms` |
| P5 | Knee | +0.0 to +30.0 dB | 0.200 | `+0.0dB` / **`+6.0dB`** / `+30.0dB` |
| P6 | Gain | −12.0 to +24.0 dB | 0.333 | `-12.0dB` / **`+0.0dB`** / `+24.0dB` |
| P7 | Detect | Peak or RMS | 0.000 | `Peak` / **`Peak`** / `RMS` |
| P8 | Mix | 0–100% | 1.000 | `0%` / **`100%`** / `100%` |

**Starting tips**

- **Gentle Level** is a soft RMS compressor (threshold about −15 dB, ratio about 2.1:1, a wide knee). Start here on pads and mixed programs.
- **Punch Press** is a faster Peak compressor with more ratio; **Squash Pad** is a heavier RMS squeeze with makeup Gain around +14 dB. **New York Blend** is a loud Peak compressor mixed in at 45%. **Brickwall** is the limiter (`Lim`, threshold about −4.8 dB, 0.2 ms attack).

---

## 7. Tone Bands

A four-band parametric EQ: a low shelf, two peaking mid bands with Q, a high shelf, and an output gain. The filters are cookbook biquads. There is no Mix knob — Output is the makeup / trim after the four bands.

| Knob | Name | Range (display) | Default (norm) | Display at 0 / default / 1 |
|-----:|------|-----------------|---------------:|----------------------------|
| P1 | Lo Freq | 20.0–500 Hz | 0.400 | `20.0 Hz` / **`72.5 Hz`** / `500 Hz` |
| P2 | Lo Gain | −24.0 to +24.0 dB | 0.500 | `-24.0dB` / **`+0.0dB`** / `+24.0dB` |
| P3 | Mid1 Freq | 100–4000 Hz | 0.400 | `100 Hz` / **`437 Hz`** / `4000 Hz` |
| P4 | Mid1 Gain | −24.0 to +24.0 dB | 0.500 | `-24.0dB` / **`+0.0dB`** / `+24.0dB` |
| P5 | Mid1 Q | 0.50–16.00 | 0.200 | `0.50` / **`1.00`** / `16.00` |
| P6 | Mid2 Freq | 500–8000 Hz | 0.450 | `500 Hz` / **`1741 Hz`** / `8000 Hz` |
| P7 | Mid2 Gain | −24.0 to +24.0 dB | 0.500 | `-24.0dB` / **`+0.0dB`** / `+24.0dB` |
| P8 | Mid2 Q | 0.50–16.00 | 0.200 | `0.50` / **`1.00`** / `16.00` |
| P9 | Hi Freq | 2000–16000 Hz | 0.550 | `2000 Hz` / **`6277 Hz`** / `16000 Hz` |
| P10 | Hi Gain | −24.0 to +24.0 dB | 0.500 | `-24.0dB` / **`+0.0dB`** / `+24.0dB` |
| P11 | Output | −24.0 to +24.0 dB | 0.500 | `-24.0dB` / **`+0.0dB`** / `+24.0dB` |

**Starting tips**

- **Air Lift** is a gentle high-shelf lift (about +4.8 dB at 8.6 kHz) with a small Output trim. **Warm Body** adds a low-shelf bump and a little mid push.
- **Mud Cut** dips Mid1 around 300 Hz. **Scooped** lifts the low and high shelves and cuts the low mid. **Telephone** is the extreme: deep cuts on both shelves (about −19 dB) and a mid bump, with Output raised to compensate.

---

## 8. Trem Pan

Amplitude and stereo motion. Three modes and five LFO shapes.

Modes:

- **Tremolo** — the same gain change on both channels
- **Auto-Pan** — equal-power opposite channels
- **Circle** — a quadrature pan plus a little radius motion

Shapes: **Sine**, **Tri**, **Square**, **Ramp**, **Trap**.

| Knob | Name | Range (display) | Default (norm) | Display at 0 / default / 1 |
|-----:|------|-----------------|---------------:|----------------------------|
| P1 | Mode | Tremolo, Auto-Pan, Circle | 0.000 | `Tremolo` / **`Tremolo`** / `Circle` |
| P2 | Rate | 0.10–20.0 Hz | 0.700 | `0.10 Hz` / **`4.08 Hz`** / `20.0 Hz` |
| P3 | Depth | 0–100% | 0.500 | `0%` / **`50%`** / `100%` |
| P4 | Shape | Sine, Tri, Square, Ramp, Trap | 0.000 | `Sine` / **`Sine`** / `Trap` |
| P5 | Symmetry | 0–100% | 0.500 | `0%` / **`50%`** / `100%` |
| P6 | Phase | 0–360 deg | 0.000 | `0.0 deg` / **`0.0 deg`** / `360.0 deg` |
| P7 | Mix | 0–100% | 1.000 | `0%` / **`100%`** / `100%` |

**Starting tips**

- **Vintage Trem** is a classic sine tremolo at about 3.1 Hz and 55% Depth. **Chop Gate** is the same mode with a Square shape, full Depth, and a slightly faster rate — a hard on/off chop.
- For stereo motion, use **Lazy Pan** (slow Auto-Pan) or **Orbit** (Circle). **Stutter Pan** is a faster Auto-Pan with a Trap shape and Phase at 90 deg.

---

## 9. Carrier Ring

A ring modulator: the input is multiplied by an internal carrier. **Follow** lets the input envelope push the carrier up to +2 octaves. **Width** detunes the right-channel carrier slightly. **Fine** is a ±100 cent offset on the carrier. **Tone** is a low-pass on the result.

| Knob | Name | Range (display) | Default (norm) | Display at 0 / default / 1 |
|-----:|------|-----------------|---------------:|----------------------------|
| P1 | Freq | 1.00–8000 Hz | 0.677 | `1.00 Hz` / **`439 Hz`** / `8000 Hz` |
| P2 | Fine | −100 to +100 ct | 0.500 | `-100ct` / **`+0ct`** / `+100ct` |
| P3 | Amount | 0–100% | 0.500 | `0%` / **`50%`** / `100%` |
| P4 | Wave | Sine, Tri, Saw | 0.000 | `Sine` / **`Sine`** / `Saw` |
| P5 | Tone | 200–16000 Hz | 0.800 | `200 Hz` / **`6660 Hz`** / `16000 Hz` |
| P6 | Follow | 0–100% | 0.000 | `0%` / **`0%`** / `100%` |
| P7 | Width | 0–100% | 0.000 | `0%` / **`0%`** / `100%` |

**Starting tips**

- **Bell Ring** is a moderate sine-carrier ring at about 263 Hz, with a little Width and no Follow — a good first metallic colour.
- For a more voiced, tracking effect, raise Follow and Amount, as in **Alien Follow** (Saw carrier, Follow 80%). **Tremble Ring** drops Freq to a few hertz (about 7.2 Hz) so the ring becomes a tremolo-like flutter. **Robot Voice** uses a triangle carrier and a high Amount.

---

## 10. Quant Crush

Bit-depth and sample-rate reduction, with optional dither, a pre/post anti-alias **Filter** blend, and a Drive stage.

**Rate** at 1.0 is the native sample rate — no decimation — and the display shows `Full`. Below that, the process path maps Rate logarithmically from 200 Hz up to the native sample rate. The value display for those mid settings is formatted on a 200 Hz–20 kHz scale (the table used by the formatter), so a mid-knob reading in hertz is a guide, not a promise of the exact process rate at every host sample rate.

Modes:

- **Hold** — classic sample-and-hold
- **Lerp** — interpolates between held samples

| Knob | Name | Range (display) | Default (norm) | Display at 0 / default / 1 |
|-----:|------|-----------------|---------------:|----------------------------|
| P1 | Bits | 2.0–16.0 bit | 0.570 | `2.0 bit` / **`10.0 bit`** / `16.0 bit` |
| P2 | Rate | 200 Hz–Full | 1.000 | `200 Hz` / **`Full`** / `Full` |
| P3 | Mix | 0–100% | 1.000 | `0%` / **`100%`** / `100%` |
| P4 | Filter | 0–100% | 0.500 | `0%` / **`50%`** / `100%` |
| P5 | Drive | +0.0 to +24.0 dB | 0.000 | `+0.0dB` / **`+0.0dB`** / `+24.0dB` |
| P6 | Dither | 0–100% | 0.000 | `0%` / **`0%`** / `100%` |
| P7 | Mode | Hold or Lerp | 0.000 | `Hold` / **`Hold`** / `Lerp` |

**Starting tips**

- **Twelve Bit Grit** is a mild crunch: about 12 bits, a high (but not Full) Rate, a little Drive and Dither, Hold mode. Start here.
- **Toy Sampler** and **Console Dust** drop Bits and Rate further (Console Dust also lowers Mix to 60%). **Smooth Decimate** keeps more bits, uses Lerp, and raises Filter, so the decimation is softer. **Shatter** is the extreme: a few bits, a low Rate, more Drive, full Mix.

---

## 11. Bloom Chamber

A stereo reverb with two algorithms, both allocated when the effect is prepared. **Type** only switches the process path.

- **Plate** — a Dattorro-style stereo tank
- **Hall** — an eight-line Householder / Hadamard feedback delay network with early reflections

**Time** is RT60 in seconds (0.20–12.00 s). **Size** scales the delay network (0.45×–2.0×). Output has a gentle soft-clip safety.

This is a different reverb from the dedicated Hall / Room / Plate slot on the FX page. You can use both.

| Knob | Name | Range (display) | Default (norm) | Display at 0 / default / 1 |
|-----:|------|-----------------|---------------:|----------------------------|
| P1 | Type | Plate or Hall | 0.000 | `Plate` / **`Plate`** / `Hall` |
| P2 | Time | 0.20–12.00 s | 0.590 | `0.20 s` / **`2.24 s`** / `12.00 s` |
| P3 | Predelay | 0.0–200 ms | 0.100 | `0.0 ms` / **`20 ms`** / `200 ms` |
| P4 | Damp | 0–100% | 0.400 | `0%` / **`40%`** / `100%` |
| P5 | Low Damp | 0–100% | 0.200 | `0%` / **`20%`** / `100%` |
| P6 | Size | 0–100% | 0.500 | `0%` / **`50%`** / `100%` |
| P7 | Diffuse | 0–100% | 0.800 | `0%` / **`80%`** / `100%` |
| P8 | Spread | 0–100% | 0.800 | `0%` / **`80%`** / `100%` |
| P9 | Tone | −100 to +100 | 0.500 | `-100` / **`+0`** / `+100` |
| P10 | Mix | 0–100% | 0.300 | `0%` / **`30%`** / `100%` |

**Starting tips**

- **Bright Plate** and **Vocal Plate** are the everyday Plate starting points (Mix around 25–28%). **Snap Plate** is shorter (0.68 s), with no predelay, for a quick slap.
- For rooms and halls, **Small Room** is a short Hall (0.56 s, Size 15%, Mix 22%). **Concert Hall** is a medium-long Hall. **Dark Cathedral** and **Endless Bloom** are the long, large spaces (Endless Bloom is the 12.00 s ceiling, Mix 45%). **Ambient Wash** is a long Hall with Mix at 55% and 70 ms of predelay, so the dry attack stays in front of a wet wash.

---


---

## 12. Wah Sweep

A resonant bandpass that can be swept by an LFO, by an envelope follower, or parked manually. The wet path is softly clipped so a resonant sweep stays bounded.

Modes:

- **LFO** — a free-running LFO moves the band
- **Env** — an envelope follower moves the band; **Rate** sets how quickly the follower tracks
- **Manual** — the band sits at **Center** (use Depth at 0 to park it)

| Knob | Name | Range (display) | Default (norm) | Display at 0 / default / 1 |
|-----:|------|-----------------|---------------:|----------------------------|
| P1 | Mode | LFO, Env, Manual | 0.000 | `LFO` / **`LFO`** / `Manual` |
| P2 | Rate | 0.05–12.0 Hz (follow speed in Env) | 0.550 | `0.05 Hz` / **~`1.0 Hz`** / `12.0 Hz` |
| P3 | Depth | 0–100% | 0.700 | `0%` / **`70%`** / `100%` |
| P4 | Center | 200–2000 Hz | 0.450 | `200 Hz` / **~`630 Hz`** / `2000 Hz` |
| P5 | Resonance | 0–100% | 0.550 | `0%` / **`55%`** / `100%` |
| P6 | Sweep | 6.0–36.0 st | 0.600 | `6.0 st` / **`24.0 st`** / `36.0 st` |
| P7 | Drive | 0–100% | 0.150 | `0%` / **`15%`** / `100%` |
| P8 | Mix | 0–100% | 1.000 | `0%` / **`100%`** / `100%` |

**Starting tips**

- **Pedal Wah** is an LFO wah (about 1 Hz, 75% Depth, 27 st Sweep, Mix 85%). Start here, then slow Rate down for a pedal-like rock.
- **Auto Wah** uses Env mode so the sweep follows the input. **Parked Wah** is Manual with Depth at 0% — a fixed resonant band around 630 Hz.

---

## 13. Slice Gate

A tempo-syncable amplitude slicer. In **Free** mode, Rate is 0.25–16 Hz. In **Sync** mode, Rate picks a note division of the host tempo (the same kind of table as the LFO sync: 1/4, 1/3, 1/2, 2/3, 1, 2, 4 and 8 beats). The engine must call `setBpm`; if it does not, Sync uses a default of 120 BPM.

Patterns: **All**, **Offbeat**, **16th**, **Accent**. Shapes: **Smooth**, **Tight**, **Ramp**.

| Knob | Name | Range (display) | Default (norm) | Display at 0 / default / 1 |
|-----:|------|-----------------|---------------:|----------------------------|
| P1 | Sync | Free or Sync | 0.000 | `Free` / **`Free`** / `Sync` |
| P2 | Rate | 0.25–16.0 Hz, or a sync division | 0.550 | `0.25 Hz` / **~`2.0 Hz`** / `16.0 Hz` |
| P3 | Duty | 5–95% | 0.600 | `5%` / **`62%`** / `95%` |
| P4 | Attack | 0.20–40.0 ms | 0.250 | `0.20 ms` / **~`1.4 ms`** / `40.0 ms` |
| P5 | Release | 0.20–80.0 ms | 0.300 | `0.20 ms` / **~`2.5 ms`** / `80.0 ms` |
| P6 | Pattern | All, Offbeat, 16th, Accent | 0.000 | `All` / **`All`** / `Accent` |
| P7 | Shape | Smooth, Tight, Ramp | 0.000 | `Smooth` / **`Smooth`** / `Ramp` |
| P8 | Mix | 0–100% | 1.000 | `0%` / **`100%`** / `100%` |

The Rate value display is always formatted in hertz (the 0.25–16 Hz table). That reading is what Free mode uses. In Sync mode the same knob is an index into the note-division table, not a hertz value.

**Starting tips**

- **Eighth Chop** turns Sync on, Pattern All, Shape Smooth, Mix 100%. The plugin applies Rate 0.3125, which is the 1/8-note (0.5-beat) step of the sync table. The vendor preset stores 0.50 (2/3 beat); that value is overridden when the preset is applied, without editing the vendor library.
- **Sixteenth Gate** is also Sync, with Pattern **16th** and Shape Tight. **Ramp Slice** is Free (about 3 Hz) with a Ramp shape and Mix 90%.

---

## 14. Tape Echo

A multi-head tape delay. A short slap head (no more than 80 ms) sits in front of the main **Time** head. Feedback is taken from the main head only. **Wow** is a slow pitch wander, **Flutter** a faster one. **Tone** is a low-pass on the feedback path. **Mode** is Mono or Ping-Pong.

| Knob | Name | Range (display) | Default (norm) | Display at 0 / default / 1 |
|-----:|------|-----------------|---------------:|----------------------------|
| P1 | Time | 8.0–800 ms | 0.450 | `8.0 ms` / **~`80 ms`** / `800 ms` |
| P2 | Feedback | 0–95% | 0.400 | `0%` / **`38%`** / `95%` |
| P3 | Wow | 0–100% | 0.200 | `0%` / **`20%`** / `100%` |
| P4 | Flutter | 0–100% | 0.150 | `0%` / **`15%`** / `100%` |
| P5 | Tone | 0–100% | 0.550 | `0%` / **`55%`** / `100%` |
| P6 | Mode | Mono or Ping-Pong | 0.000 | `Mono` / **`Mono`** / `Ping-Pong` |
| P7 | Drive | 0–100% | 0.150 | `0%` / **`15%`** / `100%` |
| P8 | Mix | 0–100% | 0.400 | `0%` / **`40%`** / `100%` |

**Starting tips**

- **Warm Slap** is a short mono echo (Time 25 ms, Feedback 24%, Mix 35%) with only a little wow and flutter. Start here.
- **Ping Pong Tape** is the stereo bounce (Time 80 ms, Ping-Pong, Mix 40%). **Wobbly Echo** piles on Wow 70% and Flutter 50% for an obviously worn tape.

---

## 15. Pitch Shift

A delay-based pitch shifter: two Hann grains, 180° apart. **Smooth** adds a third grain at 90°. **Width** offsets the right-channel grain delay. Feedback is capped at 80%.

| Knob | Name | Range (display) | Default (norm) | Display at 0 / default / 1 |
|-----:|------|-----------------|---------------:|----------------------------|
| P1 | Semitone | −12 to +12 st | 0.500 | `-12 st` / **`0.0 st`** / `+12 st` |
| P2 | Fine | −100 to +100 ct | 0.500 | `-100 ct` / **`0 ct`** / `+100 ct` |
| P3 | Grain | 20.0–80.0 ms | 0.450 | `20.0 ms` / **`47.0 ms`** / `80.0 ms` |
| P4 | Feedback | 0–80% | 0.000 | `0%` / **`0%`** / `80%` |
| P5 | Mode | Tight or Smooth | 0.000 | `Tight` / **`Tight`** / `Smooth` |
| P6 | Width | 0–100% | 0.300 | `0%` / **`30%`** / `100%` |
| P7 | Mix | 0–100% | 1.000 | `0%` / **`100%`** / `100%` |

**Starting tips**

- **Octave Up** is +12 st, Smooth, Mix 70% — a clear octave double. **Detune Soft** leaves Semitone at 0 and adds +24 ct of Fine, Tight mode, Mix 50%, for a thickening chorus-like shift.
- **Fifth Recirc** is +7 st with 20% Feedback and Smooth, so the fifth feeds back on itself.

---

## 16. Gate Bloom

A 4-line feedback delay network used as a gated reverb. The output opens when the input crosses **Threshold**, is held, then shuts. **Bloom** and **Spray** use a softer gate and a slightly nonlinear injection.

Types: **Gate**, **Bloom**, **Spray**.

| Knob | Name | Range (display) | Default (norm) | Display at 0 / default / 1 |
|-----:|------|-----------------|---------------:|----------------------------|
| P1 | Type | Gate, Bloom, Spray | 0.000 | `Gate` / **`Gate`** / `Spray` |
| P2 | Time | 0.08–1.80 s | 0.400 | `0.08 s` / **~`0.35 s`** / `1.80 s` |
| P3 | Predelay | 0.0–80.0 ms | 0.100 | `0.0 ms` / **`8.0 ms`** / `80.0 ms` |
| P4 | Threshold | −60 to 0 dB | 0.350 | `-60 dB` / **`-39 dB`** / `0 dB` |
| P5 | Hold | 10.0–400 ms | 0.400 | `10.0 ms` / **~`50 ms`** / `400 ms` |
| P6 | Size | 0–100% | 0.500 | `0%` / **`50%`** / `100%` |
| P7 | Tone | 0–100% | 0.550 | `0%` / **`55%`** / `100%` |
| P8 | Mix | 0–100% | 0.350 | `0%` / **`35%`** / `100%` |

**Starting tips**

- **Snare Gate** is the classic Gate type (0.17 s, threshold −36 dB, 36 ms Hold, Mix 40%). Use it on short, punchy sources first.
- **Bloom Hit** and **Spray Wash** are the softer types (Bloom 0.32 s, Spray 0.44 s and Size 70%). Raise Mix slowly; this is a wet effect sitting in front of the dedicated reverb slot.

---

## 17. Factory presets

There are **69** original presets (54 plus 15 in pack 3), listed below by category, from `fx/presets.h` at commit `f7f2fa5` (eight hot presets were trimmed in that commit; the other 61 are unchanged from `2b329b4`). Each line is based on the preset’s stored 0–1 values, shown the way the effect’s formatter displays them, except **Eighth Chop**, whose Rate is applied as 0.3125 (1/8 note) as described above. Choosing a preset turns the slot on, sets the type, and loads those values.

### Modulation (10)

Phase Lattice and Comb Sweep.

| Preset | One-line description |
|--------|----------------------|
| **Slow Drift Phase** | Phase Lattice, slow (0.13 Hz) 8-stage swirl, 75% Depth, 33% Feedback, 50% Mix. |
| **Liquid Keys** | Phase Lattice, 0.26 Hz, 4 stages, 126 deg Spread, milder 24% Feedback, 45% Mix. |
| **Jet Lattice** | Phase Lattice, 12 stages, 90% Depth, 66% Feedback, 70% Color — a deep, aggressive sweep. |
| **Pulse Swirl** | Phase Lattice, faster 1.50 Hz rate, 8 stages, 180 deg Spread, 50% Mix. |
| **Wide Glass Phase** | Phase Lattice, very slow (0.10 Hz), 4 stages, 180 deg Spread, light 19% Feedback, 40% Mix. |
| **Silver Sweep** | Comb Sweep close to the defaults: 0.19 Hz, 1.7 ms Manual, +38% Feedback, ThruZero off, 50% Mix. |
| **Metal Sky** | Comb Sweep with 80% Depth, +86% Feedback, 1.0 ms Manual, brighter Tone, 55% Mix. |
| **Tape Kiss** | Comb Sweep with ThruZero at 100%, 2.5 ms Manual, mild +10% Feedback, 50% Mix. |
| **Hollow Tube** | Comb Sweep with negative Feedback (−76%), 0.25 Hz, 1.2 ms Manual, 50% Mix. |
| **Doubler Shimmer** | Comb Sweep as a short doubler: 5.6 ms Manual, only 25% Depth, 0% Feedback, 180 deg Spread, 35% Mix. |

### Organ (5)

Twin Rotor cabinet sounds.

| Preset | One-line description |
|--------|----------------------|
| **Parlor Rotor Slow** | Twin Rotor at Slow, 0.85 s Ramp, 18% Drive, 70% Width, crossover about 800 Hz, Mix 100%. |
| **Parlor Rotor Fast** | The same cabinet as Parlor Rotor Slow, with Speed at Fast. |
| **Gritty Cabinet** | Twin Rotor at Slow, 58% Drive, 80% Width, 1.17 s Ramp, Mix 100%. |
| **Distant Spin** | Twin Rotor at Fast, long 1.90 s Ramp, 90% Width and Distance, only 10% Drive, Mix 100%. |
| **Soft Wobble** | Twin Rotor at Slow, a quicker 0.53 s Ramp, 5% Drive, Mix blended at 60%. |

### Drive (6)

Edge Drive.

| Preset | One-line description |
|--------|----------------------|
| **Warm Glue** | Warm mode, a mild +9.6 dB Drive, 20% Presence, Output −4.6 dB, Mix 100%. |
| **Tube Crunch** | Tube mode, +21.6 dB Drive, 15% Bias, Output −11.4 dB, Mix 100%. |
| **Hot Lead** | Clip mode, +33.6 dB Drive, 50% Presence, Output −13.2 dB, Mix 100%. |
| **Folded Bass** | Fold mode, +19.2 dB Drive, darker Tone, Mix 70%, 10% Bias, Output −8.9 dB. |
| **Parallel Grit** | Clip mode, +28.8 dB Drive, Mix only 35% so the dry signal stays in front, Output −12.1 dB. |
| **Broken Radio** | Fold mode, +38.4 dB Drive, low Tone, 80% Presence, 40% Bias, Output −2.0 dB, Mix 100%. |

### Dynamics (5)

Level Press.

| Preset | One-line description |
|--------|----------------------|
| **Gentle Level** | RMS compressor, threshold −15.0 dB, ratio 2.1:1, 13 ms attack, +12 dB knee, Mix 100%. |
| **Punch Press** | Peak compressor, threshold −22.8 dB, ratio 5.2:1, 18 ms attack, 50 ms release, +6.7 dB Gain. |
| **Squash Pad** | Heavier RMS squeeze, threshold −33.0 dB, ratio 11:1, 1.6 ms attack, +13.9 dB Gain, Mix 100%. |
| **New York Blend** | Loud Peak compressor (threshold −36.0 dB, ratio 13:1) mixed in at 45%. |
| **Brickwall** | Peak limiter (`Lim`), threshold −4.8 dB, 0.2 ms attack, 40 ms release, Mix 100%. |

### EQ (6)

Tone Bands.

| Preset | One-line description |
|--------|----------------------|
| **Air Lift** | High-shelf lift of +4.8 dB at 8574 Hz; other bands flat; Output −1.0 dB. |
| **Warm Body** | Low shelf +3.8 dB at 85 Hz, a small Mid1 bump, a slight Mid2 and high-shelf cut, Output −1.0 dB. |
| **Telephone** | Deep shelf cuts (about −19 dB low and high), mid bumps around 761 Hz and 1741 Hz, Output +2.9 dB. |
| **Mud Cut** | Mid1 cut of −3.8 dB at 302 Hz (Q 1.41); a tiny high-shelf lift; Output unity. |
| **Bright Pluck** | Small low-shelf cut, Mid2 +3.4 dB at 2639 Hz, high shelf +3.4 dB at 7727 Hz, Output −1.0 dB. |
| **Scooped** | Low and high shelves +2.9 dB, Mid1 −4.8 dB at 526 Hz with a wide Q of 0.71, Output unity. |

### Motion (11)

Trem Pan, Wah Sweep, and Slice Gate.

| Preset | One-line description |
|--------|----------------------|
| **Vintage Trem** | Tremolo, sine, 3.13 Hz, 55% Depth, Mix 100%. |
| **Chop Gate** | Tremolo, square, 5.32 Hz, 100% Depth, Mix 100%. |
| **Lazy Pan** | Auto-Pan, sine, 0.64 Hz, 70% Depth, Mix 100%. |
| **Orbit** | Circle mode, sine, 1.09 Hz, 80% Depth, Mix 100%. |
| **Stutter Pan** | Auto-Pan, Trap shape, 4.08 Hz, 90% Depth, Phase 90 deg, Mix 100%. |
| **Pedal Wah** | Wah Sweep, LFO mode, Rate shown as 1.02 Hz, Depth 75%, Sweep 27.0 st, Mix 85%. |
| **Auto Wah** | Wah Sweep, Env mode, Depth 80%, Drive 20%, Mix 90% — the sweep follows the input. |
| **Parked Wah** | Wah Sweep, Manual mode, Depth 0%, Resonance 70%, a fixed band (Center shown as 632 Hz), Mix 80%. |
| **Eighth Chop** | Slice Gate, Sync on, Rate 0.3125 (the 1/8-note / 0.5-beat step of the sync table; the vendor file’s 0.50 is overridden at apply time), Pattern All, Smooth, Mix 100%. |
| **Sixteenth Gate** | Slice Gate, Sync on, Rate 0.20 (the 1/3-beat step), Pattern 16th, Tight, Mix 100%. |
| **Ramp Slice** | Slice Gate, Free (Rate shown as 3.03 Hz), Ramp shape, Duty 68%, Mix 90%. |

### Lo-Fi (12)

Carrier Ring, Quant Crush, and Pitch Shift.

| Preset | One-line description |
|--------|----------------------|
| **Bell Ring** | Carrier Ring, sine at 263 Hz, Amount 45%, Tone 6660 Hz, Width 20%, no Follow. |
| **Robot Voice** | Carrier Ring, triangle at 140 Hz, Amount 85%, Follow 30%, Tone 2773 Hz. |
| **Tremble Ring** | Carrier Ring, sine at 7.22 Hz, Amount 70%, Width 40% — a slow flutter rather than a high clang. |
| **Alien Follow** | Carrier Ring, saw at 74.7 Hz, Fine +10 ct, Amount 60%, Follow 80%, Width 50%. |
| **Twelve Bit Grit** | Quant Crush, 11.9 bit, Rate shown as 7962 Hz (not Full), 20% Dither, +2.4 dB Drive, Hold, Mix 100%. |
| **Toy Sampler** | Quant Crush, 8.0 bit, Rate shown as 2518 Hz, +3.6 dB Drive, Hold, Mix 100%. |
| **Console Dust** | Quant Crush, 6.2 bit, Rate shown as 1589 Hz, Mix 60%, +6.0 dB Drive, Hold. |
| **Smooth Decimate** | Quant Crush, 13.9 bit, Rate shown as 1262 Hz, Filter 70%, 30% Dither, Lerp, Mix 70%. |
| **Shatter** | Quant Crush, 3.4 bit, Rate shown as 632 Hz, +9.6 dB Drive, Filter 20%, Hold, Mix 100%. |
| **Octave Up** | Pitch Shift, +12.0 st, Smooth, Grain 47 ms, Mix 70%. |
| **Detune Soft** | Pitch Shift, 0.0 st, Fine +24 ct, Tight, Mix 50% — a subtle thickening. |
| **Fifth Recirc** | Pitch Shift, +7.0 st, 20% Feedback, Smooth, Mix 55%. |


### Echo (3)

Tape Echo.

| Preset | One-line description |
|--------|----------------------|
| **Warm Slap** | Tape Echo, Mono, Time 25 ms, Feedback 24%, light Wow/Flutter, Mix 35%. |
| **Ping Pong Tape** | Tape Echo, Ping-Pong, Time 80 ms, Feedback 43%, Mix 40%. |
| **Wobbly Echo** | Tape Echo, Mono, Time 50 ms, Feedback 52%, Wow 70%, Flutter 50%, Mix 40%. |

### Reverb (11)

Bloom Chamber and Gate Bloom.

| Preset | One-line description |
|--------|----------------------|
| **Bright Plate** | Plate, 1.55 s, 16 ms predelay, Tone +20, Size 45%, Mix 28%. |
| **Vocal Plate** | Plate, 1.90 s, 30 ms predelay, Tone +0, Size 50%, Mix 25%. |
| **Small Room** | Hall, 0.56 s, 6.0 ms predelay, Size 15%, Tone −10, Mix 22%. |
| **Concert Hall** | Hall, 2.53 s, 24 ms predelay, Size 75%, Spread 90%, Mix 30%. |
| **Dark Cathedral** | Hall, 5.29 s, 50 ms predelay, Size 100%, Damp 70%, Tone −40, Mix 38%. |
| **Endless Bloom** | Hall at the 12.00 s ceiling, 40 ms predelay, Size 90%, full Diffuse and Spread, Mix 45%. |
| **Snap Plate** | Plate, 0.68 s, no predelay, Size 30%, Tone +10, Mix 20%. |
| **Ambient Wash** | Hall, 4.31 s, 70 ms predelay, Size 85%, Mix 55% — a wet wash with the attack still in front. |
| **Snare Gate** | Gate Bloom, Gate type, 0.17 s, threshold −36.0 dB, 36 ms Hold, Mix 40%. |
| **Bloom Hit** | Gate Bloom, Bloom type, 0.32 s, threshold −39.0 dB, 63 ms Hold, Size 55%, Mix 45%. |
| **Spray Wash** | Gate Bloom, Spray type, 0.44 s, 16 ms predelay, Size 70%, Mix 40%. |

---

*Xen Plus by AC3 Technologies — effects guide, version 0.9.6. Library source: purezen-engine fx/ at commit f7f2fa5 (MFX level pass on 1d9b1ac / 2b329b4). See also MANUAL.md.*
