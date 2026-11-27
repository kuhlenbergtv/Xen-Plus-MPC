# Xenology Recovery Validation — Verdict

**Question:** can the shipped Xenology engine's 426 factory programs be read back
exactly, by re-deriving the known v1.2.0 programs from the shipped binary and
matching them against the v1.2.0 source?

**Verdict: YES — in normalised space the readback is bit-exact, proven on all
296 known programs (246,568 / 246,568 tone values, zero mismatches). Plain-space
inversion is exact for all but 70 values (99.97%), and the 70 exceptions are
characterised precisely below: they sit at 11 wide-range float indices where the
normalised float32 is inherently many-to-one; the true plain value is always
within ±16 ulp of the naive inverse and always among a small (2–32) candidate
set that re-normalises to the exact readback.**

All work in `~/workspace/xenology-convert/recovery/`. Neither
`~/workspace/purezen-mpc-repo` nor any shipped package was modified.

## Tools & dumps

| File | What |
|---|---|
| `dump_tool.cpp` (+ `build.sh`) | Precision variant of `tools/near_dups_dump.cpp`: dumps **all** `numParams` values at `%.9g` (float32 round-trip exact). Modes: default (select via `effSetProgram`), `--viabrowse` (select via param 866), `--cross <list>` (selection-method cross-validation). Built native (`g++`) and aarch64 (`aarch64-linux-gnu-g++-13`), the latter run under `qemu-aarch64-static -L /usr/aarch64-linux-gnu` with the v125 package folder as CWD. |
| `dump_v120_native.tsv` | v1.2.0 native `pure-zen.so`: 296 rows × (index, name, 869 values) |
| `dump_shipped_arm64.tsv` | Shipped `pure-zen-arm64.so` (v125 package): 426 rows × (index, name, 871 values) |
| `dump_shipped_arm64_viabrowse.tsv` | Same, selected via param 866 (cross-check) |
| `source_flat_dump.cpp` → `source_flat.tsv` | v1.2.0 source `factory()`: 296 rows × (index, name, cat_index, 833 `flatten()` PLAIN values) |
| `param_defs.tsv` | 833 rows: flat index, parameter id, kind, min, max, nchoices — recording visitor run over `visitParams, visitEditPartial, visitV06, visitEditV06, visitV08` in `flatten()`'s exact order |
| `analyze.py`, `analysis_output.txt`, `cross_native.txt`, `cross_shipped.txt` | Analysis script and raw evidence |

## Program counts

| Source | Programs | Params |
|---|---|---|
| v1.2.0 native .so | **296** | 869 |
| Shipped arm64 .so (v1.2.5 pkg) | **426** | 871 |
| v1.2.0 source `factory()` | **296** | 833 flattened tone values |

The shipped engine's 2 extra params (869, 870) are append-only v1.2.5 additions,
not program data: across all 426 programs they are constant (869 = 0.5, 870 = 0).

## Selection method — cross-validated (the rebuild's caution addressed)

The rebuild harness saw every program name as "Init Tone" and selected via
param 866 (`browse_prog`, normalised k/425). That enumeration artefact does
**not** reproduce here: with `effSetProgram`, `effGetProgramName` returns the
correct distinct name for every program in both binaries.

Cross-validation (`--cross`, programs 0,1,2,100,200,295/300,425; plus full
426-row dumps by both methods):

- **Tone params 0..832 are identical between the two methods** for every
  program, with one explained exception (next bullet). The **only** systematic
  difference is param 866 itself: under `effSetProgram` its readback **lags by
  one selection** (it shows the previously selected program's normalised index;
  e.g. after selecting 100 following 1, it reads 1/425). Under browse-selection
  it reads the just-set value. This lag is a display-sync artefact, not a tone
  difference.
- **Browse-selection has a silent failure at program 0**: setting param 866 to
  0.0 when the plugin powers on already at program 0 changes nothing, so no
  load is triggered and the readback is the power-on default tone, not factory
  program 0. The full dumps differ in exactly 4 cells, all in program 0:
  idx 1 `rev_send` (0.125984251 vs 0.188976377), idx 72 `p1_cutoff` and
  idx 314 `e_cutoff` (0.801564038 vs 0.782013714), idx 293 `e_sw` (1 vs 0) —
  the default `ToneParams` vs the stored "Init Tone" preset.
- **Header readouts (params 864 `hdr_prog_name` / 865 `hdr_prog_num`) read 0 in
  this mock-host harness on both binaries**, even after a successful selection
  whose name and tone are verifiably correct — they are display readouts driven
  outside `effSetProgram` in this host setup, so they cannot confirm selection
  here. Selection is instead confirmed by `effGetProgramName` (correct per
  program) and, decisively, by the bit-exact tone match against source below.

**Method used for the deliverable dumps: `effSetProgram` — provably loads the
intended program, no exceptions.**

## Name alignment

- Native .so names == source `factory()` names, **same order, 296/296**.
- All **296** source names are present in the shipped binary, **at the identical
  indices** (296/296). No source name is missing from shipped (the 4
  `kRemovedV113` names are already excluded from `factory()` itself).
- Shipped-only programs: **130**, occupying indices **296..425** contiguously,
  in shipped order (also in `shipped_only_names.txt`):

  296 Cedar Upright · 297 Linen Grand · 298 Quiet Hammers · 299 Room Tone Piano ·
  300 Soft Felt Keys · 301 Copper Tines · 302 Velvet Reed EP · 303 Porch Suitcase ·
  304 FM Candlelight · 305 Dusty EP · 306 Chapel Drawbars · 307 Wheelhouse Jazz ·
  308 Soft Rotorline · 309 Sunday Pipes · 310 Warm Perc Organ · 311 Mosslight Pad ·
  312 Slow Glass · 313 Velvet Current · 314 Dawn Chorus Pad · 315 Blue Orchard ·
  316 Silver Circuit · 317 Neon Quill · 318 Brass Voltage · 319 Glass Relay ·
  320 Night Driver · 321 Deep Cedar · 322 Roundabout Bass · 323 Soft Current Bass ·
  324 Submarine Room · 325 Rubber Current · 326 Pale Ensemble · 327 Cello Window ·
  328 Pizzicato Haze · 329 Long Bow Room · 330 Silver Spiccato · 331 Muted Horizon ·
  332 Copper Horns · 333 Brass Lantern · 334 Low Parade · 335 Bright Section ·
  336 Clean Porch · 337 Hollow Wire · 338 Jazz Cedar · 339 Drive Lantern ·
  340 Strumstick Glow · 341 Glass Orchard Bell · 342 Bronze Raindrop ·
  343 Little Marimba · 344 Moonlit Chimes · 345 Crystal Vessel · 346 Pulse Arcade ·
  347 Copper Steps · 348 Neon Ladder · 349 Orbit Runner · 350 Glass Arpeggio ·
  351 Pocket Voltage · 352 Clock Bloom · 353 Stairwell · 354 Prism Engine ·
  355 Night Circuit · 356 Heartbeat Sub · 357 Rubber Pulse · 358 Low Voltage ·
  359 Bass Sequence · 360 Deep Clock · 361 After Hours Bass · 362 Sidechain Ghost ·
  363 Round Trip · 364 Pulse Anchor · 365 Sub Steps · 366 Motion Index ·
  367 Square Sequence · 368 Signal Steps · 369 Prism Clock · 370 Velocity Garden ·
  371 Static Runner · 372 Blue Circuit · 373 Phase Ladder · 374 Digital Current ·
  375 Pattern Relay · 376 Breathing Grid · 377 Cloud Sequence · 378 Slow Strobe ·
  379 Lunar Steps · 380 Soft Machine · 381 Drift Clock · 382 Aurora Gate ·
  383 Tidal Pattern · 384 Quiet Motion · 385 Skyline Pulse · 386 Gate Runner ·
  387 Fast Voltage · 388 Edge Sequence · 389 Cinder Steps · 390 Flash Circuit ·
  391 Rapid Current · 392 Bright Stairs · 393 Glass Gate · 394 Spark Pattern ·
  395 Arc Sequence · 396 Night Message · 397 Blue Hour Haze · 398 Afterhours Glass ·
  399 Slow Reply · 400 Last Light Choir · 401 Wet Pavement · 402 Violet Room ·
  403 Faded Signal · 404 Quiet Distance · 405 Long Way Home · 406 Downpour Pad ·
  407 Dimmed Neon · 408 Velvet Rain · 409 Soft Arrival · 410 Past Midnight ·
  411 Low Motion · 412 Velvet Sub · 413 Night Shift 808 · 414 Blue Hour Bass ·
  415 Slow Roll · 416 Low Reply · 417 Deep Conversation · 418 Afterhours Weight ·
  419 Soft Pressure · 420 City Pulse · 421 Muted 808 · 422 Dark Sugar ·
  423 Low Key · 424 Late Ride · 425 Subtle Intent

## Exact-match statistics (shared 296 programs, matched by name = by index)

**Shipped readback vs native-.so readback** (same tool, same normalised space):

- Tone indices 0..832: **296/296 programs fully exact; 246,568/246,568 values
  exact; max abs delta = 0.**
- All common params 0..868: **296/296 programs fully exact; 257,224/257,224
  values exact; max abs delta = 0.** (Param 866's lag is identical in both
  dumps because both were taken in the same selection sequence.)
- Mismatch census: **no param index ever mismatches.**

**Normalisation formula** (from `~/workspace/glue-v1018/sdk/framework/mpc_plugin.h`,
`Param::toNormalised` / `toPlain`): PureZen's `Declare` visitor only ever calls
`floatParam / intParam / boolParam / choiceParam`, all with **skew = 1 and
logarithmic = false** — there are no non-linear curves anywhere in the tone
parameter set. Per kind: Float/Int → `clamp((plain − min)/(max − min))`;
Bool → `plain ≥ 0.5`; Choice → `plain/(nchoices − 1)`.

**Shipped readback vs source `flatten()` converted with that formula**
(float32 arithmetic emulated step-for-step):

- **296/296 programs fully exact; 246,568/246,568 values exact; max abs
  delta = 0.** (Native readback vs source conversion: identically 100%.)
- This proves the conversion is lossless in the forward direction and that the
  shipped binary's stored data for the known 296 is exactly the v1.2.0 source
  data — no drift between v1.2.0 and the shipped v1.2.5 for shared programs.

## Plain-space inversion — the one caveat, precisely characterised

Applying the inverse formula (`toPlain`) to the shipped normalised readback and
comparing against source plain values:

- **246,498/246,568 values (99.97%) invert exactly; 261/296 programs are fully
  exact in plain space.** 70 values in 35 programs differ, max abs delta
  **7.63e-06** (2⁻¹⁷), at exactly **11 float indices**, all wide-range
  per-partial depths:

  | idx | id | range | | idx | id | range |
  |---|---|---|---|---|---|---|
  | 62 | p1_fine | −50..50 | | 304 | e_fine | −50..50 |
  | 81 | p1_flt_vs | −100..100 | | 323 | e_flt_vs | −100..100 |
  | 93 | p1_lfo1_pitch | −100..100 | | 335 | e_lfo1_pitch | −100..100 |
  | 95 | p1_lfo1_amp | −100..100 | | 337 | e_lfo1_amp | −100..100 |
  | 115 | p2_fine | −50..50 | | 135 | p2_amp_level | 0..127 |
  | 146 | p2_lfo1_pitch | −100..100 | | | | |

- Cause: for these ranges the float32 normalised grid is coarser than the
  float32 plain grid, so normalisation is many-to-one. For every one of the 70
  cells, the true source plain **is** among the float32 candidates that
  re-normalise to the exact readback (candidate sets of size 2–32, true value
  within ±16 ulp of the naive inverse). The known true values are round
  author-chosen numbers (e.g. exactly 3, exactly 20, where the naive inverse
  gives 2.99999619 / 20.0000076), so a snap-to-simple-value choice inside the
  candidate set would recover them — but that last step is inference from the
  candidate set, not a bit-proof.
- All Int/Bool/Choice indices invert exactly by construction (rounding in
  `toPlain`), confirmed by the census: zero mismatches outside the 11 float
  indices above.

## Bottom line

**Readback via `effSetProgram` + `getParameter` at %.9g is an exact recovery
channel for the factory programs in normalised space — bit-exact after float
parsing, proven end-to-end on all 296 known programs against both the native
build and the source.** The shipped binary contains the v1.2.0 library
unchanged at indices 0..295 and the 130 v1.2.3-only programs appended at
296..425; their normalised vectors in `dump_shipped_arm64.tsv` are therefore
exact. Converting those 130 back to plain `ToneParams` values will be exact
except possibly at the 11 wide-range float indices listed above, where each
affected value is pinned to a 2–32-member float32 candidate set (≤16 ulp wide,
≤7.63e-06 absolute) and the author-style round value in that set is the
recoverable answer.
