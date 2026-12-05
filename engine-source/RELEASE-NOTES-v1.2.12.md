# Xen Plus v1.2.12 — help files in the plugin folder

v1.2.12 is a documentation and packaging update. The sound, the 926 factory
programs, every parameter, the plugin ID (`PuZn`) and the touchscreen are
unchanged from v1.2.11.

## What's new
- The install notes (`INSTALL.txt`), user manual (`MANUAL.md`), effects
  guide (`FX_GUIDE.md`), library notes (`LIBRARY.md`) and user-sample notes
  (`SAMPLE-LOADING.md`) now ship inside the plugin folder.
  `tools/pack_mpc_release.py` copies them into a release zip.
- The install notes, readme and manual give the real wave-ROM bank size:
  about 234 MB (`Content/waves/bank.bin`, 244,859,320 bytes).
- The zip includes `Content/user/samples` with a short readme. Drop your
  own WAV files there and reload Xen Plus; if the folder is missing, create
  it yourself (the plugin does not create it at runtime).
- The manual describes the current pages: BROWSE, BASIC (section title
  TONE), FX and PARTIALS. Every on-screen control was checked against the
  skin.

## Install
Upgrading from Xenology / Pure Zen: delete the old plugin folder
(`AC3 Technologies - VST - XENOLOGY` or `AC3 Technologies - VST - Pure Zen`)
from `VST2 Plugins` first. The plugin ID is unchanged, so existing projects
still load. Move any WAVs from the old folder's `Content/user/samples` into
the new folder.

Unzip into a folder named exactly `VST2 Plugins`, then restart the MPC with
External Plugin Support enabled (Preferences → Enhancements).

## QA
- SDK validator (`tools/validate.py`): 0 errors, 0 warnings; name, manufacturer and uid in plugin.json match the binary; `uiversion` is unchanged at 0.1.0.0.
- `tools/check_xenplus_skin.py` against the v1.2.10 skin: 0 failures. The skin is unchanged from v1.2.11.
- Parameter dump (host_sim `dump`): 871 parameters and 926 program names identical to the same-toolchain v1.2.11 rebuild; only `version` (1211 -> 1212) differs. Plugin ID `PuZn`.
- Build: `python3 tools/build.py engine-source --target all` (stock SDK framework at `/workspace/scratch/mpc-sdk`, zig 0.17.0).
- arm32 vs a same-toolchain rebuild of v1.2.11: one byte, the version immediate 1211 -> 1212.
- arm64 vs that same rebuild: the version constant (and a 4-byte rodata layout shift from interned 1212); parameter dump otherwise identical. Not run-to-run engine changes.
- `Content/waves/bank.bin` sha256 is unchanged from v1.2.11: `feeaf58824fc8144141514a69c7b0e8c1385a14c70bc2daccf0a9fee7bce3750`.

**Binary SHA-256:**

- xen-plus-arm32.so `4ceb182d9d6bdd6bf2899008511953bf3592110d6072257287f5a38b64a3a626`
- xen-plus-arm64.so `681252a4eae799e9c1fd0c19dc0fa35809d93efcf37f0dd4af2bd2ca7b8df9af`
