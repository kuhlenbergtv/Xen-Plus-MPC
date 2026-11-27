# Pure Zen v1.1.2

Pure Zen v1.1.2 fixes the empty pop-up menus. Use it instead of v1.1.1.

## Fix: pop-up menus open with nothing in them

- **The cause.** Up to v1.1.1, tapping or pressing Enter on the **Program**, **Category** (PLAY) and **M1 Preset** (FX) fields opened the MPC's own built-in menu (MenuOverlay). The MPC fills that menu only for Akai's internal instruments. For an external VST2 plugin it never asks the plugin for its choices, so the menu always opens empty. This was measured on MPC hardware by the open-mpc project. Adding all 200 names to the skin in v1.1.1 could not fix it, because the MPC does not read those names for that menu.
- **The fix.** Pure Zen now draws these lists itself. Tap a field (or press Enter on it) and a full-screen list opens with every choice as a button. The current choice is lit. Tap a choice to select it, and the list closes. Tap **X** (top right) to close without changing anything. Tapping the choice that is already lit changes nothing, so use X.
  - **Program** lists all 200 programs over four pages (1-50, 51-100, 101-150 and 151-200). It opens on the page that holds the current program. Use the page buttons at the top to switch pages.
  - **Category** lists all 20 categories, and **M1 Preset** lists all 70 presets.
  - Opening one list closes any other. A project saved while a list is open always reopens with every list closed.
  - Q-Links still step these three values. Turning one while its list is open closes the list.

## Compatibility

- Parameters 0–867 are unchanged in order, ID and range. v1.1.2 adds 4 UI-only parameters at the end (868 Program List, 869 Program Page, 870 Category List, 871 M1 Preset List), so the total is now 872. These 4 can't be automated, aren't in any program and don't affect the sound.
- Programs, waves, Q-Link assignments and the 3 pages are unchanged. The header reads v1.1.2.
- All 176 original programs still render bit-identically to v0.9.9. Projects and user banks from v0.5 through v1.1.1 load as before.

## Tests

- New `tools/popup_test.py` acts as the MPC host. For each menu field it checks that a tap opens a list. It then checks that the list shows every choice exactly once, with the same label the plugin reports, that a pick sets that choice and closes the list (the plugin reports the close to the host), that X closes the list, that only one list is open at a time, and that a saved project reopens with all lists closed. On the v1.1.1 skin it fails on all 3 fields ("opens the MPC MenuOverlay … 0 items"). On v1.1.2 every check passes.
- The full desktop suite passes (16 test programs, including bit-identical renders, chunk compatibility from v0.5, the legacy session test and the soak).
- These tests ran on a desktop host simulator, not on an MPC.
