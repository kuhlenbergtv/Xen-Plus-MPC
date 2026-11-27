# Pure Zen v1.0.2

A compatibility fix on v1.0.1. The factory library, audio and
parameters are unchanged.

## What's fixed

- After a project saved in v0.9.9 or earlier loads, the old-to-new
  program remap is one-shot. It closes after 2 seconds, or when you
  pick another program, so later picks from the program list play
  the program that is shown.
- If the host re-sends the saved program number after audio has
  already started, the restored tone is kept and the attack matches
  a clean load.

## Compatibility

- Parameter IDs 0–867 are unchanged. Nothing was appended.
- Factory audio is bit-identical to v1.0.1, and to v0.9.9 when
  programs are matched by name.
- Sessions from v0.5 through v1.0.1 still load.
- FX Type still auto-switches its FX on. The Type-only gap is
  unchanged (see MANUAL §26).
- Licences stay CC0 or CC BY, with credits in Content/waves.

The touchscreen stays three pages: PLAY, SOUND and FX.
Q-Link assignments are unchanged (PLAY Q11 is Category, Q12 is Program).
