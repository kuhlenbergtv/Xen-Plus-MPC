# Xen Plus factory library

The current v1.3.4 instrument ships **982** factory programs in 22
categories, and a 92-group Core wave ROM (about 234 MB; 244,859,320
bytes). Browse them on the **BROWSE** page with the **CATEGORY**, **SOUND**
and **PROGRAM** knobs (not category buttons), or tap the preset arrows on
any page. The header shows the live program name, its category, and
`001 / 982`.

Since v1.3.0 the programs are stored in category order — every preset
sits in exactly one category, and each category is one unbroken block, so
stepping through the library walks category by category:

| Category | Programs | Count |
|---|---|---:|
| Init | 1 | 1 |
| Piano | 2–75 | 74 |
| Keys/EP | 76–160 | 85 |
| Organ | 161–174 | 14 |
| Synth Lead | 175–246 | 72 |
| Synth Pad | 247–353 | 107 |
| Synth | 354–393 | 40 |
| Bass | 394–494 | 101 |
| Strings | 495–576 | 82 |
| Brass | 577–593 | 17 |
| SynBrass | 594–598 | 5 |
| Woodwind | 599–611 | 13 |
| Guitar | 612–623 | 12 |
| Plucks | 624–690 | 67 |
| Bells/Mallets | 691–780 | 90 |
| Choir/Vox | 781–847 | 67 |
| Drums/Perc | 848–889 | 42 |
| Arp | 890–903 | 14 |
| LoFi | 904–909 | 6 |
| FX/Atmos | 910–926 | 17 |
| Acoustic | 927–954 | 28 |
| Trap | 955–982 | 28 |

The full program-by-program map for this order is in
`LIBRARY-MAP-v1.3.4.txt` in the source tree. The two v1.3.4 categories
(Acoustic and Trap, 28 programs each) are appended after the v1.3.0
blocks, so every earlier program keeps its number. Programs from your own WAV
files (`Content/user/samples`) appear after the factory list in a
**User Samples** category, as before. No tone changed in the regrouping:
every program renders exactly as it did in v1.2.12, and projects saved in
v1.2.12 or earlier load onto the same program by name.

The catalogue below is the v1.1.3 library (196 programs, 82 wave groups)
and is kept as a record of that earlier set. It is not a complete list of
the current 982 programs.

---

# Xen Plus factory library — v1.1.3 (historical)

196 original factory programs in 20 instrument categories, and an 82-group
Core wave ROM. Every program is a distinct sound: v1.1.3 removed four
near-duplicate programs (below). Every program and every wave group has a
category. No Roland or other third-party names.

## Removed in v1.1.3 (no duplicate sounds)

v1.1.2 had 200 programs. A parameter-distance check
(`tools/near_dups.py`) found four programs that were near-copies of
another program. They were removed from the list; their samples stay in
the bank (no wave data was removed), and a project that used one of them
still opens with its saved sound, shown under the name of the program it
duplicated.

| v1.1.2 # | Removed program | Now loads as (v1.1.3 #) | Distance |
|---|---|---|---:|
| 9 | Warm Landing | Low-Lamp Grand (4) | 0.486 |
| 58 | Square Fold | High Wire (26) | 0.529 |
| 160 | Spiccato Steps | Spiccato Porch (94) | 0.090 |
| 178 | Tine Velvet | Tine Room (174) | 0.493 |

The closest remaining pair is 1.0 apart (the three drum kits, which play
different kit maps). Projects from v1.1.2 and earlier keep their sound:
the saved program number is mapped by name, and the host's re-send of the
old number right after loading is mapped the same way (one time, within
2 seconds).

## How to browse on the MPC (v1.1.3 layout, historical)

In v1.1.3 the **PLAY** page had the library on it, with no pop-up lists:

- **Category buttons** — 20 buttons, one per category, in four-button
  blocks (Q5, Q6, Q7, Q8, Q1). Tap one to jump to the first program in
  that category. The lit button is the current category. The Q-Link of
  each block steps the category.
- **Sound** (Q12) — a stepped knob with a readout of the program name.
  It steps through the programs of the chosen category (1 to the
  category's size; it stays on the last one past the end).
- **Program** (Q11) — a stepped knob over all 196 programs, labelled
  `Category: Name`.

The header showed the live program name, its category, and
`PROGRAM nnn / 196`.

The host program list (Program Edit) showed the same 196 programs in the
same grouped order. VST program names are the short names (`River
Ivory`) so they fit the 24-character host limit. MIDI program-change
numbers follow this list.

In v1.2.11 and v1.2.12 the library lives on the **BROWSE** page as CATEGORY, SOUND
and PROGRAM knobs, over 926 factory programs (`001 / 926` in the header).

## Program counts

| Category | Programs |
|---|---:|
| Init | 1 |
| Piano | 9 |
| Keys/EP | 10 |
| Organ | 9 |
| Synth Lead | 17 |
| Synth Pad | 17 |
| Synth | 20 |
| Bass | 16 |
| Strings | 12 |
| Brass | 12 |
| SynBrass | 5 |
| Woodwind | 13 |
| Guitar | 7 |
| Plucks | 7 |
| Bells/Mallets | 5 |
| Choir/Vox | 7 |
| Drums/Perc | 12 |
| Arp | 4 |
| LoFi | 6 |
| FX/Atmos | 7 |
| **Total** | **196** |

## All programs

| # | Program | Category |
|---|---|---|
| 1 | Init Tone | Init |
| 2 | River Ivory | Piano |
| 3 | Porch Upright | Piano |
| 4 | Low-Lamp Grand | Piano |
| 5 | Felt Study | Piano |
| 6 | Sunday Parlour | Piano |
| 7 | Night Court Keys | Piano |
| 8 | Paper Hammer | Piano |
| 9 | Ivory Spindle | Piano |
| 10 | Courtyard Double | Piano |
| 11 | Ledger Clavi | Keys/EP |
| 12 | Harpsichord Study | Keys/EP |
| 13 | Tine Evening | Keys/EP |
| 14 | FM Parlour | Keys/EP |
| 15 | Suitcase Glow | Keys/EP |
| 16 | Warm Tine | Keys/EP |
| 17 | Tremolo Tine | Keys/EP |
| 18 | Organ Loft | Organ |
| 19 | Reed Chapel | Organ |
| 20 | Drawbar Porch | Organ |
| 21 | Stone Gallery | Organ |
| 22 | Renaissance Loft | Organ |
| 23 | Drawbar Chapel | Organ |
| 24 | Stone Rotor | Organ |
| 25 | Copper Needle | Synth Lead |
| 26 | High Wire | Synth Lead |
| 27 | Amber Quill | Synth Lead |
| 28 | Night Courier | Synth Lead |
| 29 | Thin Gold | Synth Lead |
| 30 | Signal Fire | Synth Lead |
| 31 | Bright Lance | Synth Lead |
| 32 | Velvet Edge | Synth Lead |
| 33 | Copper Quill | Synth Lead |
| 34 | Wire Channel | Synth Lead |
| 35 | Saxello Walk | Synth Lead |
| 36 | Bright Channel | Synth Lead |
| 37 | Tri2 Lead | Synth Lead |
| 38 | Junction Lead | Synth Lead |
| 39 | Aftertouch Wah | Synth Lead |
| 40 | Slice Lead | Synth Lead |
| 41 | Harbor Glass | Synth Pad |
| 42 | Northbound Air | Synth Pad |
| 43 | Soft Circuit | Synth Pad |
| 44 | Dusk Choir | Synth Pad |
| 45 | Slow Mercury | Synth Pad |
| 46 | Pale Current | Synth Pad |
| 47 | Cloud Ledger | Synth Pad |
| 48 | Tide Window | Synth Pad |
| 49 | Vowel Horizon | Synth Pad |
| 50 | Slow Ember Pad | Synth Pad |
| 51 | Glass Meadow | Synth Pad |
| 52 | North Choir Bed | Synth Pad |
| 53 | Pressed Horizon | Synth Pad |
| 54 | Junction Pad | Synth Pad |
| 55 | Clockwork Pad | Synth Pad |
| 56 | Simple Saw | Synth |
| 57 | Moving Edge | Synth |
| 58 | Analog Pad | Synth |
| 59 | Pulse Bed | Synth |
| 60 | Five-Saw Stack | Synth |
| 61 | Glass Sine | Synth |
| 62 | Noise Sweep | Synth |
| 63 | Pulse Lattice | Synth |
| 64 | Moving Glass | Synth |
| 65 | Super Saw Pad | Synth |
| 66 | Step Ladder | Synth |
| 67 | Chaos Walk | Synth |
| 68 | Slope Sweep | Synth |
| 69 | ADSR Snap | Synth |
| 70 | Key Crossfade | Synth |
| 71 | Vel Layers | Synth |
| 72 | Low Harbor | Bass |
| 73 | Round Oak | Bass |
| 74 | Sub Pier | Bass |
| 75 | Rubber Step | Bass |
| 76 | Deep Ledger | Bass |
| 77 | Pluck Foundation | Bass |
| 78 | Smooth Column | Bass |
| 79 | Iron Root | Bass |
| 80 | Tuba Floor | Bass |
| 81 | Folded Oak | Bass |
| 82 | Deep Well | Bass |
| 83 | Iron Pedal | Bass |
| 84 | Chamber Midday | Strings |
| 85 | Quiet Desk | Strings |
| 86 | Pizzicato Porch | Strings |
| 87 | Long Bow Hall | Strings |
| 88 | Close Quartet | Strings |
| 89 | Winter Section | Strings |
| 90 | Cello Study | Strings |
| 91 | High Desk Violin | Strings |
| 92 | Viola Room | Strings |
| 93 | Mid Viola Desk | Strings |
| 94 | Spiccato Porch | Strings |
| 95 | Close Viola Pair | Strings |
| 96 | Open Gallery | Brass |
| 97 | West Porch Brass | Brass |
| 98 | Muted Corridor | Brass |
| 99 | Soft Section | Brass |
| 100 | Distant Stands | Brass |
| 101 | Warm Low Brass | Brass |
| 102 | Evening Horn | Brass |
| 103 | Low Brass Floor | Brass |
| 104 | Harmon Hall | Brass |
| 105 | Low Tuba Stand | Brass |
| 106 | Section Warmth | Brass |
| 107 | FXM Prism | Brass |
| 108 | Brass Ensemble | SynBrass |
| 109 | Fanfare Soft | SynBrass |
| 110 | Analog Horns | SynBrass |
| 111 | Wide Section | SynBrass |
| 112 | Garden Flute | Woodwind |
| 113 | Reed Study | Woodwind |
| 114 | Wood Path | Woodwind |
| 115 | Soft Clarinet | Woodwind |
| 116 | Morning Oboe | Woodwind |
| 117 | Low Bassoon Room | Woodwind |
| 118 | Piccolo Bright | Woodwind |
| 119 | Tenor Walk | Woodwind |
| 120 | Recorder Path | Woodwind |
| 121 | Garden Ocarina | Woodwind |
| 122 | Porch Harmonica | Woodwind |
| 123 | Saxello Study | Woodwind |
| 124 | Soft Recorder | Woodwind |
| 125 | Steel Porch | Guitar |
| 126 | Worn Six-String | Guitar |
| 127 | Thumb And Wire | Guitar |
| 128 | Strumstick Porch | Guitar |
| 129 | Harp Well | Plucks |
| 130 | Kalimba Shelf | Plucks |
| 131 | Marimba Patio | Plucks |
| 132 | Glock Sparrow | Plucks |
| 133 | Tube Hall | Plucks |
| 134 | Tranh Garden | Plucks |
| 135 | Balafon Yard | Plucks |
| 136 | Vibe Porch | Bells/Mallets |
| 137 | Chime Well | Bells/Mallets |
| 138 | Additive Chapel | Bells/Mallets |
| 139 | Xylo Path | Bells/Mallets |
| 140 | Glass Bell | Bells/Mallets |
| 141 | Hall Vowels | Choir/Vox |
| 142 | Soft Murmur | Choir/Vox |
| 143 | Open Ah Choir | Choir/Vox |
| 144 | Octave Choir | Choir/Vox |
| 145 | Distant Vespers | Choir/Vox |
| 146 | Close Kit | Drums/Perc |
| 147 | Hand Drum | Drums/Perc |
| 148 | Shimmer Plate | Drums/Perc |
| 149 | Two-Drum Floor | Drums/Perc |
| 150 | Timpani Floor | Drums/Perc |
| 151 | Side Kit | Drums/Perc |
| 152 | Gong Terrace | Drums/Perc |
| 153 | Hand Metal | Drums/Perc |
| 154 | Acoustic Kit | Drums/Perc |
| 155 | Percussion Rack | Drums/Perc |
| 156 | Hat Closet | Drums/Perc |
| 157 | Studio Kit | Drums/Perc |
| 158 | Pluck Sequence | Arp |
| 159 | Harpsi Run | Arp |
| 160 | Bright Steps | Arp |
| 161 | Thumb Steps | Arp |
| 162 | Dusty Keys | LoFi |
| 163 | Toy Parlour | LoFi |
| 164 | Broken Pavilion | LoFi |
| 165 | Telephone Hall | LoFi |
| 166 | Tape Porch | LoFi |
| 167 | Far Weather | FX/Atmos |
| 168 | Echo Terrace | FX/Atmos |
| 169 | Glass Harbor Night | FX/Atmos |
| 170 | Wind Over Wire | FX/Atmos |
| 171 | Glass Weather | FX/Atmos |
| 172 | Wind Terrace | FX/Atmos |
| 173 | Far Gong Night | FX/Atmos |
| 174 | Tine Room | Keys/EP |
| 175 | Reed Club | Keys/EP |
| 176 | Glass FM Keys | Keys/EP |
| 177 | Wheel Drawbars | Organ |
| 178 | Wheel Perc Jazz | Organ |
| 179 | Stacked Saw Lead | Synth Lead |
| 180 | Stacked Saw Pad | Synth Pad |
| 181 | Pulse Strings | Synth Pad |
| 182 | Cycle Saw | Synth |
| 183 | Cycle Square | Synth |
| 184 | Cycle FM | Synth |
| 185 | Cycle Overtone | Synth |
| 186 | Finger Electric | Bass |
| 187 | Muted Finger | Bass |
| 188 | Mono Analog Low | Bass |
| 189 | Growl Table | Bass |
| 190 | Brass Synth Two | SynBrass |
| 191 | Clean Electric | Guitar |
| 192 | Hollow Jazz Box | Guitar |
| 193 | Drive Rhythm | Guitar |
| 194 | Vowel Table Pad | Choir/Vox |
| 195 | Cycle Formant | Choir/Vox |
| 196 | Cycle Chip | LoFi |

## Added in v1.1.0 (now programs 174–196)

The 24 programs added in v1.1.0 sit after the original programs, grouped
by category among themselves. In v1.1.3 three near-duplicates earlier in
the list and Tine Velvet in this block were removed, so the remaining 23
are programs 174–196. They use 22 new wave groups: electric bass,
electric guitars, multisampled tine/reed/FM electric pianos, tonewheel
organs, analog and wavetable synths, and band-limited single-cycle waves.

| # | Program | Category | Wave |
|---|---|---|---|
| 174 | Tine Room | Keys/EP | TineEP2 |
| — | ~~Tine Velvet~~ (removed in v1.1.3, loads as Tine Room) | Keys/EP | TineEP2 |
| 175 | Reed Club | Keys/EP | ReedEP |
| 176 | Glass FM Keys | Keys/EP | FMEP |
| 177 | Wheel Drawbars | Organ | WheelRock |
| 178 | Wheel Perc Jazz | Organ | WheelJazz |
| 179 | Stacked Saw Lead | Synth Lead | SawLead |
| 180 | Stacked Saw Pad | Synth Pad | SawPad |
| 181 | Pulse Strings | Synth Pad | PWMStr |
| 182 | Cycle Saw | Synth | AkSaw |
| 183 | Cycle Square | Synth | AkSquare |
| 184 | Cycle FM | Synth | AkFM |
| 185 | Cycle Overtone | Synth | AkOver |
| 186 | Finger Electric | Bass | FingerBass |
| 187 | Muted Finger | Bass | FingerBass |
| 188 | Mono Analog Low | Bass | AnaBass |
| 189 | Growl Table | Bass | GrowlBass |
| 190 | Brass Synth Two | SynBrass | SynBras2 |
| 191 | Clean Electric | Guitar | CleanGtr |
| 192 | Hollow Jazz Box | Guitar | JazzGtr |
| 193 | Drive Rhythm | Guitar | DriveGtr |
| 194 | Vowel Table Pad | Choir/Vox | VoxPadWT |
| 195 | Cycle Formant | Choir/Vox | AkVoice |
| 196 | Cycle Chip | LoFi | AkChip |

## Wave groups (60)

Wave IDs are unchanged from v0.9.9, so existing tones keep the same
samples. The Part PCM menu now shows `Category: Group` (for example
`Piano: Upright`, `Guitar: SteelGtr`).

| Category | Groups | Names |
|---|---:|---|
| Piano | 2 | Upright, Grand |
| Keys/EP | 4 | Harpsi, FMPiano, Clavi, TineEP |
| Organ | 3 | Organ, RenOrgan, Drawbar |
| Bass | 1 | Contrabass |
| Strings | 6 | EnsStr, Pizzicato, Cello, Violin, Viola, Spiccato |
| Brass | 5 | Trumpet, Horn, Trombone, Tuba, MuteTpt |
| SynBrass | 1 | SynBras |
| Woodwind | 10 | Flute, Clarinet, Oboe, Bassoon, ReedTenor, Piccolo, Recorder, Ocarina, Harmonica, Saxello |
| Guitar | 2 | SteelGtr, StrumStk |
| Plucks | 2 | Harp, DanTranh |
| Bells/Mallets | 10 | Marimba, Kalimba, Tubes, Glock, Vibes, Xylo, Balafon, Chimes, Glasses, BellAdd |
| Choir/Vox | 4 | ChoirAh, ChoirOo, ChoirMm, VocalPad |
| Drums/Perc | 9 | BassDrum, Snare, Hat, Tom, Cymbal, Conga, Timpani, Gong, KitXtra |
| FX/Atmos | 1 | WindNs |

Licences remain CC0 or CC BY, with credits in `Content/waves/ATTRIBUTION.md`.
