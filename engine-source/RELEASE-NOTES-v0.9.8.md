# Pure Zen v0.9.8 — Release notes

*AC3 Technologies · Pure Zen for MPC · 13 November 2026*

## What's new

**A small header fix on v0.9.7.** The original 864 parameters plus the two display-only header readouts are unchanged (866, append-only). There are still 176 factory programs, and the factory sounds are bit-identical to v0.9.7 (and so to v0.9.6 and v0.9.5). Projects saved with v0.5 through v0.9.7 still open. Q-Link assignments are unchanged from v0.9.4. The painted header version is taken from the plugin source and now reads v0.9.8.

**A session without a saved user-slot name no longer leaves a stale name in the header.** In v0.9.7, if you had just loaded a user slot (so the header showed, for example, “User 4”) and then restored a session of the same program that was not saved after Load User, the sound came back correctly but the header could keep saying “User 4”. In v0.9.8 that name is cleared, and the factory program name is shown instead. A session that was saved after Load User still brings the slot name back, as in v0.9.7.

**FX auto-enable is unchanged.** Changing FX Type or FX Mix still turns the insert on. The remaining Type-only gap stays documented in the manual (section 26).

## Known limits

- **The left rail isn't tappable.** The PLAY / SOUND / FX labels on the left only show which page you're on. Use the function keys to switch pages.
- **A host that writes only a new FX Type**, never sends the FX switch, and is not inside a program or session load, still looks like a live Type edit and will turn the insert on.

For full details, see section 27 of the manual. For what v0.9.7 added, see section 26 and `RELEASE-NOTES-v0.9.7.md`.
