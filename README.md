# Xenology

**AC3 Technologies MPC synthesizer plugin**

Xenology is a sound library and instrument plugin for the Akai MPC plugin format. This repository hosts the finished MPC package.

## Release

- Version: 1.2.5
- Factory library: 426 programs
- Package: [xenology-1.2.5-mpc.zip](https://github.com/kuhlenbergtv/Zen-Plus/releases/download/v1.2.5/xenology-1.2.5-mpc.zip)

Download the ZIP, then install it through the MPC plugin installation flow for your system.

## v1.2.5 — wave-ROM bank rebuilt

v1.2.4 shipped without the 222 MB sample bank, so sample-based programs
used the built-in VA fallback. The original bank file was lost; the
v1.2.5 package includes a bank rebuilt from the same open sample
libraries (see `bank-rebuild/REBUILD.md` for sources, verification
numbers and the known differences — notably the Grand Piano group's
velocity-layer boundaries). Engine and all 426 programs are unchanged
from v1.2.4.
