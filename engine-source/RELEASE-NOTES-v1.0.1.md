# Pure Zen v1.0.1

A compatibility fix on v1.0.0. The factory library, audio and
parameters are unchanged.

## What's fixed

- Projects saved in v0.9.9 and earlier map their old program number
  onto the 20-category list by name. The header and the Program menu
  show the right program. If the host re-sends the saved program
  number, the already-restored sound is kept and the right program
  stays selected.
- The official bit-identity test now starts each program from a
  clean instance, so a previous program's reverb tail cannot leak
  into the next render.

## Compatibility

- Parameter IDs 0–867 are unchanged. Nothing was appended.
- Factory audio is bit-identical to v1.0.0, and to v0.9.9 when
  programs are matched by name.
- Sessions from v0.5 through v1.0.0 still load. A v1.0.0 session is
  already in the new order and is not remapped.
- FX Type still auto-switches its FX on. The Type-only gap is
  unchanged (see MANUAL §26).
- Licences stay CC0 or CC BY, with credits in Content/waves.

The touchscreen stays three pages: PLAY, SOUND and FX.
