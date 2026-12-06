#!/usr/bin/env python3
"""Xen Plus v1.3.2 BROWSE grid proof, through the real VST2 entry path
(tools/mpc_host.py: setParameter / getParameter / effGetParamDisplay /
processReplacing, with the MPC's automate echo).

Run: python3 tools/browse_grid_test.py <native xen-plus.so>
Exit code 1 on any FAIL.
"""
import math
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mpc_host as M  # noqa: E402

SO = sys.argv[1]
fails = []


def check(ok, msg):
    print(("PASS " if ok else "FAIL ") + msg)
    if not ok:
        fails.append(msg)


h = M.Host(SO, echo=True)

# param indices
P_NAME, P_NUM, P_PROG, P_CAT, P_SOUND = 864, 865, 866, 867, 868
P_PREV, P_NEXT = 871, 872
P_VIEW, P_PAGE, P_PICK, P_PPREV, P_PNEXT, P_LIT, P_SLOT0, P_TITLE = \
    873, 874, 875, 876, 877, 878, 879, 895

NP = 926
CATS = {  # index -> (name, count, first program); layout per LIBRARY-MAP-v1.3.0.txt
    0: ("Init", 1, 0), 1: ("Piano", 74, 1), 2: ("Synth Pad", 107, 246),
    3: ("Synth Lead", 72, 174), 4: ("Bass", 101, 393), 5: ("Brass", 17, 576),
    6: ("Strings", 82, 494), 7: ("Woodwind", 13, 598), 8: ("Plucks", 67, 623),
    9: ("Organ", 14, 160), 10: ("Synth", 40, 353), 11: ("Drums/Perc", 42, 847),
    12: ("FX/Atmos", 17, 909), 13: ("Choir/Vox", 67, 780),
    14: ("Bells/Mallets", 90, 690), 15: ("Arp", 14, 889), 16: ("LoFi", 6, 903),
    17: ("SynBrass", 5, 593), 18: ("Keys/EP", 85, 75), 19: ("Guitar", 12, 611),
}


def set_choice(i, step, n):
    h.set(i, step / (n - 1))


def get_choice(i, n):
    return int(round(h.get(i) * (n - 1)))


def set_int(i, v, lo, hi):
    h.set(i, (v - lo) / (hi - lo))


def get_int(i, lo, hi):
    return int(round(h.get(i) * (hi - lo))) + lo


def set_bool(i, on):
    h.set(i, 1.0 if on else 0.0)


def get_bool(i):
    return h.get(i) >= 0.5


def blocks(n=2):
    for _ in range(n):
        h.run()


def program():
    return get_choice(P_PROG, NP)


def slot_disp(s):
    return h.display(P_SLOT0 + s)


check(h.num_params() == 896, "numParams == 896 (got %d)" % h.num_params())

# ---- census + name table ---------------------------------------------------
names = []
finite = True
for i in range(NP):
    set_choice(P_PROG, i, NP)
    L, R = h.run(events=[(0, 0x90, 60, 100)])
    for _ in range(3):
        l2, r2 = h.run()
        L += l2
        R += r2
    h.run(events=[(0, 0x80, 60, 0)])
    if not all(math.isfinite(v) for v in L + R):
        finite = False
    nm = h.display(P_NAME)
    names.append(nm)
check(finite, "census: all 926 programs render finite audio (VA fallback)")
check(all(n and n != "—" for n in names),
      "census: all 926 programs have a name")
check(len(set(names)) == NP, "census: all 926 names unique")

# ---- initial state ----------------------------------------------------------
set_choice(P_PROG, 0, NP)
blocks()
check(program() == 0, "init: program 0")
check(not get_bool(P_VIEW), "init: category view (873 == 0)")
check(get_int(P_PAGE, 0, 63) == 0, "init: page 0")
check(get_int(P_LIT, 0, 16) == 0, "init: slot 0 lit")
check(h.display(P_TITLE) == "Init - 1 sounds",
      "init: title %r" % h.display(P_TITLE))
check(slot_disp(0) == "%2d  %s" % (1, names[0]),
      "init: slot 0 shows %r" % slot_disp(0))
check(slot_disp(1) == "", "init: slot 1 empty (Init has 1 sound)")

# ---- every category: jump, title, first slot --------------------------------
for cat in range(20):
    nm, cnt, first = CATS[cat]
    set_choice(P_CAT, cat, 20)
    blocks()
    check(program() == first,
          "cat %s: first program %d (got %d)" % (nm, first, program()))
    check(get_bool(P_VIEW), "cat %s: flipped to sound view" % nm)
    check(get_int(P_PAGE, 0, 63) == 0, "cat %s: page 0" % nm)
    check(h.display(P_TITLE) == "%s - %d sounds" % (nm, cnt),
          "cat %s: title %r" % (nm, h.display(P_TITLE)))
    check(slot_disp(0) == "%2d  %s" % (first + 1, names[first]),
          "cat %s: slot 0 %r" % (nm, slot_disp(0)))
    check(get_int(P_LIT, 0, 16) == 0, "cat %s: slot 0 lit" % nm)

# ---- Piano deep test ---------------------------------------------------------
set_choice(P_CAT, 1, 20)
blocks()
check(program() == 1 and h.display(P_TITLE) == "Piano - 74 sounds",
      "piano: landed on program 1")
set_choice(P_PICK, 9, 17)
blocks()
check(program() == 10, "pick slot 9 -> program 10 (got %d)" % program())
check(h.display(P_NAME) == names[10], "pick slot 9: name readout follows")
check(get_choice(P_PICK, 17) == 16, "pick resets to idle (16)")
check(get_int(P_LIT, 0, 16) == 9, "slot 9 lit after pick")

set_bool(P_PNEXT, True)
blocks()
check(get_int(P_PAGE, 0, 63) == 1, "page next -> page 1")
check(not get_bool(P_PNEXT), "page next trigger reset")
check(h.display(P_PAGE) == "2 / 5", "page readout %r" % h.display(P_PAGE))
check(slot_disp(0) == "%2d  %s" % (18, names[17]),
      "page 1 slot 0 %r" % slot_disp(0))
check(get_int(P_LIT, 0, 16) == 16,
      "no slot lit (current program is on page 0)")
check(program() == 10, "stepper did not move the program")

for _ in range(10):
    set_bool(P_PNEXT, True)
    blocks()
check(get_int(P_PAGE, 0, 63) == 4, "page clamps at last page (4)")
check(h.display(P_PAGE) == "5 / 5", "page readout %r" % h.display(P_PAGE))
set_choice(P_PICK, 15, 17)
blocks()
check(program() == 10, "pick past category end (slot 15, page 4) is a no-op")
set_choice(P_PICK, 9, 17)
blocks()
check(program() == 74, "page 4 slot 9 -> last Piano program 74 (got %d)"
      % program())
check(get_int(P_LIT, 0, 16) == 9, "slot 9 lit on page 4")
for _ in range(10):
    set_bool(P_PPREV, True)
    blocks()
check(get_int(P_PAGE, 0, 63) == 0, "page prev clamps at page 0")
check(not get_bool(P_PPREV), "page prev trigger reset")

# ---- back button + re-tap current category -----------------------------------
set_bool(P_VIEW, False)
blocks()
check(not get_bool(P_VIEW), "back: category view")
set_choice(P_CAT, 1, 20)   # Piano is already the current category
blocks()
check(get_bool(P_VIEW), "re-tap current category flips to sound view")
check(program() == 74, "re-tap did not jump (already in category)")
check(get_int(P_PAGE, 0, 63) == 4,
      "re-tap lands on the current program's page (4)")

# ---- program change moves the shown page --------------------------------------
set_choice(P_PROG, 300, NP)   # Synth Pad, position 55 -> page 3, slot 6
blocks()
check(program() == 300, "program knob -> 300")
check(get_int(P_PAGE, 0, 63) == 3, "page followed program (3)")
check(h.display(P_TITLE) == "Synth Pad - 107 sounds", "title followed program")
check(slot_disp(6) == "%2d  %s" % (301, names[300]),
      "slot 6 on page 3 %r" % slot_disp(6))
check(get_int(P_LIT, 0, 16) == 6, "slot 6 lit")

# ---- regressions: flat arrow walk + sound knob ---------------------------------
set_choice(P_PROG, 100, NP)
blocks()
set_bool(P_NEXT, True)
blocks()
check(program() == 101, "arrow next steps +1")
set_bool(P_PREV, True)
blocks()
check(program() == 100, "arrow prev steps -1")
set_bool(P_PREV, False)  # an OFF set must never step (v1.3.1 law)
blocks()
check(program() == 100, "arrow OFF set does not step")
set_choice(P_PROG, 0, NP)
blocks()
set_bool(P_PREV, True)
blocks()
check(program() == 0, "arrow prev clamps at program 0")
set_choice(P_PROG, 925, NP)
blocks()
set_bool(P_NEXT, True)
blocks()
check(program() == 925, "arrow next clamps at program 925")

set_choice(P_CAT, 1, 20)
blocks()
set_int(P_SOUND, 74, 1, 107)  # SOUND is an int param; plain 74 in Piano
blocks()
check(program() == 74, "sound knob: position 74 -> program 74 (got %d)"
      % program())
set_int(P_SOUND, 1, 1, 107)
blocks()
check(program() == 1, "sound knob: position 1 -> program 1")

# ---- chunk round-trip -----------------------------------------------------------
set_choice(P_PROG, 42, NP)
blocks()
data = h.chunk()
h2 = M.Host(SO, echo=True)
h2.set_chunk(data)
for _ in range(3):
    h2.run()
check(int(round(h2.get(P_PROG) * (NP - 1))) == 42,
      "chunk round-trip keeps program 42")

print()
if fails:
    print("FAILED: %d" % len(fails))
    sys.exit(1)
print("ALL PASS")
