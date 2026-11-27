# Pure Zen v0.9.6 — Release notes

*AC3 Technologies · Pure Zen for MPC · 13 November 2026*

## What's new

**A fix-only release, plus a live header.** Pure Zen v0.9.6 sits on v0.9.5. The original 864 parameters are unchanged (append-only), two display-only readouts were added at the end, and there are still 176 factory programs. The factory sounds are the same as in v0.9.5. Projects saved with v0.5 through v0.9.5 still open. The charcoal three-page editor and the MFX level fixes from v0.9.5 are unchanged.

**The program name and number in the header now update.** "Init Tone" and "PROGRAM 001 / 176" are no longer painted into the background. They are live Labels, bound to two new display-only parameters: **Prog Name** (864) and **Prog Num** (865). They are not automatable, and they have new ids, so a v0.9.5 session still loads.

**User slots keep their kit keys and LFO steps.** Saving a user slot now stores that slot’s own kit-key and LFO-step tables in the bank file, in a new section at the end. After a restart, loading that slot brings those tables back. Banks you saved in v0.9.5 or earlier still load: the plugin copies the one shared dump those files had into every used slot, which is the best those older files can do.

**FX no longer turns itself on when a session is recalled one parameter at a time.** In v0.9.5, a host that wrote the FX switch, then Type, then Mix, a few milliseconds apart and without the plugin’s loading flag, turned the insert on for 170 of the 176 factory programs. v0.9.6 ignores a Type or Mix write that is only repeating the value already there, and after an explicit FX-switch write it waits 50 ms (extended by any further parameter writes in the same walk) before it will couple Type or Mix to the switch. Turning Type or Mix yourself, from the screen or a Q-Link, still turns the insert on or off as before. The 50 ms wait is kept because the plugin cannot tell a knob or screen edit from a host recall: both arrive as the same parameter write.

**Docs.** The SOUND page description now matches the screen (PART 1–4 buttons, not a Partial knob). The effects guide’s Output and Drive figures were recomputed from the code’s own display formatter (Broken Radio’s Output of 0.61 is −2.0 dB). The v0.9.5 manual correction (programs on the trimmed effects are quieter by up to about 7 dB) and the v0.9.5 release notes are in this zip.

## Known limits

- **The left rail isn't tappable.** The PLAY / SOUND / FX labels on the left only show which page you're on. Use the function keys to switch pages. Q-Link captions are not painted on the device UI.
- **A host that writes only a new FX Type**, never sends the FX switch, and is not inside a program or session load, still looks like a live Type edit and will turn the insert on.
- **Not yet tested on MPC hardware.** This release was checked on desktop only.

For full details, see section 25 of the manual. For what v0.9.5 added, see section 24 and `RELEASE-NOTES-v0.9.5.md`.
