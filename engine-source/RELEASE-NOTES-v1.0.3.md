# Pure Zen v1.0.3

A compatibility fix on v1.0.2. The factory library, audio and
parameters are unchanged.

## What's fixed

- Projects saved in v0.9.9 or earlier now always open on the saved
  program, even when audio is already running while the project
  loads. Before, the host's re-sent program number could sometimes
  land on a different program.
- Opening an old project after a v1.0.x project in the same plugin
  instance now maps its program correctly.
- A project file the plugin rejects no longer changes which program
  your next picks select.

## Compatibility

- Parameter IDs 0-867 are unchanged. Nothing was appended.
- Factory audio is bit-identical to v1.0.1 and v1.0.2.
- Sessions from v0.5 through v1.0.2 still load.
- FX Type still auto-switches its FX on (see MANUAL Section 26 for the
  documented Type-only gap).
- Licences stay CC0 or CC BY, with credits in Content/waves.

The touchscreen stays three pages: PLAY, SOUND and FX.
Q-Link assignments are unchanged (PLAY Q11 is Category, Q12 is Program).
