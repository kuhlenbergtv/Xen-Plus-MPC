# Xen Plus v1.2.8 — user sample loading

User WAV files dropped into the plugin's Content folder become
playable library programs at startup. This document records the
mechanism, the file contract, the measured limits, and the proof
numbers for the shipped build.

## Mechanism

The MPC framework (`mpc_resources.h`) exposes `contentPath()`,
`readFile()` and `fileExists()` — no directory enumeration. The
target is Linux, so enumeration uses POSIX `opendir`/`readdir`
(the bank loader already uses POSIX calls). The design:

1. **Scan once per process**, first thing in the `PureZen`
   constructor — before `factory()` is built anywhere and before
   any parameter is declared. (Ordering matters: constructing the
   factory library runs the v1.2.3 unflatten visitor, which builds
   the PCM-wave and category choice lists as a side effect.
   `namesWave()`/`namesCat()` therefore also append user entries
   watermark-style on later calls, so an early build can never
   freeze a factory-only list.)
2. The scan reads `Content/user/samples/` (via
   `mpc::contentPath("user/samples")`), takes `*.wav` files in
   sorted filename order, and decodes each into the shared sample
   pool as its own wave group (ids 92, 93, … after the 92 factory
   groups), through `SampleBank::add_user_wave()`. User views are
   checked first in `SampleBank::find()`; the groups are disjoint
   from the factory bank, and user waves resolve even if the
   factory bank file is missing.
3. **One WAV = one program** in a new category, **User Samples**
   (index 20; the factory category count stays 20), appended after
   the 926 factory programs as one contiguous block. The library
   tables (`lib_members_`, browse lists) include the user category
   only when files exist. With no files, every list, table and
   program is exactly v1.2.7's.
4. The user tone is a plain single-partial PCM tone: partial 1 on
   the sample's wave group, filter fully open, amp level 120,
   velocity sensitivity 30, on the category base (volume −6 dB,
   reverb send 10, Hall). **No new parameters** — the parameter
   count stays 871, and no control needed proving.
5. User names are de-duplicated against the factory library and
   each other in the constructor (`Name`, `Name 2`, …), after the
   scan and before any list reads them.
6. `Content/user/bank.pz08` behaviour is unchanged.

Implementation: `src/userwaves.h` (scan/decode/convert/install),
plus small deltas in `src/catalog.h` (user category constant),
`src/bank.h` (user wave storage + lookup), `src/tone.h` (choice
list appends), `src/engine.h` (voice trigger guard and PCM wave
clamp ranges), `src/PureZen.cpp` (constructor scan, program
registration, library membership, category resolution),
`src/product.h` (version 1.2.8).

## File contract

* Folder: `Content/user/samples/` inside the installed plugin
  folder. The release zip includes this folder empty (with a short
  README). If it is missing, create it yourself; the plugin does not
  create it at runtime. Files are picked up at plugin load; reload to
  refresh.
* Format: WAV (RIFF), PCM 16/24/32-bit integer or 32-bit float,
  mono or stereo. **Stereo is summed to mono** — the wave pool is
  mono. Any sample rate: converted to 44.1 kHz on load by linear
  interpolation, pitch-exact.
* Naming: the program name is the file name without extension,
  `_`/`-` become spaces, max 24 characters. A trailing note token
  (`_Eb3`, `_C4`, `_F#2`) sets the root note and is stripped from
  the name. Note names use **C3 = MIDI 60**. Default root is C3.
* Loops: an embedded `smpl` forward loop is honoured — the sample
  sustains while the note is held. Without loop points the sample
  is a one-shot; the amp envelope's decay stage is sized to the
  file's duration (envelope time law `envSec(t) = 0.0015 ·
  9000^(t/1023)` s, inverted), so files up to the ~27 s envelope
  ceiling ring out in full; longer one-shots are faded by the
  envelope tail.

## Measured limits

| Limit | Value |
|---|---|
| Files | 64 |
| Audio per file | 60 s (2,646,000 frames at 44.1 kHz; longer files load their first 60 s) |
| Total audio | 16,777,216 frames (≈380 s; 32 MiB as 16-bit mono) |
| File size on disk | 64 MiB |

Files past a limit, and files that fail to decode, are skipped
(the skip count is kept in `purezen::user::skipped()`).

## Proofs (this build)

Fixtures: seven WAVs of distinct content (440 Hz sine; seeded
noise; 24-bit 48 kHz 262 Hz; stereo 330/550 Hz; full-file `smpl`
loop at 220 Hz; float32 500 Hz; 155.56 Hz with `_Eb3` root token),
placed in `Content/user/samples/` and driven through the real
VST2 entry path (`effSetProgram`, `effProcessEvents`,
`processReplacing`) on both the native and the ARM64 builds.

* Enumeration: 933 programs (926 factory + 7 user, sorted order),
  871 parameters — identical on native and ARM64 (qemu).
* Pitch (dominant frequency of the sounding segment): sine
  440/880/220 Hz at notes 60/72/48; 48 kHz file renders at
  262 Hz at note 60 (no rate error); float file at 500 Hz;
  `_Eb3` file at 155.5 Hz at note 63 (its root), 131.3 Hz at
  note 60, 77.5 Hz at note 51.
* Stereo file: both 330 Hz and 550 Hz present in the mono render.
* Noise file: broadband render (no dominant tone).
* Looped file: still sounding at 220 Hz in the third second of a
  held note; ARM64 render peak/RMS match the native build
  (0.161889 / 0.0909).
* Factory regression: all 926 factory programs rendered against
  the shipped v1.2.7 engine (native battery, single instance per
  process — the form the device runs). 529/926 are bit-identical
  in a single pass; the remainder are the shipped engine's
  noise/analog programs, which the **unmodified** engine does not
  render bit-identically run-to-run either (measured: e.g.
  program 213 yields its canonical hash in 45/60 unmodified runs,
  with 15 distinct outlier hashes). For every program, the
  modified engine's canonical (modal) render equals the shipped
  engine's canonical render. Measured: 529/926 bit-identical in
  a single pass; every remaining program also differs between
  two runs of the unmodified engine (the noise family), with
  peaks/RMS inside the shipped engine's own run-to-run spread;
  and for the 44 programs that looked stable across two baseline
  runs yet differed once in the modified build, 10–40-run modal
  comparison across baseline / modified / modified+fixtures
  gives 44/44 modal-hash matches, with outlier hashes shared
  across builds (the shipped engine sporadically produces the
  same "different" hashes itself). The same holds with user
  fixtures present (no factory contamination). An ARM64 subset (35
  programs, qemu, shipped .so vs modified .so) shows identical
  peaks on 35/35.
* Repo test suite: every test that passes on the unmodified
  v1.2.7 source passes on this source; every failing check fails
  identically on the unmodified source (catalog 9, header readout
  6, header restore 13, user-bank roundtrip 2, purezen 5, skin
  labels 1, no-popup/qlinks 4 — all pre-existing). Four tests are
  fixture-blocked on historical build artifacts that do not exist
  on the build machine (chunk_compat, legacy_index,
  legacy_session, library_host).
* Package gates: version.xml 1.2.8.0 / uiversion 0.1.0.0;
  Q-Link bounds "0 0 0 0" (skins byte-identical to v1.2.7);
  LICENSE names Xen Plus / AC3 Technologies; GLIBC ceiling
  2.27 on both ARM slices, same as shipped. Package assembled by
  surgery on the verified v1.2.7 package: only the two engine
  binaries, plugin.json (version + description) and version.xml
  change, plus the README/INSTALL notes for this feature.

First load on a real MPC Live III remains the hardware proof.
