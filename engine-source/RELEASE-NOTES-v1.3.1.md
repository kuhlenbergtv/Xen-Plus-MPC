# Xen Plus v1.3.1 — release notes

Three fixes on top of v1.3.0. Sound, the 926 programs, their category
order, parameters and project compatibility are unchanged.

## 1. The preset arrows are true tap targets now

v1.3.0 made the up/down preset arrows beside the program name into real
buttons wired to the Prog Prev / Prog Next trigger parameters (871/872),
but the engine stepped on **every** host set of a trigger. One touchscreen
gesture sends several sets (the press, the release, and any drag-adjust
traffic for the focused control), so on hardware the arrows behaved like
a slide control and ran through presets.

v1.3.1 gives the triggers the fleet's proven momentary law (the A.C.3.
BASS rule, ported to this engine): **a step fires only when the incoming
value is ON — an OFF set never steps** — and after a step the engine
returns the trigger to OFF and tells the host. That reset is the
momentary half BASS's wrapper does for free (this SDK's wrapper does
not), and it means the skin's Toggle Switch always flips OFF→ON.
Result:

- One tap on **˄ steps FORWARD** one preset (next, number increasing);
  one tap on **˅ steps BACK** one preset. (Direction law, Wallace:
  "Up is four down is back" — up is forward, down is back.)
- A press/release pair steps exactly once (the release is an OFF set).
- Dragging or holding an arrow no longer scrolls: a bool has no
  continuous range to drag through, so after the tap's ON set the host
  sends nothing more until the next tap — there is nothing left to
  accumulate. (An edge-only variant without the reset was tried and
  rejected on the desk: with the stored value left wherever the last
  flip put it, alternate taps landed on OFF flips and did not step.)
- The ends clamp exactly like the Program knob (001 / 926); the trigger
  resets even at the ends, so repeated taps there never wedge it and the
  opposite arrow still steps after a clamped tap.
- No overlay popup anywhere — the v1.2.10 no-overlay behaviour is
  unchanged, and the Program knob, Category/Sound steppers, Q-Links and
  the data wheel keep working as before.

Proven through the raw VST2 ABI with the host's automate-echo enabled:
3 press/release pairs step exactly 3; a tap followed by a 1-second hold
and a release steps exactly 1 with no drift while held; 9 consecutive
taps step exactly 9; the trigger reads OFF after every tap; clamps hold
at 001 and 926 and the opposite arrow still steps afterwards. The same
test against the v1.3.0 engine steps on every set — press/release pairs
double-step — the reported slide, reproduced on the desk.

## 2. MONO no longer sticks

The MONO button on the BASIC page shipped as button 1 of a **2-button
radio group with no second button anywhere in the skin**, so the host
treated it as a radio selection: Mono could be selected, but Poly could
never be re-selected — the control latched on Mono. (Its neighbours
UNISON, LEGATO and PORTAMENTO are all one-button groups.) The button is
now a one-member group — the family's standard toggle for the 2-choice
Mode parameter — so Mono ↔ Poly toggles both ways.

The engine side needed no change and was proven clean through the ABI:
in Mono a new note replaces the sounding one, the sounding note's
note-off silences the instrument (no hung notes), a stale note-off is
harmless, flipping mode mid-note leaves nothing hanging, and switching
back to Poly fully restores polyphony.

## 3. BASIC stays the home page; Q-Links completed

- BASIC was already the first page (tab 1, function key 0) since v1.3.0,
  so it is the page the plug-in opens on; v1.3.1 keeps that order
  byte-for-byte. Tab order before and after: BASIC, BROWSE, FX, PARTIALS.
  No page gains or loses a control.
- Q-Link completion (Dec 6 standing rule — every build leaves with all
  Q-Links bound): on the BASIC page the four mode buttons were bound
  nowhere; they now ride **Q9 = Mode, Q10 = Unison, Q11 = Legato,
  Q12 = Portamento** (their top-to-bottom reading order). On PARTIALS the
  four partial On buttons were bound nowhere; they now ride **Q8 = P1 On,
  Q9 = P2 On, Q10 = P3 On, Q11 = P4 On** (left to right). BROWSE and FX
  already bound every on-screen control and are unchanged, as is the
  Program Mode map. The momentary WRITE and arrow triggers stay unbound
  by design, as do parameters 9/10/13/14, which have no on-screen control.
- The preset field already scrolls with the big knob (data wheel): the
  PROGRAM control on BROWSE accepts hardware focus with the coarse data
  wheel enabled, and the arrows accept focus the same way. Unchanged.

## Census vs v1.3.0

Only these package entries differ: the two VST binaries (the trigger law),
`Plugin Skins/TUI.json` (the MONO button's group size, one number),
`Plugin Skins/Q-Links.json` (the eight Q-Link cells above), `plugin.json`
and `version.xml` (stamps), and the version lines in `README.md`,
`MANUAL.md` and `INSTALL.txt`. Face art, the wave bank, all other skin
entries and the 926 programs are byte-identical to v1.3.0.
