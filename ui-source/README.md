# Zen+ UI source (MPC Live III)

GitHub-ready **UI skin assets and configuration**, extracted from the original Xen Plus 1.2.3 MPC package. This is **not** the C/C++ source of the closed-source plugin. No binary plugin code or sound bank is included.

## Contents
- `Plugin Skins/TUI.json`: original, unchanged touchscreen layout.
- `Plugin Skins/Q-Links.json`: one proposed Program Mode mapping fix: Q-Link 13 parameter 0 -> 12. This is inferred from the sequential pattern and **not hardware verified**.
- `Plugin Skins/*.png`: original UI images and sprites, unchanged.
- `reference/Q-Links.original.json`: original mapping for rollback.
- `reference/Q-Link-13.patch`: text diff of the one proposed change.

## Install
Back up the installed `Plugin Skins` folder. Copy the contents of this repository's `Plugin Skins` directory into the matching `AC3 Technologies - VST - Xen Plus/Plugin Skins/` directory, preserving filenames. Restart the plugin. For the safest minimal change, replace only `Q-Links.json`. To revert, copy `reference/Q-Links.original.json` back as `Plugin Skins/Q-Links.json`.

## Scope and limitations
The visual UI was not redesigned. Q-Link 13's intended assignment has not been confirmed against the DSP parameter specification or physical MPC hardware. The source ZIP does not provide buildable ARM plugin source. It does not solve the missing `bank.bin` problem. Before publishing original artwork, verify that you have the rights to distribute it.
