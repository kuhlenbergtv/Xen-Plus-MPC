# Xenology wave-ROM bank — v1.2.5 rebuild record

The original `Content/waves/bank.bin` (1,632 waves / 82 groups,
232,894,280 bytes) was lost. For v1.2.5 the bank was rebuilt from the
same open sample libraries with the same packer (`pack_waves.py` base
pack + `append_waves.py` v1.1.0 append, both in this folder;
`verify_bank.py` is the parse-back checker, `render_meridian.py` the
AC3 synthesis renderer for groups 51-59 and the re-rendered 64-74).

## Sources (all CC0 / CC BY, see the package ATTRIBUTION.md)
- FreePats Upright Piano KW (CC0) — group 0
- Salamander Grand Piano, Alexander Holm (CC BY 3.0) — group 1
- Meta Open Sound steel guitar (CC0) — group 2
- VSCO-2-CE (CC0, Versilian Studios) — groups 3-50 selections
- VCSL (CC0, Versilian Studios) — groups 3-50 selections
- AC3 Technologies original synthesis (Meridian engine) — groups 51-59, 64-74
- Karoryfer Fashionbass (CC0) — group 60
- FreePats FSBS guitars + Synth Brass (CC0) — groups 61-63, 75
- AKWF single cycles, Kristoffer Ekstrand (CC0) — groups 76-81

## Verification (parse-back vs the shipped v1.2.4 manifest/summaries)
- Header PZBN001, 44.1 kHz mono, 1,632 waves, offsets cumulative, index
  padding zero, 0 bad loops.
- Per-group wave counts: 82 of 82 exact.
- Base wave selection vs the shipped MANIFEST: 1,049 of 1,169 identical.
  All differences are in group 1 (Grand Piano): the packer revision that
  built the original bank thinned Salamander's 16 velocity layers per
  note differently (the shipped manifest even pairs the soft v4 layer
  with velocity 102-117 at some roots); the rebuilt mapping is monotonic
  in velocity. Same roots, same source pool.
- Frame counts: 1,038 of 1,169 exact; 11 waves drift (max 32,409 frames,
  ~0.73 s — current VCSL harp files differ in length from the originals).
- 24 waves peak under 0.02: all are softest velocity layers of their
  instruments (source peaks spot-verified -41.5 / -40.6 / -28.3 dBFS).
  Faithful to the recordings, left as-is.
- Rebuilt bank: 232,406,424 bytes, sha256
  463800de21afed319190eb85821032b5c63b336677351757156a9d6722826c37
  (original: 232,894,280 bytes).

## Engine acceptance (packaged v1.2.4 arm64 engine, mock VST2 host, qemu)
34 factory programs rendered with and without the rebuilt bank in
`Content/waves/`: 23 render differently with the bank present — every
one of them PCM/sample-based — and every pure virtual-analog program
renders bit-identically either way. All bank renders non-silent. The
engine loads the rebuilt bank and sample programs play the samples
instead of the built-in VA fallback. First load on a Live III is the
hardware proof.
