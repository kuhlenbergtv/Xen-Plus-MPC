# Pure Zen v0.9.7 — Release notes

*AC3 Technologies · Pure Zen for MPC · 13 November 2026*

## What's new

**A small UI and docs release on v0.9.6.** The original 864 parameters plus the two display-only header readouts are unchanged (866, append-only). There are still 176 factory programs, and the factory sounds are bit-identical to v0.9.6 (and to v0.9.5). Projects saved with v0.5 through v0.9.6 still open. Q-Link assignments are unchanged from v0.9.4.

**The header follows a restored session, and Load User shows the slot name.** If a v0.9.6 or v0.9.7 session chunk is restored without a separate program-index call, the header now moves to the saved program, and any edits in that chunk are kept. A v0.9.5 session still needs the host to set the program, because those chunks do not have the header params. After Load User, the header name is the slot’s name (for example “User 4”) when the slot has one; the number still follows the current factory program. A session saved after Load User also brings that name back on restore. The painted header version is taken from the plugin source so it cannot drift from the build.

**Q-Link captions are on the touchscreen.** Each on-screen control now shows its Screen-Mode Q-Link index (Q13, Q9, and so on) as a small muted label. The MPC firmware does not draw these itself; the skin paints them. Program/Track Q-Link mode is still the host’s own display.

**Two known limits from v0.9.6 could not be closed**, because the SDK does not support them:

- **The left rail still isn’t tappable.** TUI actions cannot switch function-key tabs, and the plugin has no way to tell the host to change page. Use the function keys. PART 1–4 on the SOUND rail still work, because those are ordinary parameter buttons.
- **A host that writes only a new FX Type**, never sends the FX switch, and is not inside a program or session load, will still turn the insert on. The plugin cannot tell that write from a real screen or Q-Link edit: both arrive as the same parameter write, and the touchscreen and Q-Links are drawn by the MPC, not by the plugin. Closing the gap without a timing guess would mean turning off auto-enable for live edits too. The v0.9.6 same-value skip and 50 ms hold stay as they are.

## Known limits

- **The left rail isn't tappable.** The PLAY / SOUND / FX labels on the left only show which page you're on. Use the function keys to switch pages.
- **A host that writes only a new FX Type**, never sends the FX switch, and is not inside a program or session load, still looks like a live Type edit and will turn the insert on.
- **Not yet tested on MPC hardware.** This release was checked on desktop only.

For full details, see section 26 of the manual. For what v0.9.6 added, see section 25 and `RELEASE-NOTES-v0.9.6.md`.
