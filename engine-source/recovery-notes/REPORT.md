# Xenology v1.2.6 (Zen-Plus 500 conversion) — BLOCKED, no ship

Date: Nov 26–27, 2026. Order: Wallace, Nov 26 ~19:22 CST — "Convert it
into Xenology programs once the bank rebuild lands." Prerequisite met
(v1.2.5 shipped Nov 26 ~20:25 CST, target dc3e0ae3…, asset sha256
0960859a… — the fresh download used as base here verifies byte-exact).

## The blocker (one sentence)
Xenology's factory programs are compiled into the engine binary, and
the v1.2.3 engine source that built the shipped 426-program engine is
not on this machine or on GitHub — so 500 programs cannot be added by
package surgery, and rebuilding from the only local source (v1.2.0,
296 programs) would silently delete 130 of Wallace's programs and
break the "existing 426 render bit-identically" requirement.

## Evidence
- Programs are code, not data: in the engine source, the factory
  library is a `std::vector<FactoryPreset>` built at startup by
  generator functions (makeFactory / makeFactoryV110 /
  makeFactoryV120 in src/presets.h + presets_v120.h). The package
  contains no program-data file; the only external program file the
  engine reads is Content/user/bank.pz08 — the on-device USER bank
  (user-saved slots loaded over the current program via the Load User
  parameter), which neither extends the factory program count nor
  carries factory categories.
- The shipped engine reports numPrograms = 426 (rebuild acceptance
  probe against the packaged .so, Nov 26).
- The only local engine source (~/workspace/purezen-mpc-repo, also
  Wallace's PureZen-STUDIO-source upload of Nov 19) is v1.2.0:
  factory() = 200 − 4 removed + 100 = 296 programs.
- The shipped .so contains program names that exist nowhere in the
  v1.2.0 source — e.g. "After Hours Bass", "Blue Hour Bass",
  "Folded Bass", "Arc Sequence", "Cloud Sequence" (the v1.2.3
  additions: 15 pads, 15 melodic basses, 50 presets, 50 sequences per
  the v1.2.5 plugin.json). All 339 multiword v1.2.0 names ARE present
  — v1.2.3 is a later, larger source revision.
- GitHub kuhlenbergtv/Zen-Plus (checked live): main branch only;
  contents are README files, bank-rebuild/, ui-source/ and the
  v1.2.3 package zip. No src/ anywhere.
- This matches the standing record: the v1.2.3 engine source exists
  only on Wallace's build machine.

## What IS done (prepared, verified, in ~/workspace/xenology-convert/)
- Base verified: live v1.2.5 asset, 167,233,786 B, sha256 0960859a…
- Source bank fully parsed and validated (work/sfz_parsed.json):
  500/500 presets, uniform region template, loop data consistent,
  no names >24 chars, no duplicates.
- Waves DONE: work/adapt_append.py appends groups 82–91 (100 waves)
  to the v1.2.5 bank → 1,732 waves / 92 groups; parse-back proves the
  old 1,632 records + PCM byte-identical and the new PCM
  byte-identical to the source WAVs (work/bank_v126.bin, sha256
  feeaf588…, reproducible from the script).
- Programs GENERATED: work/presets_zp500.h — makeFactoryZP500() with
  all 500 programs in SFZ-native units and engine-curve conversions;
  syntax/range validated (500 build, 0 violations). Mapping,
  category rule, companion source changes and unmapped settings are
  documented in CONVERSION-NOTES.md.
- NOT done and not faked: engine rebuild, engine acceptance renders,
  package surgery, release. None can start without the source.

## To unblock (any one of these)
1. Wallace uploads the v1.2.3 (or later) Xenology engine source from
   his build machine — the src/ tree that built the shipped .so.
   Then: drop in presets_zp500.h + companion changes, rebuild,
   prove the 426 render bit-identically against v1.2.5, acceptance-
   render new programs across all 10 categories, surgery-ship
   v1.2.6 with the extended bank already prepared here.
2. Or Wallace's explicit word to accept a different product shape
   (e.g. shipping the 100 waves + programs as an SFZ Studio bank
   instead — the SFZ set already plays there natively).

Shipped list: unchanged (no release made).
