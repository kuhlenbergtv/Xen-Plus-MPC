# Pure Zen v1.1.1

Pure Zen v1.1.1 is a fix release for v1.1.0. Use it instead of v1.1.0.

## Fixes

- **Program menu.** In v1.1.0 the Program menu on the PLAY page still listed the original 176 names against 200 programs, so a pick from it could open a different program than the one shown, and programs 177–200 could not be reached from it. It now lists all 200 programs in order. A new build test checks that every on-screen menu has exactly as many labels as its parameter has choices.
- **Possible freeze.** Display updates are now sent after the plugin's internal program bookkeeping is released, so a host that holds a lock around program changes and display updates cannot deadlock with the audio thread.
- **Program pick after an old project.** After opening a project saved before v1.0.0, a program picked before the next audio block could be remapped a second time (for example 3 became 37). A host program pick now clears the pending project header.
- **DC offset.** DC is removed from the looped new waves added in v1.1.0 (groups 60–81), mostly affecting Pulse Strings and the PWM string, growl bass and drive guitar waves. Loop seams are unchanged.
- **Docs.** The zip now carries the v1.0.3, v1.1.0 and v1.1.1 release notes, and plugin.json and INSTALL list 200 programs.

## Compatibility

- Parameters are unchanged at 868. Q-Link assignments and the 3 pages are unchanged. The header reads v1.1.1.
- All 176 original programs render bit-identically to v1.0.3 and v0.9.9, and the original 1,169 waves are byte-for-byte unchanged.
- Old projects (v0.9.9 and earlier, v1.0.x and v1.1.0) open on the right program and keep their waves.
- **Automation note:** the Program menu (176 to 200) and the PCM wave menus (60 to 82) grew in v1.1.0. Saved projects restore by stored value and are unaffected, but host automation lanes or parameter-only snapshots recorded on those menus in v1.0.x point at different entries now and should be re-recorded.
