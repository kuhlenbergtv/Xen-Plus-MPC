# Xen Plus v1.3.5 — Xen+ rebrand finished

Wallace's order (Dec 9, 2026): the plugin still said **Zen+** — swap in an X.
Don't worry about old projects.

## What still said Zen+ (census of the shipped v1.3.4 package + repo)

- **The repo face preview** — `ui-source/Plugin Skins/studio-ui-preview.png`,
  the image at the top of the README — was the retired Zen+ face, wordmark
  and Z+ roundel. The headline remnant.
- **`ZenPlus-README.md`** at the repo root: titled "# Zen+".
- **`ui-source/README.md`**: titled "# Zen+ UI source".
- **README alt text**: the face image was captioned "Xenology — face".
- **Wave-bank provenance labels**: `Content/waves/MANIFEST.md` (11) and
  `pack_summary.txt` (10) called groups 82–91 the "Zen-Plus 500 Preset Bank";
  `plugin.json`'s description said "the Zen-Plus 500 SFZ bank".
- **Skin filenames**: `zenplus_keys.png` / `zenplus_keys_filmstrip.png`
  (the filmstrip is referenced by TUI.json).

## The swap

- README face preview replaced with the current shipped Xen Plus face
  (populated BASIC composite of the v1.3.4 package — the face itself already
  reads XEN PLUS; no plate pixel was changed or needed changing).
- `ZenPlus-README.md` → `XenPlus-README.md`, retitled Xen+; ui-source readme
  retitled; README alt text now "Xen Plus — face".
- Provenance labels and the plugin description now say **Xen-Plus 500**.
- Skin files renamed to `xenplus_keys.png` / `xenplus_keys_filmstrip.png`,
  TUI.json reference updated in lockstep (no binary references the names).
- Browser tile regenerated as the true centre-crop of the BASIC face
  (centre band of bg_studio, Lanczos to 270×110).
- Stamps: plugin.json 1.3.5, version.xml 1.3.5.0 (uiversion stays 0.1.0.0).

## Carried bit-for-bit / deliberately unchanged

- Both binaries and `bank.bin` are byte-identical to v1.3.4 — sound, the
  982-program / 22-category library and the Q-Link map do not move.
- **uid PuZn kept** — no uid change was ordered.
- Residues reported, not hidden: the bank's internal wave-group names
  (ZP500-*) are compiled into bank.bin; the engine's internal identifiers
  (PureZen class, purezen namespace) are compiled into the binaries. Both
  are the Syrus-precedent class — they close on any future rebuild, and
  neither is shown to the user. Upgrade notes in README/INSTALL/MANUAL that
  name the predecessor products (Xenology, Pure Zen) are retained — they
  instruct deleting those old folders and do not present this product as
  anything but Xen Plus. The ui-source folder remains the historical 1.2.3
  extraction (its readme says so); retired-design previews in ui-source and
  previews/ (Pure Zen / Zen+ era mockups) are design history, not the
  product's presentation, and are untouched.
