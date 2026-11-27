# Pure Zen v0.9.9 — Release notes

*AC3 Technologies · Pure Zen for MPC · 13 November 2026*

## What's new

**A hardware UI fix on v0.9.8.** The original 864 parameters plus the two display-only header readouts are unchanged (866, append-only). There are still 176 factory programs, and the factory sounds are bit-identical to v0.9.8 (and so to v0.9.7, v0.9.6 and v0.9.5). Projects saved with v0.5 through v0.9.8 still open. Q-Link assignments are unchanged from v0.9.4. The painted header version is taken from the plugin source and now reads v0.9.9.

**The touchscreen UI now includes the required `qlinkBoundsData` key on every tab.** A photograph of v0.9.8 on a real MPC showed the host chrome (TRACK Plugin 001, PLUGIN Pure Zen, PRESET Init Tone) correctly, with the whole plugin area a solid blue and none of the skin, pages, header or controls drawn. The official SDK says that if `TUI.json` exists but fails to parse — including a missing required key — the plugin still loads, but Program Edit shows no tabs at all, and the default 16-slider skin is not used. That matches the photograph. v0.9.8 omitted `qlinkBoundsData`, which §3.5 of `ui-reference.md` marks required on every tab. The official generator always writes it, and Acoustic Guitar, Santana and RI-7 all ship it. `validate.py` does not check for the key, which is why the desktop suite passed. This is the most likely cause; it can only be confirmed by loading v0.9.9 on the same MPC.

**FX auto-enable is unchanged.** Changing FX Type or FX Mix still turns the insert on. The remaining Type-only gap stays documented in the manual (section 26).

## Known limits

- **The left rail isn't tappable.** The PLAY / SOUND / FX labels on the left only show which page you're on. Use the function keys to switch pages.
- **A host that writes only a new FX Type**, never sends the FX switch, and is not inside a program or session load, still looks like a live Type edit and will turn the insert on.
- **This UI fix has not yet been confirmed on hardware.** Load v0.9.9 on the MPC and, if the screen is still blank, send a new photograph.

For full details, see section 28 of the manual. For what v0.9.8 added, see section 27 and `RELEASE-NOTES-v0.9.8.md`.
