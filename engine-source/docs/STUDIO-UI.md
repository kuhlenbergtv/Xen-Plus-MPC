# Xen Plus STUDIO screen

The approved visual concept mockup (assets/approved-studio-mockup.png) was removed in v1.2.11 because it still showed the previous product name.
The MPC skin is an original 1280x628 adaptation for the host surface. It uses
three working panels, a four-part selector, 18 live edit controls, and eight
on-screen controls bound to the same parameters as the Screen Mode Q-Links.

Regenerate the skin with:

```sh
MPC_SDK=/path/to/mpc-plugin-builder-sdk python3 tools/make_skins.py
```

This writes `skins/TUI.json`, `skins/Q-Links.json`, `skins/bg_studio.png`, the
live partial-button assets, and `skins/studio-ui-preview.png`. The 18 editor
controls map to oscillator, filter, amp envelope, LFO and effect parameters;
the eight Screen Mode Q-Links map to cutoff, resonance, attack, release, LFO 1
rate and depth, FX mix, and reverb time. The selected partial buttons write
parameter 17. Program name and quality are live labels.
