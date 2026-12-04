# Xen Plus wave bank — build manifest

waves: 1732 (1169 base + 463 appended in v1.1.0 + 100 appended in v1.2.7)
bank: 244859320 bytes
format: PZBN001, 16-bit mono 44.1 kHz, index 28-byte records

REBUILD NOTE (v1.2.5): the original bank file was lost, so this bank was
re-packed from the same open sample libraries with the same packer; the
tables and file list below describe the rebuilt bank. Per-group counts
match the original manifest exactly (82 of 82 groups, 1,632 waves). The
Grand Piano group's velocity-layer boundaries differ from the original
bank (the packer revision that built it thinned Salamander's 16 layers
per note differently; the rebuilt mapping is monotonic in velocity), 11
waves differ slightly in length, and groups 64-74 were re-rendered to
the original specification. Total size differs from the original bank
(232,894,280 bytes) for the same reason: current library files differ
slightly from the ones used originally. See the v1.2.5 note in README.md.

Every source file is listed with its licence. See also `ATTRIBUTION.md` and `LICENSE`.

| Group | Our name | Waves | Looped | Source / licence |
|---|---|---|---|---|
| 0 | Upright | 66 | 1 | FreePats Upright Piano KW (CC0) |
| 1 | Grand | 120 | 0 | Salamander Grand Piano (CC BY 3.0, Alexander Holm) |
| 2 | SteelGtr | 126 | 0 | Meta Steel Guitar (CC0, Meta Open Sound) |
| 3 | EnsStr | 38 | 38 | VSCO-2-CE (CC0) |
| 4 | Pizzicato | 29 | 0 | VSCO-2-CE (CC0) |
| 5 | Cello | 26 | 26 | VSCO-2-CE (CC0) |
| 6 | Violin | 30 | 30 | VSCO-2-CE (CC0) |
| 7 | Flute | 19 | 19 | VSCO-2-CE (CC0) |
| 8 | Clarinet | 22 | 22 | VSCO-2-CE (CC0) |
| 9 | Oboe | 18 | 18 | VSCO-2-CE (CC0) |
| 10 | Bassoon | 23 | 23 | VSCO-2-CE (CC0) |
| 11 | Trumpet | 20 | 20 | VSCO-2-CE (CC0) |
| 12 | Horn | 19 | 19 | VSCO-2-CE (CC0) |
| 13 | Trombone | 22 | 22 | VSCO-2-CE (CC0) |
| 14 | Harp | 23 | 0 | VCSL (CC0, Versilian Studios) |
| 15 | Marimba | 10 | 0 | VSCO-2-CE (CC0) |
| 16 | Organ | 13 | 13 | VCSL (CC0, Versilian Studios) |
| 17 | ReedTenor | 32 | 32 | VCSL (CC0, Versilian Studios) |
| 18 | Kalimba | 25 | 0 | VCSL (CC0, Versilian Studios) |
| 19 | Tubes | 10 | 0 | VCSL / VSCO-2-CE (CC0) |
| 20 | Glock | 6 | 0 | VSCO-2-CE (CC0) |
| 21 | BassDrum | 4 | 0 | VCSL (CC0, Versilian Studios) |
| 22 | Snare | 4 | 0 | VCSL (CC0, Versilian Studios) |
| 23 | Hat | 6 | 0 | VCSL (CC0, Versilian Studios) |
| 24 | Tom | 4 | 0 | VCSL (CC0, Versilian Studios) |
| 25 | Cymbal | 3 | 0 | VCSL (CC0, Versilian Studios) |
| 26 | Conga | 4 | 0 | VCSL (CC0, Versilian Studios) |
| 27 | Timpani | 5 | 0 | VSCO-2-CE (CC0) |
| 28 | Contrabass | 22 | 22 | VSCO-2-CE (CC0) |
| 29 | Piccolo | 5 | 5 | VSCO-2-CE (CC0) |
| 30 | Viola | 24 | 24 | VSCO-2-CE (CC0) |
| 31 | Tuba | 16 | 16 | VSCO-2-CE (CC0) |
| 32 | Vibes | 22 | 0 | VCSL (CC0, Versilian Studios) |
| 33 | Xylo | 8 | 0 | VSCO-2-CE (CC0) |
| 34 | Harpsi | 19 | 0 | VCSL (CC0, Versilian Studios) |
| 35 | FMPiano | 44 | 44 | VCSL (CC0, Versilian Studios) |
| 36 | Recorder | 12 | 12 | VCSL (CC0, Versilian Studios) |
| 37 | Ocarina | 9 | 9 | VCSL (CC0, Versilian Studios) |
| 38 | Harmonica | 9 | 9 | VCSL (CC0, Versilian Studios) |
| 39 | Saxello | 16 | 16 | VCSL (CC0, Versilian Studios) |
| 40 | Balafon | 12 | 0 | VCSL (CC0, Versilian Studios) |
| 41 | Chimes | 19 | 0 | VCSL (CC0, Versilian Studios) |
| 42 | Glasses | 4 | 4 | VCSL (CC0, Versilian Studios) |
| 43 | DanTranh | 26 | 0 | VCSL (CC0, Versilian Studios) |
| 44 | RenOrgan | 19 | 19 | VCSL (CC0, Versilian Studios) |
| 45 | MuteTpt | 16 | 16 | VSCO-2-CE (CC0) |
| 46 | Spiccato | 20 | 0 | VSCO-2-CE (CC0) |
| 47 | Clavi | 38 | 38 | VCSL (CC0, Versilian Studios) |
| 48 | StrumStk | 24 | 0 | VCSL (CC0, Versilian Studios) |
| 49 | Gong | 3 | 0 | VCSL (CC0, Versilian Studios) |
| 50 | KitXtra | 10 | 0 | VCSL (CC0, Versilian Studios) |
| 51 | ChoirAh | 5 | 5 | Synthesised (AC3 Technologies, original) |
| 52 | ChoirOo | 5 | 5 | Synthesised (AC3 Technologies, original) |
| 53 | ChoirMm | 5 | 5 | Synthesised (AC3 Technologies, original) |
| 54 | TineEP | 5 | 5 | Synthesised (AC3 Technologies, original) |
| 55 | BellAdd | 5 | 5 | Synthesised (AC3 Technologies, original) |
| 56 | Drawbar | 5 | 5 | Synthesised (AC3 Technologies, original) |
| 57 | SynBras | 5 | 5 | Synthesised (AC3 Technologies, original) |
| 58 | VocalPad | 5 | 5 | Synthesised (AC3 Technologies, original) |
| 59 | WindNs | 5 | 5 | Synthesised (AC3 Technologies, original) |

## File list

| Group | Root | Vel | Frames | Loop | Source file |
|---|---|---|---|---|---|
| Upright | 21 | 1–70 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/A0vL.wav` |
| Upright | 21 | 71–127 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/A0vH.wav` |
| Upright | 23 | 1–127 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/B0vH.wav` |
| Upright | 24 | 1–70 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/C1vL.wav` |
| Upright | 24 | 71–127 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/C1vH.wav` |
| Upright | 27 | 1–70 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/D#1vL.wav` |
| Upright | 27 | 71–127 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/D#1vH.wav` |
| Upright | 30 | 1–70 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/F#1vL.wav` |
| Upright | 30 | 71–127 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/F#1vH.wav` |
| Upright | 33 | 1–70 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/A1vL.wav` |
| Upright | 33 | 71–127 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/A1vH.wav` |
| Upright | 35 | 1–127 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/B1vH.wav` |
| Upright | 36 | 1–70 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/C2vL.wav` |
| Upright | 36 | 71–127 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/C2vH.wav` |
| Upright | 39 | 1–70 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/D#2vL.wav` |
| Upright | 39 | 71–127 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/D#2vH.wav` |
| Upright | 42 | 1–70 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/F#2vL.wav` |
| Upright | 42 | 71–127 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/F#2vH.wav` |
| Upright | 45 | 1–127 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/A2vL.wav` |
| Upright | 47 | 1–127 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/B2vH.wav` |
| Upright | 48 | 1–70 | 197568 | 2500-197568 | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/C3vL_lp2500.wav` |
| Upright | 48 | 71–127 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/C3vH.wav` |
| Upright | 51 | 1–70 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/D#3vL.wav` |
| Upright | 51 | 71–127 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/D#3vH.wav` |
| Upright | 54 | 1–70 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/F#3vL.wav` |
| Upright | 54 | 71–127 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/F#3vH.wav` |
| Upright | 57 | 1–70 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/A3vL.wav` |
| Upright | 57 | 71–127 | 186817 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/A3vH.wav` |
| Upright | 59 | 1–127 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/B3vH.wav` |
| Upright | 60 | 1–127 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/C4vL.wav` |
| Upright | 63 | 1–70 | 184773 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/D#4vL.wav` |
| Upright | 63 | 71–127 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/D#4vH.wav` |
| Upright | 66 | 1–70 | 198450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/F#4vL.wav` |
| Upright | 66 | 71–127 | 185346 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/F#4vH.wav` |
| Upright | 69 | 1–70 | 85500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/A4vL.wav` |
| Upright | 69 | 71–127 | 109610 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/A4vH.wav` |
| Upright | 71 | 1–127 | 140788 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/B4vH.wav` |
| Upright | 72 | 1–70 | 197789 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/C5vL.wav` |
| Upright | 72 | 71–127 | 140677 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/C5vH.wav` |
| Upright | 75 | 1–70 | 122333 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/D#5vL.wav` |
| Upright | 75 | 71–127 | 131611 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/D#5vH.wav` |
| Upright | 78 | 1–70 | 76063 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/F#5vL.wav` |
| Upright | 78 | 71–127 | 68313 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/F#5vH.wav` |
| Upright | 81 | 1–70 | 63519 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/A5vL.wav` |
| Upright | 81 | 71–127 | 100201 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/A5vH.wav` |
| Upright | 83 | 1–127 | 97057 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/B5vH.wav` |
| Upright | 84 | 1–70 | 89078 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/C6vL.wav` |
| Upright | 84 | 71–127 | 77450 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/C6vH.wav` |
| Upright | 87 | 1–70 | 46254 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/D#6vL.wav` |
| Upright | 87 | 71–127 | 62126 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/D#6vH.wav` |
| Upright | 90 | 1–70 | 47116 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/F#6vL.wav` |
| Upright | 90 | 71–127 | 49182 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/F#6vH.wav` |
| Upright | 93 | 1–70 | 34736 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/A6vL.wav` |
| Upright | 93 | 71–127 | 48166 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/A6vH.wav` |
| Upright | 95 | 1–127 | 40570 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/B6vH.wav` |
| Upright | 96 | 1–70 | 26401 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/C7vL.wav` |
| Upright | 96 | 71–127 | 45328 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/C7vH.wav` |
| Upright | 99 | 1–70 | 30264 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/D#7vL.wav` |
| Upright | 99 | 71–127 | 27403 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/D#7vH.wav` |
| Upright | 102 | 1–70 | 23177 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/F#7vL.wav` |
| Upright | 102 | 71–127 | 25835 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/F#7vH.wav` |
| Upright | 105 | 1–70 | 24165 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/A7vL.wav` |
| Upright | 105 | 71–127 | 28177 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/A7vH.wav` |
| Upright | 107 | 1–127 | 25512 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/B7vH.wav` |
| Upright | 108 | 1–70 | 14433 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/C8vL.wav` |
| Upright | 108 | 71–127 | 25203 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Upright KW/samples/C8vH.wav` |
| Grand | 21 | 1–44 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A0v1.flac` |
| Grand | 21 | 45–75 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A0v8.flac` |
| Grand | 21 | 76–107 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A0v12.flac` |
| Grand | 21 | 108–127 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A0v16.flac` |
| Grand | 24 | 1–44 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C1v1.flac` |
| Grand | 24 | 45–75 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C1v8.flac` |
| Grand | 24 | 76–107 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C1v12.flac` |
| Grand | 24 | 108–127 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C1v16.flac` |
| Grand | 27 | 1–44 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#1v1.flac` |
| Grand | 27 | 45–74 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#1v8.flac` |
| Grand | 27 | 75–101 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#1v3.flac` |
| Grand | 27 | 102–127 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#1v15.flac` |
| Grand | 30 | 1–44 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#1v1.flac` |
| Grand | 30 | 45–75 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#1v8.flac` |
| Grand | 30 | 76–107 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#1v12.flac` |
| Grand | 30 | 108–127 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#1v16.flac` |
| Grand | 33 | 1–44 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A1v1.flac` |
| Grand | 33 | 45–75 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A1v8.flac` |
| Grand | 33 | 76–107 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A1v12.flac` |
| Grand | 33 | 108–127 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A1v16.flac` |
| Grand | 36 | 1–44 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C2v1.flac` |
| Grand | 36 | 45–75 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C2v8.flac` |
| Grand | 36 | 76–107 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C2v12.flac` |
| Grand | 36 | 108–127 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C2v16.flac` |
| Grand | 39 | 1–44 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#2v1.flac` |
| Grand | 39 | 45–75 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#2v8.flac` |
| Grand | 39 | 76–107 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#2v12.flac` |
| Grand | 39 | 108–127 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#2v16.flac` |
| Grand | 42 | 1–44 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#2v1.flac` |
| Grand | 42 | 45–75 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#2v8.flac` |
| Grand | 42 | 76–107 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#2v12.flac` |
| Grand | 42 | 108–127 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#2v16.flac` |
| Grand | 45 | 1–44 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A2v1.flac` |
| Grand | 45 | 45–75 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A2v8.flac` |
| Grand | 45 | 76–107 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A2v12.flac` |
| Grand | 45 | 108–127 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A2v16.flac` |
| Grand | 48 | 1–44 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C3v1.flac` |
| Grand | 48 | 45–75 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C3v8.flac` |
| Grand | 48 | 76–107 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C3v12.flac` |
| Grand | 48 | 108–127 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C3v16.flac` |
| Grand | 51 | 1–44 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#3v1.flac` |
| Grand | 51 | 45–75 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#3v8.flac` |
| Grand | 51 | 76–107 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#3v12.flac` |
| Grand | 51 | 108–127 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#3v16.flac` |
| Grand | 54 | 1–44 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#3v1.flac` |
| Grand | 54 | 45–75 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#3v8.flac` |
| Grand | 54 | 76–107 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#3v12.flac` |
| Grand | 54 | 108–127 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#3v16.flac` |
| Grand | 57 | 1–44 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A3v1.flac` |
| Grand | 57 | 45–75 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A3v8.flac` |
| Grand | 57 | 76–107 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A3v12.flac` |
| Grand | 57 | 108–127 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A3v16.flac` |
| Grand | 60 | 1–44 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C4v1.flac` |
| Grand | 60 | 45–75 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C4v8.flac` |
| Grand | 60 | 76–107 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C4v12.flac` |
| Grand | 60 | 108–127 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C4v16.flac` |
| Grand | 63 | 1–44 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#4v1.flac` |
| Grand | 63 | 45–75 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#4v8.flac` |
| Grand | 63 | 76–107 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#4v12.flac` |
| Grand | 63 | 108–127 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#4v16.flac` |
| Grand | 66 | 1–44 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#4v1.flac` |
| Grand | 66 | 45–75 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#4v8.flac` |
| Grand | 66 | 76–107 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#4v12.flac` |
| Grand | 66 | 108–127 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#4v16.flac` |
| Grand | 69 | 1–44 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A4v1.flac` |
| Grand | 69 | 45–75 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A4v8.flac` |
| Grand | 69 | 76–107 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A4v12.flac` |
| Grand | 69 | 108–127 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A4v16.flac` |
| Grand | 72 | 1–44 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C5v1.flac` |
| Grand | 72 | 45–75 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C5v8.flac` |
| Grand | 72 | 76–107 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C5v12.flac` |
| Grand | 72 | 108–127 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C5v16.flac` |
| Grand | 75 | 1–44 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#5v1.flac` |
| Grand | 75 | 45–75 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#5v8.flac` |
| Grand | 75 | 76–107 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#5v12.flac` |
| Grand | 75 | 108–127 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#5v16.flac` |
| Grand | 78 | 1–44 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#5v1.flac` |
| Grand | 78 | 45–75 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#5v8.flac` |
| Grand | 78 | 76–107 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#5v12.flac` |
| Grand | 78 | 108–127 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#5v16.flac` |
| Grand | 81 | 1–44 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A5v1.flac` |
| Grand | 81 | 45–75 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A5v8.flac` |
| Grand | 81 | 76–107 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A5v12.flac` |
| Grand | 81 | 108–127 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A5v16.flac` |
| Grand | 84 | 1–44 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C6v1.flac` |
| Grand | 84 | 45–75 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C6v8.flac` |
| Grand | 84 | 76–107 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C6v12.flac` |
| Grand | 84 | 108–127 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C6v16.flac` |
| Grand | 87 | 1–44 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#6v1.flac` |
| Grand | 87 | 45–75 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#6v8.flac` |
| Grand | 87 | 76–107 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#6v12.flac` |
| Grand | 87 | 108–127 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#6v16.flac` |
| Grand | 90 | 1–44 | 189593 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#6v1.flac` |
| Grand | 90 | 45–75 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#6v8.flac` |
| Grand | 90 | 76–107 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#6v12.flac` |
| Grand | 90 | 108–127 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#6v16.flac` |
| Grand | 93 | 1–44 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A6v1.flac` |
| Grand | 93 | 45–75 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A6v8.flac` |
| Grand | 93 | 76–107 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A6v12.flac` |
| Grand | 93 | 108–127 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A6v16.flac` |
| Grand | 96 | 1–44 | 182549 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C7v1.flac` |
| Grand | 96 | 45–75 | 174067 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C7v8.flac` |
| Grand | 96 | 76–107 | 189217 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C7v12.flac` |
| Grand | 96 | 108–127 | 173720 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C7v16.flac` |
| Grand | 99 | 1–44 | 220500 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#7v1.flac` |
| Grand | 99 | 45–75 | 210600 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#7v8.flac` |
| Grand | 99 | 76–107 | 213252 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#7v12.flac` |
| Grand | 99 | 108–127 | 204026 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/D#7v16.flac` |
| Grand | 102 | 1–44 | 213426 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#7v1.flac` |
| Grand | 102 | 45–75 | 212300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#7v8.flac` |
| Grand | 102 | 76–107 | 208918 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#7v12.flac` |
| Grand | 102 | 108–127 | 187401 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/F#7v16.flac` |
| Grand | 105 | 1–44 | 115805 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A7v1.flac` |
| Grand | 105 | 45–75 | 174676 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A7v8.flac` |
| Grand | 105 | 76–107 | 159997 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A7v12.flac` |
| Grand | 105 | 108–127 | 126297 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/A7v16.flac` |
| Grand | 108 | 1–44 | 136742 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C8v1.flac` |
| Grand | 108 | 45–75 | 170518 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C8v8.flac` |
| Grand | 108 | 76–107 | 155903 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C8v12.flac` |
| Grand | 108 | 108–127 | 155091 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/adagio-work/samples/Live Pianos/Salamander Grand/samples/C8v16.flac` |
| SteelGtr | 40 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringLowE_Vel01_E2_01.wav` |
| SteelGtr | 40 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringLowE_Vel03_E2_01.wav` |
| SteelGtr | 42 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringLowE_Vel01_Fs2_01.wav` |
| SteelGtr | 42 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringLowE_Vel03_Fs2_01.wav` |
| SteelGtr | 44 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringLowE_Vel01_Gs2_01.wav` |
| SteelGtr | 44 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringLowE_Vel03_Gs2_01.wav` |
| SteelGtr | 46 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringA_Vel01_As2_01.wav` |
| SteelGtr | 46 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringLowE_Vel01_As2_01.wav` |
| SteelGtr | 46 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringA_Vel03_As2_01.wav` |
| SteelGtr | 46 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringLowE_Vel03_As2_01.wav` |
| SteelGtr | 48 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringLowE_Vel01_C3_01.wav` |
| SteelGtr | 48 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringA_Vel01_C3_01.wav` |
| SteelGtr | 48 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringA_Vel03_C3_01.wav` |
| SteelGtr | 48 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringLowE_Vel03_C3_01.wav` |
| SteelGtr | 50 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringA_Vel01_D3_01.wav` |
| SteelGtr | 50 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringD_Vel01_D3_01.wav` |
| SteelGtr | 50 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringLowE_Vel01_D3_01.wav` |
| SteelGtr | 50 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringA_Vel03_D3_01.wav` |
| SteelGtr | 50 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringD_Vel03_D3_01.wav` |
| SteelGtr | 50 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringLowE_Vel03_D3_01.wav` |
| SteelGtr | 52 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringA_Vel01_E3_01.wav` |
| SteelGtr | 52 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringD_Vel01_E3_01.wav` |
| SteelGtr | 52 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringLowE_Vel01_E3_01.wav` |
| SteelGtr | 52 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringA_Vel03_E3_01.wav` |
| SteelGtr | 52 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringD_Vel03_E3_01.wav` |
| SteelGtr | 52 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringLowE_Vel03_E3_01.wav` |
| SteelGtr | 54 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringA_Vel01_Fs3_01.wav` |
| SteelGtr | 54 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringD_Vel01_Fs3_01.wav` |
| SteelGtr | 54 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringLowE_Vel01_Fs3_01.wav` |
| SteelGtr | 54 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringA_Vel03_Fs3_01.wav` |
| SteelGtr | 54 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringD_Vel03_Fs3_01.wav` |
| SteelGtr | 54 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringLowE_Vel03_Fs3_01.wav` |
| SteelGtr | 56 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringA_Vel01_Gs3_01.wav` |
| SteelGtr | 56 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringD_Vel01_Gs3_01.wav` |
| SteelGtr | 56 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringG_Vel01_Gs3_01.wav` |
| SteelGtr | 56 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringLowE_Vel01_Gs3_01.wav` |
| SteelGtr | 56 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringD_Vel03_Gs3_01.wav` |
| SteelGtr | 56 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringA_Vel03_Gs3_01.wav` |
| SteelGtr | 56 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringG_Vel03_Gs3_01.wav` |
| SteelGtr | 56 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringLowE_Vel03_Gs3_01.wav` |
| SteelGtr | 58 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringA_Vel01_As3_01.wav` |
| SteelGtr | 58 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringD_Vel01_As3_01.wav` |
| SteelGtr | 58 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringLowE_Vel01_As3_01.wav` |
| SteelGtr | 58 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringG_Vel01_As3_01.wav` |
| SteelGtr | 58 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringA_Vel03_As3_01.wav` |
| SteelGtr | 58 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringG_Vel03_As3_01.wav` |
| SteelGtr | 58 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringD_Vel03_As3_01.wav` |
| SteelGtr | 58 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringLowE_Vel03_As3_01.wav` |
| SteelGtr | 60 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringA_Vel01_C4_01.wav` |
| SteelGtr | 60 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringD_Vel01_C4_01.wav` |
| SteelGtr | 60 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringB_Vel01_C4_01.wav` |
| SteelGtr | 60 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringG_Vel01_C4_01.wav` |
| SteelGtr | 60 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringLowE_Vel01_C4_01.wav` |
| SteelGtr | 60 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringA_Vel03_C4_01.wav` |
| SteelGtr | 60 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringD_Vel03_C4_01.wav` |
| SteelGtr | 60 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringB_Vel03_C4_01.wav` |
| SteelGtr | 60 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringG_Vel03_C4_01.wav` |
| SteelGtr | 60 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringLowE_Vel03_C4_01.wav` |
| SteelGtr | 62 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringA_Vel01_D4_01.wav` |
| SteelGtr | 62 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringD_Vel01_D4_01.wav` |
| SteelGtr | 62 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringB_Vel01_D4_01.wav` |
| SteelGtr | 62 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringG_Vel01_D4_01.wav` |
| SteelGtr | 62 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringA_Vel03_D4_01.wav` |
| SteelGtr | 62 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringB_Vel03_D4_01.wav` |
| SteelGtr | 62 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringD_Vel03_D4_01.wav` |
| SteelGtr | 62 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringG_Vel03_D4_01.wav` |
| SteelGtr | 64 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringA_Vel01_E4_01.wav` |
| SteelGtr | 64 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringB_Vel01_E4_01.wav` |
| SteelGtr | 64 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringD_Vel01_E4_01.wav` |
| SteelGtr | 64 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringHighE_Vel01_E4_01.wav` |
| SteelGtr | 64 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringG_Vel01_E4_01.wav` |
| SteelGtr | 64 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringA_Vel03_E4_01.wav` |
| SteelGtr | 64 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringD_Vel03_E4_01.wav` |
| SteelGtr | 64 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringB_Vel03_E4_01.wav` |
| SteelGtr | 64 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringHighE_Vel03_E4_01.wav` |
| SteelGtr | 64 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringG_Vel03_E4_01.wav` |
| SteelGtr | 66 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringB_Vel01_Fs4_01.wav` |
| SteelGtr | 66 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringD_Vel01_Fs4_01.wav` |
| SteelGtr | 66 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringG_Vel01_Fs4_01.wav` |
| SteelGtr | 66 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringHighE_Vel01_Fs4_01.wav` |
| SteelGtr | 66 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringB_Vel03_Fs4_01.wav` |
| SteelGtr | 66 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringD_Vel03_Fs4_01.wav` |
| SteelGtr | 66 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringHighE_Vel03_Fs4_01.wav` |
| SteelGtr | 66 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringG_Vel03_Fs4_01.wav` |
| SteelGtr | 68 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringB_Vel01_Gs4_01.wav` |
| SteelGtr | 68 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringD_Vel01_Gs4_01.wav` |
| SteelGtr | 68 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringG_Vel01_Gs4_01.wav` |
| SteelGtr | 68 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringHighE_Vel01_Gs4_01.wav` |
| SteelGtr | 68 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringB_Vel03_Gs4_01.wav` |
| SteelGtr | 68 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringD_Vel03_Gs4_01.wav` |
| SteelGtr | 68 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringHighE_Vel03_Gs4_01.wav` |
| SteelGtr | 68 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringG_Vel03_Gs4_01.wav` |
| SteelGtr | 70 | 1–72 | 81761 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringD_Vel01_As4_01.wav` |
| SteelGtr | 70 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringB_Vel01_As4_01.wav` |
| SteelGtr | 70 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringG_Vel01_As4_01.wav` |
| SteelGtr | 70 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringHighE_Vel01_As4_01.wav` |
| SteelGtr | 70 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringB_Vel03_As4_01.wav` |
| SteelGtr | 70 | 73–127 | 93493 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringD_Vel03_As4_01.wav` |
| SteelGtr | 70 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringG_Vel03_As4_01.wav` |
| SteelGtr | 70 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringHighE_Vel03_As4_01.wav` |
| SteelGtr | 72 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringB_Vel01_C5_01.wav` |
| SteelGtr | 72 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringG_Vel01_C5_01.wav` |
| SteelGtr | 72 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringHighE_Vel01_C5_01.wav` |
| SteelGtr | 72 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringB_Vel03_C5_01.wav` |
| SteelGtr | 72 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringG_Vel03_C5_01.wav` |
| SteelGtr | 72 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringHighE_Vel03_C5_01.wav` |
| SteelGtr | 74 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringB_Vel01_D5_01.wav` |
| SteelGtr | 74 | 1–72 | 88755 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringG_Vel01_D5_01.wav` |
| SteelGtr | 74 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringHighE_Vel01_D5_01.wav` |
| SteelGtr | 74 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringB_Vel03_D5_01.wav` |
| SteelGtr | 74 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringG_Vel03_D5_01.wav` |
| SteelGtr | 74 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringHighE_Vel03_D5_01.wav` |
| SteelGtr | 76 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringB_Vel01_E5_01.wav` |
| SteelGtr | 76 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringHighE_Vel01_E5_01.wav` |
| SteelGtr | 76 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringB_Vel03_E5_01.wav` |
| SteelGtr | 76 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringHighE_Vel03_E5_01.wav` |
| SteelGtr | 78 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringB_Vel01_Fs5_01.wav` |
| SteelGtr | 78 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringHighE_Vel01_Fs5_01.wav` |
| SteelGtr | 78 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringB_Vel03_Fs5_01.wav` |
| SteelGtr | 78 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringHighE_Vel03_Fs5_01.wav` |
| SteelGtr | 80 | 1–72 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringHighE_Vel01_Gs5_01.wav` |
| SteelGtr | 80 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringHighE_Vel03_Gs5_01.wav` |
| SteelGtr | 82 | 1–72 | 91963 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringHighE_Vel01_As5_01.wav` |
| SteelGtr | 82 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringHighE_Vel03_As5_01.wav` |
| SteelGtr | 84 | 1–72 | 91258 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringHighE_Vel01_C6_01.wav` |
| SteelGtr | 84 | 73–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/santana/samples-candidates/meta-steel-guitar/INSGuitarSteel_StringHighE_Vel03_C6_01.wav` |
| EnsStr | 24 | 1–127 | 41721 | 8124-41721 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_C1_v1_1.wav` |
| EnsStr | 28 | 1–127 | 34905 | 11868-34905 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_E1_v1_1.wav` |
| EnsStr | 35 | 1–127 | 37593 | 12156-37593 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_B1_v1_1.wav` |
| EnsStr | 36 | 1–127 | 44025 | 12060-44025 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_C2_v1_1.wav` |
| EnsStr | 38 | 1–127 | 22761 | 6252-22761 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_D2_v1_1.wav` |
| EnsStr | 40 | 1–127 | 28425 | 5484-28425 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_E2_v1_1.wav` |
| EnsStr | 43 | 1–42 | 35385 | 11004-35385 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/susVib/VlnEns_susVib_G2_v1.wav` |
| EnsStr | 43 | 43–127 | 23385 | 5628-23385 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/susVib/VlnEns_susVib_G2_v2.wav` |
| EnsStr | 45 | 1–42 | 30729 | 6156-30729 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/susVib/VlnEns_susVib_A2_v1.wav` |
| EnsStr | 45 | 1–127 | 44409 | 11484-44409 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_A2_v1_1.wav` |
| EnsStr | 45 | 43–127 | 34089 | 12300-34089 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/susVib/VlnEns_susVib_A2_v2.wav` |
| EnsStr | 47 | 1–127 | 27609 | 7740-27609 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_B2_v1_1.wav` |
| EnsStr | 48 | 1–127 | 24297 | 7884-24297 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_C3_v1_1.wav` |
| EnsStr | 50 | 1–42 | 44697 | 11388-44697 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/susVib/VlnEns_susVib_D3_v1.wav` |
| EnsStr | 50 | 1–127 | 27417 | 10812-27417 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_D3_v1_1.wav` |
| EnsStr | 50 | 43–127 | 23145 | 6252-23145 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/susVib/VlnEns_susVib_D3_v2.wav` |
| EnsStr | 54 | 1–42 | 41289 | 11148-41289 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/susVib/VlnEns_susVib_F#3_v1.wav` |
| EnsStr | 54 | 43–127 | 22281 | 5292-22281 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/susVib/VlnEns_susVib_F#3_v2.wav` |
| EnsStr | 55 | 1–127 | 44553 | 12012-44553 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_G3_v1_1.wav` |
| EnsStr | 57 | 1–42 | 31113 | 10956-31113 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/susVib/VlnEns_susVib_A3_v1.wav` |
| EnsStr | 57 | 1–127 | 46185 | 12300-46185 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_A3_v1_1.wav` |
| EnsStr | 57 | 43–127 | 36057 | 9564-36057 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/susVib/VlnEns_susVib_A3_v2.wav` |
| EnsStr | 59 | 1–127 | 27273 | 7020-27273 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_B3_v1_1.wav` |
| EnsStr | 60 | 1–42 | 35193 | 12060-35193 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/susVib/VlnEns_susVib_C4_v1.wav` |
| EnsStr | 60 | 1–127 | 42969 | 11292-42969 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_C4_v1_1.wav` |
| EnsStr | 60 | 43–127 | 38409 | 5292-38409 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/susVib/VlnEns_susVib_C4_v2.wav` |
| EnsStr | 64 | 1–42 | 45321 | 12300-45321 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/susVib/VlnEns_susVib_E4_v1.wav` |
| EnsStr | 64 | 43–127 | 32697 | 7932-32697 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/susVib/VlnEns_susVib_E4_v2.wav` |
| EnsStr | 65 | 1–127 | 22569 | 5388-22569 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_F4_v1_1.wav` |
| EnsStr | 67 | 1–42 | 44697 | 11196-44697 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/susVib/VlnEns_susVib_G4_v1.wav` |
| EnsStr | 67 | 1–127 | 39417 | 11388-39417 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_G4_v1_1.wav` |
| EnsStr | 67 | 43–127 | 36153 | 7740-36153 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/susVib/VlnEns_susVib_G4_v2.wav` |
| EnsStr | 71 | 1–42 | 35913 | 12108-35913 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/susVib/VlnEns_susVib_B4_v1.wav` |
| EnsStr | 71 | 1–127 | 31401 | 12300-31401 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_B4_v1_1.wav` |
| EnsStr | 71 | 43–127 | 40281 | 11580-40281 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/susVib/VlnEns_susVib_B4_v2.wav` |
| EnsStr | 74 | 1–42 | 30153 | 8268-30153 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/susVib/VlnEns_susVib_D5_v1.wav` |
| EnsStr | 74 | 1–127 | 35673 | 7164-35673 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_D5_v1_1.wav` |
| EnsStr | 74 | 43–127 | 24441 | 6876-24441 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/susVib/VlnEns_susVib_D5_v2.wav` |
| Pizzicato | 24 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/pizzT/pizzT_C1_v1_RR1.wav` |
| Pizzicato | 28 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/pizzT/pizzT_E1_v1_RR1.wav` |
| Pizzicato | 35 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/pizzT/pizzT_B1_v1_RR1.wav` |
| Pizzicato | 38 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/pizzT/pizzT_D2_v1_RR1.wav` |
| Pizzicato | 43 | 1–42 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Pizz/VlnEns_Pizz_G2_v1_rr1.wav` |
| Pizzicato | 43 | 43–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Pizz/VlnEns_Pizz_G2_v2_rr1.wav` |
| Pizzicato | 45 | 1–42 | 51194 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Pizz/VlnEns_Pizz_A2_v1_rr1.wav` |
| Pizzicato | 45 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/pizzT/pizzT_A2_v1_RR1.wav` |
| Pizzicato | 45 | 43–127 | 39551 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Pizz/VlnEns_Pizz_A2_v2_rr1.wav` |
| Pizzicato | 48 | 1–127 | 69168 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/pizzT/pizzT_C3_v1_RR1.wav` |
| Pizzicato | 50 | 1–42 | 65253 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Pizz/VlnEns_Pizz_D3_v1_rr1.wav` |
| Pizzicato | 50 | 43–127 | 67165 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Pizz/VlnEns_Pizz_D3_v2_rr1.wav` |
| Pizzicato | 54 | 1–42 | 49344 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Pizz/VlnEns_Pizz_F#3_v1_rr1.wav` |
| Pizzicato | 54 | 43–127 | 37602 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Pizz/VlnEns_Pizz_F#3_v2_rr1.wav` |
| Pizzicato | 55 | 1–127 | 59233 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/pizzT/pizzT_G3_v1_RR1.wav` |
| Pizzicato | 57 | 1–42 | 35598 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Pizz/VlnEns_Pizz_A3_v1_rr1.wav` |
| Pizzicato | 57 | 43–127 | 37783 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Pizz/VlnEns_Pizz_A3_v2_rr1.wav` |
| Pizzicato | 59 | 1–127 | 82567 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/pizzT/pizzT_B3_v1_RR1.wav` |
| Pizzicato | 60 | 1–42 | 26467 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Pizz/VlnEns_Pizz_C4_v1_rr1.wav` |
| Pizzicato | 60 | 43–127 | 22737 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Pizz/VlnEns_Pizz_C4_v2_rr1.wav` |
| Pizzicato | 64 | 1–42 | 24139 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Pizz/VlnEns_Pizz_E4_v1_rr1.wav` |
| Pizzicato | 64 | 43–127 | 36674 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Pizz/VlnEns_Pizz_E4_v2_rr1.wav` |
| Pizzicato | 65 | 1–127 | 20693 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/pizzT/pizzT_F4_v1_RR1.wav` |
| Pizzicato | 67 | 1–42 | 37180 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Pizz/VlnEns_Pizz_G4_v1_rr1.wav` |
| Pizzicato | 67 | 43–127 | 23669 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Pizz/VlnEns_Pizz_G4_v2_rr1.wav` |
| Pizzicato | 71 | 1–42 | 21096 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Pizz/VlnEns_Pizz_B4_v1_rr1.wav` |
| Pizzicato | 71 | 43–127 | 22207 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Pizz/VlnEns_Pizz_B4_v2_rr1.wav` |
| Pizzicato | 74 | 1–42 | 28634 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Pizz/VlnEns_Pizz_D5_v1_rr1.wav` |
| Pizzicato | 74 | 43–127 | 19762 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Pizz/VlnEns_Pizz_D5_v2_rr1.wav` |
| Cello | 24 | 1–58 | 41721 | 8124-41721 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_C1_v1_1.wav` |
| Cello | 24 | 59–127 | 40569 | 7356-40569 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_C1_v3_1.wav` |
| Cello | 28 | 1–58 | 34905 | 11868-34905 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_E1_v1_1.wav` |
| Cello | 28 | 59–127 | 41241 | 11868-41241 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_E1_v3_1.wav` |
| Cello | 31 | 1–58 | 41337 | 8700-41337 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_G1_v1_1.wav` |
| Cello | 31 | 59–127 | 39417 | 8604-39417 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_G1_v3_1.wav` |
| Cello | 35 | 1–58 | 37593 | 12156-37593 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_B1_v1_1.wav` |
| Cello | 35 | 59–127 | 43545 | 11004-43545 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_B1_v3_1.wav` |
| Cello | 38 | 1–58 | 22761 | 6252-22761 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_D2_v1_1.wav` |
| Cello | 38 | 59–127 | 37929 | 6444-37929 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_D2_v3_1.wav` |
| Cello | 41 | 1–58 | 31497 | 11532-31497 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_F2_v1_1.wav` |
| Cello | 41 | 59–127 | 32505 | 10044-32505 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_F2_v3_1.wav` |
| Cello | 45 | 1–58 | 44409 | 11484-44409 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_A2_v1_1.wav` |
| Cello | 45 | 59–127 | 31161 | 10620-31161 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_A2_v3_1.wav` |
| Cello | 48 | 1–58 | 24297 | 7884-24297 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_C3_v1_1.wav` |
| Cello | 48 | 59–127 | 28425 | 6156-28425 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_C3_v3_1.wav` |
| Cello | 52 | 1–58 | 37641 | 7116-37641 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_E3_v1_1.wav` |
| Cello | 52 | 59–127 | 34905 | 10908-34905 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_E3_v3_1.wav` |
| Cello | 55 | 1–58 | 44553 | 12012-44553 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_G3_v1_1.wav` |
| Cello | 55 | 59–127 | 37305 | 7836-37305 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_G3_v3_1.wav` |
| Cello | 59 | 1–58 | 27273 | 7020-27273 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_B3_v1_1.wav` |
| Cello | 59 | 59–127 | 39609 | 10620-39609 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_B3_v3_1.wav` |
| Cello | 62 | 1–58 | 27177 | 7980-27177 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_D4_v1_1.wav` |
| Cello | 62 | 59–127 | 32265 | 11244-32265 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_D4_v3_1.wav` |
| Cello | 65 | 1–58 | 22569 | 5388-22569 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_F4_v1_1.wav` |
| Cello | 65 | 59–127 | 27945 | 9804-27945 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Cello Section/susvib/susvib_F4_v3_1.wav` |
| Violin | 55 | 1–64 | 30537 | 12300-30537 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_G3_p.wav` |
| Violin | 55 | 65–127 | 37833 | 5868-37833 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_G3_f.wav` |
| Violin | 57 | 1–64 | 31065 | 11772-31065 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_A3_p.wav` |
| Violin | 57 | 65–127 | 38265 | 12156-38265 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_A3_f.wav` |
| Violin | 60 | 1–64 | 41337 | 8028-41337 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_C4_p.wav` |
| Violin | 60 | 65–127 | 38889 | 9804-38889 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_C4_f.wav` |
| Violin | 64 | 1–64 | 34809 | 12252-34809 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_E4_p.wav` |
| Violin | 64 | 65–127 | 32697 | 5436-32697 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_E4_f.wav` |
| Violin | 67 | 1–64 | 31353 | 11004-31353 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_G4_p.wav` |
| Violin | 67 | 65–127 | 34425 | 11292-34425 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_G4_f.wav` |
| Violin | 69 | 1–64 | 42729 | 9612-42729 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_A4_p.wav` |
| Violin | 69 | 65–127 | 40089 | 7260-40089 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_A4_f.wav` |
| Violin | 72 | 1–64 | 40425 | 11244-40425 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_C5_p.wav` |
| Violin | 72 | 65–127 | 31881 | 11628-31881 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_C5_f.wav` |
| Violin | 76 | 1–64 | 30153 | 7404-30153 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_E5_p.wav` |
| Violin | 76 | 65–127 | 36777 | 12108-36777 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_E5_f.wav` |
| Violin | 79 | 1–64 | 34617 | 8220-34617 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_G5_p.wav` |
| Violin | 79 | 65–127 | 29337 | 12060-29337 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_G5_f.wav` |
| Violin | 81 | 1–64 | 28089 | 6780-28089 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_A5_p.wav` |
| Violin | 81 | 65–127 | 35817 | 10380-35817 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_A5_f.wav` |
| Violin | 84 | 1–64 | 39465 | 12300-39465 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_C6_p.wav` |
| Violin | 84 | 65–127 | 42921 | 10668-42921 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_C6_f.wav` |
| Violin | 88 | 1–64 | 41337 | 12060-41337 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_E6_p.wav` |
| Violin | 88 | 65–127 | 25929 | 5772-25929 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_E6_f.wav` |
| Violin | 91 | 1–64 | 36633 | 9468-36633 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_G6_p.wav` |
| Violin | 91 | 65–127 | 21609 | 5292-21609 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_G6_f.wav` |
| Violin | 93 | 1–64 | 35193 | 11004-35193 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_A6_p.wav` |
| Violin | 93 | 65–127 | 25737 | 5292-25737 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_A6_f.wav` |
| Violin | 96 | 1–64 | 38409 | 9804-38409 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_C7_p.wav` |
| Violin | 96 | 65–127 | 26649 | 10140-26649 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Violin/Arco Vib/LLVln_ArcoVib_C7_f.wav` |
| Flute | 48 | 1–58 | 29097 | 10764-29097 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Flute/susNV/LDFlute_susNV_C3_v1_1.wav` |
| Flute | 48 | 59–127 | 27897 | 11580-27897 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Flute/susNV/LDFlute_susNV_C3_v3_1.wav` |
| Flute | 52 | 1–58 | 36201 | 10860-36201 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Flute/susNV/LDFlute_susNV_E3_v1_1.wav` |
| Flute | 52 | 59–127 | 37353 | 8556-37353 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Flute/susNV/LDFlute_susNV_E3_v3_1.wav` |
| Flute | 57 | 1–58 | 39273 | 7884-39273 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Flute/susNV/LDFlute_susNV_A3_v1_1.wav` |
| Flute | 57 | 59–127 | 30777 | 10332-30777 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Flute/susNV/LDFlute_susNV_A3_v3_1.wav` |
| Flute | 60 | 1–58 | 33417 | 11244-33417 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Flute/susNV/LDFlute_susNV_C4_v1_1.wav` |
| Flute | 60 | 59–127 | 42777 | 9564-42777 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Flute/susNV/LDFlute_susNV_C4_v3_1.wav` |
| Flute | 64 | 1–58 | 36345 | 7548-36345 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Flute/susNV/LDFlute_susNV_E4_v1_1.wav` |
| Flute | 64 | 59–127 | 34473 | 12300-34473 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Flute/susNV/LDFlute_susNV_E4_v3_1.wav` |
| Flute | 69 | 1–58 | 33321 | 8364-33321 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Flute/susNV/LDFlute_susNV_A4_v1_1.wav` |
| Flute | 69 | 59–127 | 31593 | 12300-31593 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Flute/susNV/LDFlute_susNV_A4_v3_1.wav` |
| Flute | 72 | 1–42 | 29289 | 12300-29289 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Flute/susNV/LDFlute_susNV_C5_v1_1.wav` |
| Flute | 72 | 43–127 | 30969 | 12252-30969 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Flute/susNV/LDFlute_susNV_C5_v2_1.wav` |
| Flute | 76 | 1–42 | 29385 | 12300-29385 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Flute/susNV/LDFlute_susNV_E5_v1_1.wav` |
| Flute | 76 | 43–127 | 35481 | 8124-35481 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Flute/susNV/LDFlute_susNV_E5_v2_1.wav` |
| Flute | 81 | 1–58 | 30825 | 11532-30825 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Flute/susNV/LDFlute_susNV_A5_v1_1.wav` |
| Flute | 81 | 59–127 | 29961 | 8460-29961 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Flute/susNV/LDFlute_susNV_A5_v3_1.wav` |
| Flute | 84 | 1–127 | 26745 | 7164-26745 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Flute/susNV/LDFlute_susNV_C6_v1_1.wav` |
| Clarinet | 38 | 1–58 | 38169 | 12156-38169 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Clarinet/susLong/DCClar_susLong_D2_v1_rr1_sum.wav` |
| Clarinet | 38 | 59–127 | 34473 | 12108-34473 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Clarinet/susLong/DCClar_susLong_D2_v3_rr1_sum.wav` |
| Clarinet | 41 | 1–58 | 27513 | 10524-27513 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Clarinet/susLong/DCClar_susLong_F2_v1_rr1_sum.wav` |
| Clarinet | 41 | 59–127 | 32217 | 11196-32217 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Clarinet/susLong/DCClar_susLong_F2_v3_rr1_sum.wav` |
| Clarinet | 46 | 1–58 | 29865 | 7212-29865 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Clarinet/susLong/DCClar_susLong_A#2_v1_rr1_sum.wav` |
| Clarinet | 46 | 59–127 | 28905 | 12300-28905 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Clarinet/susLong/DCClar_susLong_A#2_v3_rr1_sum.wav` |
| Clarinet | 50 | 1–58 | 29241 | 9852-29241 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Clarinet/susLong/DCClar_susLong_D3_v1_rr1_sum.wav` |
| Clarinet | 50 | 59–127 | 28521 | 10476-28521 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Clarinet/susLong/DCClar_susLong_D3_v3_rr1_sum.wav` |
| Clarinet | 53 | 1–58 | 34473 | 12300-34473 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Clarinet/susLong/DCClar_susLong_F3_v1_rr1_sum.wav` |
| Clarinet | 53 | 59–127 | 25545 | 8556-25545 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Clarinet/susLong/DCClar_susLong_F3_v3_rr1_sum.wav` |
| Clarinet | 58 | 1–58 | 43065 | 11772-43065 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Clarinet/susLong/DCClar_susLong_A#3_v1_rr1_sum.wav` |
| Clarinet | 58 | 59–127 | 33657 | 12156-33657 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Clarinet/susLong/DCClar_susLong_A#3_v3_rr1_sum.wav` |
| Clarinet | 62 | 1–58 | 38889 | 12300-38889 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Clarinet/susLong/DCClar_susLong_D4_v1_rr1_sum.wav` |
| Clarinet | 62 | 59–127 | 43689 | 12300-43689 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Clarinet/susLong/DCClar_susLong_D4_v3_rr1_sum.wav` |
| Clarinet | 65 | 1–58 | 29577 | 9804-29577 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Clarinet/susLong/DCClar_susLong_F4_v1_rr1_sum.wav` |
| Clarinet | 65 | 59–127 | 24537 | 8124-24537 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Clarinet/susLong/DCClar_susLong_F4_v3_rr1_sum.wav` |
| Clarinet | 70 | 1–58 | 30057 | 12300-30057 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Clarinet/susLong/DCClar_susLong_A#4_v1_rr1_sum.wav` |
| Clarinet | 70 | 59–127 | 28473 | 10908-28473 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Clarinet/susLong/DCClar_susLong_A#4_v3_rr1_sum.wav` |
| Clarinet | 74 | 1–58 | 42441 | 12300-42441 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Clarinet/susLong/DCClar_susLong_D5_v1_rr1_sum.wav` |
| Clarinet | 74 | 59–127 | 39993 | 11004-39993 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Clarinet/susLong/DCClar_susLong_D5_v3_rr1_sum.wav` |
| Clarinet | 78 | 1–58 | 33801 | 11052-33801 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Clarinet/susLong/DCClar_susLong_F#5_v1_rr1_sum.wav` |
| Clarinet | 78 | 59–127 | 32745 | 12300-32745 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Clarinet/susLong/DCClar_susLong_F#5_v3_rr1_sum.wav` |
| Oboe | 46 | 1–58 | 27897 | 5820-27897 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Oboe/Sus/Oboe_Sus_A#2_v1_Main.wav` |
| Oboe | 46 | 59–127 | 30489 | 8412-30489 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Oboe/Sus/Oboe_Sus_A#2_v3_Main.wav` |
| Oboe | 50 | 1–58 | 28905 | 11436-28905 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Oboe/Sus/Oboe_Sus_D3_v1_Main.wav` |
| Oboe | 50 | 59–127 | 28329 | 10284-28329 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Oboe/Sus/Oboe_Sus_D3_v3_Main.wav` |
| Oboe | 53 | 1–58 | 23481 | 5532-23481 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Oboe/Sus/Oboe_Sus_F3_v1_Main.wav` |
| Oboe | 53 | 59–127 | 44553 | 11820-44553 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Oboe/Sus/Oboe_Sus_F3_v3_Main.wav` |
| Oboe | 58 | 1–58 | 29865 | 11532-29865 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Oboe/Sus/Oboe_Sus_A#3_v1_Main.wav` |
| Oboe | 58 | 59–127 | 41001 | 11724-41001 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Oboe/Sus/Oboe_Sus_A#3_v3_Main.wav` |
| Oboe | 62 | 1–58 | 25593 | 7068-25593 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Oboe/Sus/Oboe_Sus_D4_v1_Main.wav` |
| Oboe | 62 | 59–127 | 22137 | 5436-22137 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Oboe/Sus/Oboe_Sus_D4_v3_Main.wav` |
| Oboe | 65 | 1–58 | 44745 | 12300-44745 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Oboe/Sus/Oboe_Sus_F4_v1_Main.wav` |
| Oboe | 65 | 59–127 | 25929 | 9324-25929 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Oboe/Sus/Oboe_Sus_F4_v3_Main.wav` |
| Oboe | 70 | 1–58 | 35817 | 5388-35817 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Oboe/Sus/Oboe_Sus_A#4_v1_Main.wav` |
| Oboe | 70 | 59–127 | 28665 | 10908-28665 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Oboe/Sus/Oboe_Sus_A#4_v3_Main.wav` |
| Oboe | 74 | 1–58 | 29481 | 12108-29481 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Oboe/Sus/Oboe_Sus_D5_v1_Main.wav` |
| Oboe | 74 | 59–127 | 31113 | 12300-31113 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Oboe/Sus/Oboe_Sus_D5_v3_Main.wav` |
| Oboe | 77 | 1–58 | 37209 | 11004-37209 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Oboe/Sus/Oboe_Sus_F5_v1_Main.wav` |
| Oboe | 77 | 59–127 | 26553 | 7260-26553 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Oboe/Sus/Oboe_Sus_F5_v3_Main.wav` |
| Bassoon | 22 | 1–42 | 29913 | 12156-29913 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Bassoon/sus/PSBassoon_A#0_v1_1.wav` |
| Bassoon | 22 | 43–127 | 37641 | 7020-37641 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Bassoon/sus/PSBassoon_A#0_v2_1.wav` |
| Bassoon | 25 | 1–42 | 34233 | 6396-34233 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Bassoon/sus/PSBassoon_C#1_v1_1.wav` |
| Bassoon | 25 | 43–127 | 43353 | 10428-43353 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Bassoon/sus/PSBassoon_C#1_v2_1.wav` |
| Bassoon | 29 | 1–42 | 43209 | 12300-43209 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Bassoon/sus/PSBassoon_F1_v1_1.wav` |
| Bassoon | 29 | 43–127 | 35337 | 12012-35337 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Bassoon/sus/PSBassoon_F1_v2_1.wav` |
| Bassoon | 34 | 1–42 | 28617 | 11244-28617 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Bassoon/sus/PSBassoon_A#1_v1_1.wav` |
| Bassoon | 34 | 43–127 | 35625 | 12204-35625 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Bassoon/sus/PSBassoon_A#1_v2_1.wav` |
| Bassoon | 36 | 1–42 | 33177 | 5436-33177 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Bassoon/sus/PSBassoon_C2_v1_1.wav` |
| Bassoon | 36 | 43–127 | 42057 | 12300-42057 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Bassoon/sus/PSBassoon_C2_v2_1.wav` |
| Bassoon | 43 | 1–42 | 31545 | 11772-31545 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Bassoon/sus/PSBassoon_G2_v1_1.wav` |
| Bassoon | 43 | 43–127 | 32073 | 12300-32073 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Bassoon/sus/PSBassoon_G2_v2_1.wav` |
| Bassoon | 48 | 1–42 | 35817 | 12300-35817 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Bassoon/sus/PSBassoon_C3_v1_1.wav` |
| Bassoon | 48 | 43–127 | 40041 | 10284-40041 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Bassoon/sus/PSBassoon_C3_v2_1.wav` |
| Bassoon | 51 | 1–42 | 30057 | 12108-30057 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Bassoon/sus/PSBassoon_D#3_v1_1.wav` |
| Bassoon | 51 | 43–127 | 42729 | 12300-42729 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Bassoon/sus/PSBassoon_D#3_v2_1.wav` |
| Bassoon | 56 | 1–42 | 29961 | 9324-29961 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Bassoon/sus/PSBassoon_G#3_v1_1.wav` |
| Bassoon | 56 | 43–127 | 33849 | 12252-33849 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Bassoon/sus/PSBassoon_G#3_v2_1.wav` |
| Bassoon | 57 | 1–42 | 34281 | 9324-34281 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Bassoon/sus/PSBassoon_A3_v1_1.wav` |
| Bassoon | 57 | 43–127 | 43977 | 12300-43977 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Bassoon/sus/PSBassoon_A3_v2_1.wav` |
| Bassoon | 60 | 1–42 | 34521 | 8988-34521 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Bassoon/sus/PSBassoon_C4_v1_1.wav` |
| Bassoon | 60 | 43–127 | 22665 | 6060-22665 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Bassoon/sus/PSBassoon_C4_v2_1.wav` |
| Bassoon | 63 | 1–127 | 25833 | 8364-25833 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Bassoon/sus/PSBassoon_D#4_v2_1.wav` |
| Trumpet | 41 | 1–58 | 40569 | 12252-40569 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/sus/Sum_SHTrumpet_sus_F2_v1_rr1.wav` |
| Trumpet | 41 | 59–127 | 35049 | 11916-35049 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/sus/Sum_SHTrumpet_sus_F2_v3_rr1.wav` |
| Trumpet | 45 | 1–58 | 31161 | 6204-31161 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/sus/Sum_SHTrumpet_sus_A2_v1_rr1.wav` |
| Trumpet | 45 | 59–127 | 40713 | 12300-40713 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/sus/Sum_SHTrumpet_sus_A2_v3_rr1.wav` |
| Trumpet | 48 | 1–58 | 30825 | 12300-30825 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/sus/Sum_SHTrumpet_sus_C3_v1_rr1.wav` |
| Trumpet | 48 | 59–127 | 32217 | 5820-32217 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/sus/Sum_SHTrumpet_sus_C3_v3_rr1.wav` |
| Trumpet | 51 | 1–58 | 37689 | 8124-37689 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/sus/Sum_SHTrumpet_sus_D#3_v1_rr1.wav` |
| Trumpet | 51 | 59–127 | 30633 | 8556-30633 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/sus/Sum_SHTrumpet_sus_D#3_v3_rr1.wav` |
| Trumpet | 55 | 1–58 | 34857 | 6636-34857 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/sus/Sum_SHTrumpet_sus_G3_v1_rr1.wav` |
| Trumpet | 55 | 59–127 | 40953 | 9372-40953 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/sus/Sum_SHTrumpet_sus_G3_v3_rr1.wav` |
| Trumpet | 58 | 1–58 | 40041 | 11436-40041 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/sus/Sum_SHTrumpet_sus_A#3_v1_rr1.wav` |
| Trumpet | 58 | 59–127 | 35337 | 5292-35337 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/sus/Sum_SHTrumpet_sus_A#3_v3_rr1.wav` |
| Trumpet | 62 | 1–58 | 30009 | 5916-30009 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/sus/Sum_SHTrumpet_sus_D4_v1_rr1.wav` |
| Trumpet | 62 | 59–127 | 28377 | 10524-28377 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/sus/Sum_SHTrumpet_sus_D4_v3_rr1.wav` |
| Trumpet | 65 | 1–58 | 36969 | 5292-36969 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/sus/Sum_SHTrumpet_sus_F4_v1_rr1.wav` |
| Trumpet | 65 | 59–127 | 40953 | 11292-40953 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/sus/Sum_SHTrumpet_sus_F4_v3_rr1.wav` |
| Trumpet | 69 | 1–58 | 32169 | 9036-32169 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/sus/Sum_SHTrumpet_sus_A4_v1_rr1.wav` |
| Trumpet | 69 | 59–127 | 35145 | 6060-35145 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/sus/Sum_SHTrumpet_sus_A4_v3_rr1.wav` |
| Trumpet | 72 | 1–58 | 29721 | 11772-29721 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/sus/Sum_SHTrumpet_sus_C5_v1_rr1.wav` |
| Trumpet | 72 | 59–127 | 26361 | 8796-26361 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/sus/Sum_SHTrumpet_sus_C5_v3_rr1.wav` |
| Horn | 21 | 1–127 | 45465 | 12156-45465 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/F Horn/sus/MOHorn_sus_A0_v1_1.wav` |
| Horn | 24 | 1–58 | 43785 | 12300-43785 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/F Horn/sus/MOHorn_sus_C1_v1_1.wav` |
| Horn | 24 | 59–127 | 41241 | 11100-41241 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/F Horn/sus/MOHorn_sus_C1_v3_1.wav` |
| Horn | 27 | 1–58 | 44505 | 12156-44505 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/F Horn/sus/MOHorn_sus_D#1_v1_1.wav` |
| Horn | 27 | 59–127 | 29865 | 8364-29865 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/F Horn/sus/MOHorn_sus_D#1_v3_1.wav` |
| Horn | 31 | 1–58 | 28185 | 8412-28185 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/F Horn/sus/MOHorn_sus_G1_v1_1.wav` |
| Horn | 31 | 59–127 | 32169 | 12012-32169 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/F Horn/sus/MOHorn_sus_G1_v3_1.wav` |
| Horn | 34 | 1–58 | 30921 | 10188-30921 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/F Horn/sus/MOHorn_sus_A#1_v1_1.wav` |
| Horn | 34 | 59–127 | 31929 | 12252-31929 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/F Horn/sus/MOHorn_sus_A#1_v3_1.wav` |
| Horn | 38 | 1–70 | 26601 | 7020-26601 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/F Horn/sus/MOHorn_sus_D2_v1_1.wav` |
| Horn | 38 | 71–127 | 38169 | 5916-38169 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/F Horn/sus/MOHorn_sus_D2_v4_1.wav` |
| Horn | 41 | 1–58 | 29097 | 12300-29097 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/F Horn/sus/MOHorn_sus_F2_v1_1.wav` |
| Horn | 41 | 59–127 | 34665 | 12012-34665 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/F Horn/sus/MOHorn_sus_F2_v3_1.wav` |
| Horn | 45 | 1–58 | 29097 | 12300-29097 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/F Horn/sus/MOHorn_sus_A2_v1_1.wav` |
| Horn | 45 | 59–127 | 28713 | 9324-28713 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/F Horn/sus/MOHorn_sus_A2_v3_1.wav` |
| Horn | 48 | 1–70 | 37737 | 5292-37737 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/F Horn/sus/MOHorn_sus_C3_v1_1.wav` |
| Horn | 48 | 71–127 | 34617 | 6588-34617 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/F Horn/sus/MOHorn_sus_C3_v4_1.wav` |
| Horn | 62 | 1–127 | 28809 | 7404-28809 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/F Horn/sus/MOHorn_sus_D4_v1_1.wav` |
| Horn | 65 | 1–127 | 31401 | 11052-31401 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/F Horn/sus/MOHorn_sus_F4_v1_1.wav` |
| Trombone | 22 | 1–42 | 28281 | 11292-28281 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tenor Trombone/sus/tenortbn_sus_A#0_v1_1.wav` |
| Trombone | 22 | 43–127 | 41337 | 11484-41337 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tenor Trombone/sus/tenortbn_sus_A#0_v2_1.wav` |
| Trombone | 25 | 1–42 | 43689 | 10764-43689 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tenor Trombone/sus/tenortbn_sus_C#1_v1_1.wav` |
| Trombone | 25 | 43–127 | 32409 | 11580-32409 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tenor Trombone/sus/tenortbn_sus_C#1_v2_1.wav` |
| Trombone | 27 | 1–58 | 32553 | 12204-32553 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tenor Trombone/sus/tenortbn_sus_D#1_v1_1.wav` |
| Trombone | 27 | 59–127 | 35385 | 7068-35385 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tenor Trombone/sus/tenortbn_sus_D#1_v3_1.wav` |
| Trombone | 29 | 1–58 | 33945 | 10620-33945 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tenor Trombone/sus/tenortbn_sus_F1_v1_1.wav` |
| Trombone | 29 | 59–127 | 34425 | 5532-34425 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tenor Trombone/sus/tenortbn_sus_F1_v3_1.wav` |
| Trombone | 34 | 1–58 | 29433 | 11676-29433 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tenor Trombone/sus/tenortbn_sus_A#1_v1_1.wav` |
| Trombone | 34 | 59–127 | 41481 | 11244-41481 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tenor Trombone/sus/tenortbn_sus_A#1_v3_1.wav` |
| Trombone | 38 | 1–58 | 30729 | 9804-30729 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tenor Trombone/sus/tenortbn_sus_D2_v1_1.wav` |
| Trombone | 38 | 59–127 | 31593 | 10668-31593 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tenor Trombone/sus/tenortbn_sus_D2_v3_1.wav` |
| Trombone | 41 | 1–58 | 33417 | 12108-33417 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tenor Trombone/sus/tenortbn_sus_F2_v1_1.wav` |
| Trombone | 41 | 59–127 | 27081 | 10572-27081 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tenor Trombone/sus/tenortbn_sus_F2_v3_1.wav` |
| Trombone | 48 | 1–58 | 28665 | 10716-28665 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tenor Trombone/sus/tenortbn_sus_C3_v1_1.wav` |
| Trombone | 48 | 59–127 | 35193 | 11676-35193 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tenor Trombone/sus/tenortbn_sus_C3_v3_1.wav` |
| Trombone | 49 | 1–58 | 44265 | 12300-44265 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tenor Trombone/sus/tenortbn_sus_C#3_v1_1.wav` |
| Trombone | 49 | 59–127 | 44553 | 12108-44553 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tenor Trombone/sus/tenortbn_sus_C#3_v3_1.wav` |
| Trombone | 51 | 1–58 | 31545 | 9180-31545 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tenor Trombone/sus/tenortbn_sus_D#3_v1_1.wav` |
| Trombone | 51 | 59–127 | 37977 | 6684-37977 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tenor Trombone/sus/tenortbn_sus_D#3_v3_1.wav` |
| Trombone | 53 | 1–58 | 42393 | 10236-42393 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tenor Trombone/sus/tenortbn_sus_F3_v1_1.wav` |
| Trombone | 53 | 59–127 | 42825 | 12300-42825 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tenor Trombone/sus/tenortbn_sus_F3_v3_1.wav` |
| Harp | 28 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Concert Harp/KSHarp_E1_f1.wav` |
| Harp | 31 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Concert Harp/KSHarp_G1_f1.wav` |
| Harp | 35 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Concert Harp/KSHarp_B1_f1.wav` |
| Harp | 38 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Concert Harp/KSHarp_D2_f1.wav` |
| Harp | 41 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Concert Harp/KSHarp_F2_f1.wav` |
| Harp | 45 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Concert Harp/KSHarp_A2_f1.wav` |
| Harp | 48 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Concert Harp/KSHarp_C3_f2.wav` |
| Harp | 52 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Concert Harp/KSHarp_E3_f1.wav` |
| Harp | 55 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Concert Harp/KSHarp_G3_f1.wav` |
| Harp | 59 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Concert Harp/KSHarp_B3_f1.wav` |
| Harp | 62 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Concert Harp/KSHarp_D4_f1.wav` |
| Harp | 65 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Concert Harp/KSHarp_F4_f1.wav` |
| Harp | 69 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Concert Harp/KSHarp_A4_f1.wav` |
| Harp | 72 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Concert Harp/KSHarp_C5_f1.wav` |
| Harp | 76 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Concert Harp/KSHarp_E5_f1.wav` |
| Harp | 79 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Concert Harp/KSHarp_G5_f1.wav` |
| Harp | 83 | 1–127 | 122211 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Concert Harp/KSHarp_B5_f1.wav` |
| Harp | 86 | 1–127 | 71738 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Concert Harp/KSHarp_D6_f1.wav` |
| Harp | 89 | 1–127 | 89914 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Concert Harp/KSHarp_F6_f1.wav` |
| Harp | 93 | 1–127 | 57939 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Concert Harp/KSHarp_A6_f1.wav` |
| Harp | 95 | 1–127 | 38673 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Concert Harp/KSHarp_B6_f1.wav` |
| Harp | 98 | 1–127 | 52032 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Concert Harp/KSHarp_D7_f1.wav` |
| Harp | 101 | 1–127 | 25676 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Concert Harp/KSHarp_F7_f1.wav` |
| Marimba | 29 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Marimba/Marimba_hit_Outrigger_F1_loud_01.wav` |
| Marimba | 36 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Marimba/Marimba_hit_Outrigger_C2_loud_01.wav` |
| Marimba | 43 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Marimba/Marimba_hit_Outrigger_G2_loud_01.wav` |
| Marimba | 47 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Marimba/Marimba_hit_Outrigger_B2_loud_01.wav` |
| Marimba | 53 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Marimba/Marimba_hit_Outrigger_F3_loud_01.wav` |
| Marimba | 60 | 1–127 | 80758 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Marimba/Marimba_hit_Outrigger_C4_loud_01.wav` |
| Marimba | 67 | 1–127 | 50856 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Marimba/Marimba_hit_Outrigger_G4_loud_01.wav` |
| Marimba | 71 | 1–127 | 47682 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Marimba/Marimba_hit_Outrigger_B4_loud_01.wav` |
| Marimba | 77 | 1–127 | 53641 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Marimba/Marimba_hit_Outrigger_F5_loud_01.wav` |
| Marimba | 84 | 1–127 | 37955 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Marimba/Marimba_hit_Outrigger_C6_loud_01.wav` |
| Organ | 24 | 1–127 | 29625 | 7740-29625 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Pipe Organ/Loud/Rode_Man3Open_C1.wav` |
| Organ | 30 | 1–127 | 31497 | 6924-31497 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Pipe Organ/Loud/Rode_Man3Open_F#1.wav` |
| Organ | 33 | 1–127 | 24825 | 8028-24825 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Pipe Organ/Loud/Rode_Man3Open_A1.wav` |
| Organ | 39 | 1–127 | 32553 | 11052-32553 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Pipe Organ/Loud/Rode_Man3Open_D#2.wav` |
| Organ | 45 | 1–127 | 23625 | 6060-23625 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Pipe Organ/Loud/Rode_Man3Open_A2.wav` |
| Organ | 48 | 1–127 | 30825 | 9804-30825 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Pipe Organ/Loud/Rode_Man3Open_C3.wav` |
| Organ | 54 | 1–127 | 29097 | 9516-29097 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Pipe Organ/Loud/Rode_Man3Open_F#3.wav` |
| Organ | 60 | 1–127 | 33033 | 8844-33033 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Pipe Organ/Loud/Rode_Man3Open_C4.wav` |
| Organ | 63 | 1–127 | 38217 | 11532-38217 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Pipe Organ/Loud/Rode_Man3Open_D#4.wav` |
| Organ | 69 | 1–127 | 30153 | 6540-30153 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Pipe Organ/Loud/Rode_Man3Open_A4.wav` |
| Organ | 75 | 1–127 | 29001 | 9516-29001 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Pipe Organ/Loud/Rode_Man3Open_D#5.wav` |
| Organ | 78 | 1–127 | 33273 | 12156-33273 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Pipe Organ/Loud/Rode_Man3Open_F#5.wav` |
| Organ | 84 | 1–127 | 26121 | 9708-26121 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Pipe Organ/Loud/Rode_Man3Open_C6.wav` |
| ReedTenor | 32 | 1–72 | 29913 | 12252-29913 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_G#1_vl2_rr1.wav` |
| ReedTenor | 32 | 73–127 | 38553 | 11964-38553 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_G#1_vl3_rr1.wav` |
| ReedTenor | 34 | 1–72 | 28425 | 11052-28425 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_A#1_vl2_rr1.wav` |
| ReedTenor | 34 | 73–127 | 27897 | 10524-27897 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_A#1_vl3_rr1.wav` |
| ReedTenor | 38 | 1–72 | 30825 | 12300-30825 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_D2_vl2_rr1.wav` |
| ReedTenor | 38 | 73–127 | 32121 | 11196-32121 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_D2_vl3_rr1.wav` |
| ReedTenor | 40 | 1–72 | 39993 | 11868-39993 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_E2_vl2_rr1.wav` |
| ReedTenor | 40 | 73–127 | 36345 | 11964-36345 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_E2_vl3_rr1.wav` |
| ReedTenor | 44 | 1–72 | 35865 | 12252-35865 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_G#2_vl2_rr1.wav` |
| ReedTenor | 44 | 73–127 | 42921 | 9324-42921 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_G#2_vl3_rr1.wav` |
| ReedTenor | 46 | 1–72 | 42489 | 12252-42489 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_A#2_vl2_rr1.wav` |
| ReedTenor | 46 | 73–127 | 29145 | 11772-29145 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_A#2_vl3_rr1.wav` |
| ReedTenor | 50 | 1–72 | 31977 | 11052-31977 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_D3_vl2_rr1.wav` |
| ReedTenor | 50 | 73–127 | 33129 | 12204-33129 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_D3_vl3_rr1.wav` |
| ReedTenor | 52 | 1–72 | 43257 | 11388-43257 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_E3_vl2_rr1.wav` |
| ReedTenor | 52 | 73–127 | 31305 | 11340-31305 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_E3_vl3_rr1.wav` |
| ReedTenor | 56 | 1–72 | 43929 | 12252-43929 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_G#3_vl2_rr1.wav` |
| ReedTenor | 56 | 73–127 | 30009 | 11388-30009 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_G#3_vl3_rr1.wav` |
| ReedTenor | 58 | 1–72 | 38841 | 8508-38841 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_A#3_vl2_rr1.wav` |
| ReedTenor | 58 | 73–127 | 29625 | 12252-29625 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_A#3_vl3_rr1.wav` |
| ReedTenor | 62 | 1–72 | 23913 | 6444-23913 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_D4_vl2_rr1.wav` |
| ReedTenor | 62 | 73–127 | 23817 | 7020-23817 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_D4_vl3_rr1.wav` |
| ReedTenor | 64 | 1–72 | 30009 | 12252-30009 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_E4_vl2_rr1.wav` |
| ReedTenor | 64 | 73–127 | 25785 | 6684-25785 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_E4_vl3_rr1.wav` |
| ReedTenor | 68 | 1–72 | 33321 | 11724-33321 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_G#4_vl2_rr1.wav` |
| ReedTenor | 68 | 73–127 | 33417 | 12300-33417 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_G#4_vl3_rr1.wav` |
| ReedTenor | 70 | 1–72 | 26985 | 6636-26985 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_A#4_vl2_rr1.wav` |
| ReedTenor | 70 | 73–127 | 27705 | 10332-27705 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_A#4_vl3_rr1.wav` |
| ReedTenor | 74 | 1–72 | 39801 | 11292-39801 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_D5_vl2_rr1.wav` |
| ReedTenor | 74 | 73–127 | 38121 | 12204-38121 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_D5_vl3_rr1.wav` |
| ReedTenor | 76 | 1–72 | 39369 | 11916-39369 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_E5_vl2_rr1.wav` |
| ReedTenor | 76 | 73–127 | 40521 | 7020-40521 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato/BrettTenor_NV_Main_E5_vl3_rr1.wav` |
| Kalimba | 31 | 1–127 | 110250 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Plucked Idiophones/Kalimba, Tanzania/MBira3_pluck_Main_G1_k12_50_100_rr2.wav` |
| Kalimba | 32 | 1–127 | 110250 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Plucked Idiophones/Kalimba, Tanzania/MBira3_pluck_Main_G#1_k11_50_100_rr2.wav` |
| Kalimba | 35 | 1–127 | 110250 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Plucked Idiophones/Kalimba, Tanzania/MBira3_pluck_Main_B1_k13_50_100_rr2.wav` |
| Kalimba | 37 | 1–127 | 110250 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Plucked Idiophones/Kalimba, Tanzania/MBira3_pluck_Main_C#2_k10_50_100_rr2.wav` |
| Kalimba | 39 | 1–127 | 110250 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Plucked Idiophones/Kalimba, Tanzania/MBira3_pluck_Main_D#2_k14_50_100_rr2.wav` |
| Kalimba | 41 | 1–127 | 110250 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Plucked Idiophones/Kalimba, Tanzania/MBira3_pluck_Main_F2_k9alt_50_100_rr2.wav` |
| Kalimba | 43 | 1–127 | 110250 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Plucked Idiophones/Kalimba, Tanzania/MBira3_pluck_Main_G2_k15_50_100_rr2.wav` |
| Kalimba | 46 | 1–127 | 110250 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Plucked Idiophones/Kalimba, Tanzania/MBira3_pluck_Main_A#2_k8_50_100_rr2.wav` |
| Kalimba | 49 | 1–127 | 86817 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Plucked Idiophones/Kalimba, Tanzania/MBira3_pluck_Main_C#3_k16_50_100_rr2.wav` |
| Kalimba | 51 | 1–127 | 110250 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Plucked Idiophones/Kalimba, Tanzania/MBira3_pluck_Main_D#3_k7_50_100_rr2.wav` |
| Kalimba | 53 | 1–127 | 99957 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Plucked Idiophones/Kalimba, Tanzania/MBira3_pluck_Main_F3_k17_50_100_rr2.wav` |
| Kalimba | 55 | 1–127 | 97475 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Plucked Idiophones/Kalimba, Tanzania/MBira3_pluck_Main_G3_k6_50_100_rr2.wav` |
| Kalimba | 58 | 1–127 | 60748 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Plucked Idiophones/Kalimba, Tanzania/MBira3_pluck_Main_A#3_k18_50_100_rr2.wav` |
| Kalimba | 61 | 1–127 | 74231 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Plucked Idiophones/Kalimba, Tanzania/MBira3_pluck_Main_C#4_k5_50_100_rr2.wav` |
| Kalimba | 62 | 1–127 | 53643 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Plucked Idiophones/Kalimba, Tanzania/MBira3_pluck_Main_D4_k19_50_100_rr2.wav` |
| Kalimba | 63 | 1–127 | 47383 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Plucked Idiophones/Kalimba, Tanzania/MBira3_pluck_Main_D#4_k20_50_100_rr2.wav` |
| Kalimba | 65 | 1–127 | 38768 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Plucked Idiophones/Kalimba, Tanzania/MBira3_pluck_Main_F4_k21_50_100_rr2.wav` |
| Kalimba | 67 | 1–127 | 51764 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Plucked Idiophones/Kalimba, Tanzania/MBira3_pluck_Main_G4_k22_50_100_rr2.wav` |
| Kalimba | 70 | 1–127 | 38411 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Plucked Idiophones/Kalimba, Tanzania/MBira3_pluck_Main_A#4_k2_50_100_rr2.wav` |
| Kalimba | 71 | 1–127 | 34847 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Plucked Idiophones/Kalimba, Tanzania/MBira3_pluck_Main_B4_k23_50_100_rr2.wav` |
| Kalimba | 73 | 1–127 | 52435 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Plucked Idiophones/Kalimba, Tanzania/MBira3_pluck_Main_C#5_k24_50_100_rr2.wav` |
| Kalimba | 76 | 1–127 | 55037 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Plucked Idiophones/Kalimba, Tanzania/MBira3_pluck_Main_E5_k25_50_100_rr2.wav` |
| Kalimba | 78 | 1–127 | 59193 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Plucked Idiophones/Kalimba, Tanzania/MBira3_pluck_Main_F#5_k1_50_100_rr2.wav` |
| Kalimba | 80 | 1–127 | 46024 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Plucked Idiophones/Kalimba, Tanzania/MBira3_pluck_Main_G#5_k26_50_100_rr2.wav` |
| Kalimba | 85 | 1–127 | 60047 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Plucked Idiophones/Kalimba, Tanzania/MBira3_pluck_Main_C#6_k27_50_100_rr2.wav` |
| Tubes | 24 | 1–127 | 176400 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Tubular Bells 3 - Legacy/chimes_C1.ogg` |
| Tubes | 26 | 1–127 | 176400 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Tubular Bells 3 - Legacy/chimes_D1.ogg` |
| Tubes | 28 | 1–127 | 176400 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Tubular Bells 3 - Legacy/chimes_E1.ogg` |
| Tubes | 30 | 1–127 | 176400 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Tubular Bells 3 - Legacy/chimes_F#1.ogg` |
| Tubes | 32 | 1–127 | 176400 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Tubular Bells 3 - Legacy/chimes_G#1.ogg` |
| Tubes | 34 | 1–127 | 176400 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Tubular Bells 3 - Legacy/chimes_A#1.ogg` |
| Tubes | 36 | 1–127 | 176400 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Tubular Bells 3 - Legacy/chimes_C2.ogg` |
| Tubes | 38 | 1–127 | 176400 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Tubular Bells 3 - Legacy/chimes_D2.ogg` |
| Tubes | 40 | 1–127 | 176400 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Tubular Bells 3 - Legacy/chimes_E2.ogg` |
| Tubes | 41 | 1–127 | 176400 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Tubular Bells 3 - Legacy/chimes_F2.ogg` |
| Glock | 67 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Glock/glock_medium_G4.wav` |
| Glock | 72 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Glock/glock_medium_C5.wav` |
| Glock | 79 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Glock/glock_medium_G5.wav` |
| Glock | 84 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Glock/glock_medium_C6.wav` |
| Glock | 91 | 1–127 | 132300 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Glock/glock_medium_G6.wav` |
| Glock | 96 | 1–127 | 52528 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Glock/glock_medium_C7.wav` |
| BassDrum | 34 | 1–127 | 54472 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Membranophones/Struck Membranophones/Bass Drum 1/BDrumNew_hit_v2_rr1_Sum.wav` |
| BassDrum | 35 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Membranophones/Struck Membranophones/Bass Drum 1/BDrumNew_hit_v7_rr1_Sum.wav` |
| BassDrum | 36 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Membranophones/Struck Membranophones/Bass Drum 1/BDrumNew_hit_v5_rr1_Sum.wav` |
| BassDrum | 37 | 1–127 | 68947 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Membranophones/Struck Membranophones/Bass Drum 1/BDrumNew_hit_v3_rr1_Sum.wav` |
| Snare | 38 | 1–127 | 44445 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Membranophones/Struck Membranophones/Snare Drum, Modern 3/Snare4_HitSN_v5_rr1_Mid.wav` |
| Snare | 40 | 1–127 | 34474 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Membranophones/Struck Membranophones/Snare Drum, Modern 3/Snare4_Xstick_v2_rr1_Mid.wav` |
| Snare | 42 | 1–127 | 44669 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Membranophones/Struck Membranophones/Snare Drum, Modern 3/Snare4_HitSN_v4_rr1_Mid.wav` |
| Snare | 43 | 1–127 | 33086 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Membranophones/Struck Membranophones/Snare Drum, Modern 3/Snare4_taps_v4_rr1_Mid.wav` |
| Hat | 42 | 1–127 | 46729 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Hi-Hat Cymbal/HiHat_HitC_v1_rr1_Mid.wav` |
| Hat | 44 | 1–127 | 41775 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Hi-Hat Cymbal/HiHat_HitC_v2_rr1_Mid.wav` |
| Hat | 46 | 1–127 | 24102 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Hi-Hat Cymbal/HiHat_Close_rr1_Mid.wav` |
| Hat | 49 | 1–127 | 66150 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Hi-Hat Cymbal/HiHat_HitO_rr1_Mid.wav` |
| Hat | 50 | 1–127 | 25781 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Hi-Hat Cymbal/HiHat_HitC_v3_rr1_Mid.wav` |
| Hat | 51 | 1–127 | 24935 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Hi-Hat Cymbal/HiHat_HitC_v4_rr1_Mid.wav` |
| Tom | 45 | 1–127 | 79380 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Membranophones/Struck Membranophones/Tom 1/Mallet/TomH_RollM_v1_rr1_Mid.wav` |
| Tom | 47 | 1–127 | 79380 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Membranophones/Struck Membranophones/Tom 1/Mallet/TomH_RollM_v2_rr1_Mid.wav` |
| Tom | 48 | 1–127 | 46899 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Membranophones/Struck Membranophones/Tom 1/Mallet/TomH_HitM_v3_rr1_Mid.wav` |
| Tom | 50 | 1–127 | 76812 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Membranophones/Struck Membranophones/Tom 1/TomH_rimS_v4_rr1_Mid.wav` |
| Cymbal | 49 | 1–127 | 154350 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Suspended Cymbal 1/susCymb1_cresc_1.5s.wav` |
| Cymbal | 51 | 1–127 | 154350 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Suspended Cymbal 1/susCymb1_hit_fff1.wav` |
| Cymbal | 57 | 1–127 | 154350 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Suspended Cymbal 1/susCymb1_scrape_1.wav` |
| Conga | 62 | 1–127 | 25745 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Membranophones/Struck Membranophones/Conga/Conga_HitFM_v1_rr1_Sum.wav` |
| Conga | 63 | 1–127 | 35171 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Membranophones/Struck Membranophones/Conga/Conga_HitFM_v2_rr1_Sum.wav` |
| Conga | 64 | 1–127 | 40081 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Membranophones/Struck Membranophones/Conga/Conga_HitN_v3_rr1_Sum.wav` |
| Conga | 67 | 1–127 | 37564 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Membranophones/Struck Membranophones/Conga/Tumba_HitN_v4_rr1_Sum.wav` |
| Timpani | 36 | 1–127 | 123479 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Timpani/Timpani1_Hit_v3_rr1_Sum.wav` |
| Timpani | 41 | 1–127 | 110263 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Timpani/Timpani2_Hit_v4_rr1_Sum.wav` |
| Timpani | 45 | 1–127 | 123479 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Timpani/Timpani3_Hit_v4_rr1_Sum.wav` |
| Timpani | 50 | 1–127 | 114072 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Timpani/Timpani4_Hit_v4_rr1_Sum.wav` |
| Timpani | 53 | 1–127 | 121988 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Timpani/Timpani5_Hit_v4_rr1_Sum.wav` |
| Contrabass | 16 | 1–58 | 27129 | 6780-27129 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Contrabass/SusNV/BKCtbss_SusNV_E0_v1_rr1.wav` |
| Contrabass | 16 | 59–127 | 31017 | 11724-31017 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Contrabass/SusNV/BKCtbss_SusNV_E0_v3_rr1.wav` |
| Contrabass | 19 | 1–58 | 40041 | 9228-40041 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Contrabass/SusNV/BKCtbss_SusNV_G0_v1_rr1.wav` |
| Contrabass | 19 | 59–127 | 29289 | 8364-29289 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Contrabass/SusNV/BKCtbss_SusNV_G0_v3_rr1.wav` |
| Contrabass | 22 | 1–58 | 36777 | 12204-36777 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Contrabass/SusNV/BKCtbss_SusNV_A#0_v1_rr1.wav` |
| Contrabass | 22 | 59–127 | 41721 | 11868-41721 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Contrabass/SusNV/BKCtbss_SusNV_A#0_v3_rr1.wav` |
| Contrabass | 24 | 1–58 | 31833 | 10524-31833 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Contrabass/SusNV/BKCtbss_SusNV_C1_v1_rr1.wav` |
| Contrabass | 24 | 59–127 | 30057 | 10764-30057 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Contrabass/SusNV/BKCtbss_SusNV_C1_v3_rr1.wav` |
| Contrabass | 28 | 1–58 | 45321 | 12108-45321 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Contrabass/SusNV/BKCtbss_SusNV_E1_v1_rr1.wav` |
| Contrabass | 28 | 59–127 | 33849 | 9180-33849 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Contrabass/SusNV/BKCtbss_SusNV_E1_v3_rr1.wav` |
| Contrabass | 30 | 1–58 | 34377 | 12300-34377 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Contrabass/SusNV/BKCtbss_SusNV_F#1_v1_rr1.wav` |
| Contrabass | 30 | 59–127 | 35673 | 12156-35673 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Contrabass/SusNV/BKCtbss_SusNV_F#1_v3_rr1.wav` |
| Contrabass | 33 | 1–58 | 41001 | 10668-41001 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Contrabass/SusNV/BKCtbss_SusNV_A1_v1_rr1.wav` |
| Contrabass | 33 | 59–127 | 38889 | 12108-38889 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Contrabass/SusNV/BKCtbss_SusNV_A1_v3_rr1.wav` |
| Contrabass | 37 | 1–58 | 44265 | 12300-44265 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Contrabass/SusNV/BKCtbss_SusNV_C#2_v1_rr1.wav` |
| Contrabass | 37 | 59–127 | 32553 | 11724-32553 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Contrabass/SusNV/BKCtbss_SusNV_C#2_v3_rr1.wav` |
| Contrabass | 40 | 1–58 | 30393 | 12156-30393 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Contrabass/SusNV/BKCtbss_SusNV_E2_v1_rr1.wav` |
| Contrabass | 40 | 59–127 | 29577 | 10284-29577 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Contrabass/SusNV/BKCtbss_SusNV_E2_v3_rr1.wav` |
| Contrabass | 44 | 1–58 | 27801 | 6012-27801 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Contrabass/SusNV/BKCtbss_SusNV_G#2_v1_rr1.wav` |
| Contrabass | 44 | 59–127 | 28569 | 12156-28569 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Contrabass/SusNV/BKCtbss_SusNV_G#2_v3_rr1.wav` |
| Contrabass | 47 | 1–58 | 43353 | 12060-43353 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Contrabass/SusNV/BKCtbss_SusNV_B2_v1_rr1.wav` |
| Contrabass | 47 | 59–127 | 29337 | 12252-29337 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Solo Contrabass/SusNV/BKCtbss_SusNV_B2_v3_rr1.wav` |
| Piccolo | 67 | 1–127 | 27177 | 10764-27177 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Piccolo/Sus/piccolo_G4_sustain1.wav` |
| Piccolo | 72 | 1–127 | 32361 | 11148-32361 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Piccolo/Sus/piccolo_C5_sustain1.wav` |
| Piccolo | 79 | 1–127 | 34665 | 5676-34665 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Piccolo/Sus/piccolo_G5_sustain1.wav` |
| Piccolo | 84 | 1–127 | 30297 | 8796-30297 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Piccolo/Sus/piccolo_C6_sustain1.wav` |
| Piccolo | 91 | 1–127 | 24777 | 8076-24777 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Woodwinds/Piccolo/Sus/piccolo_G6_sustain1.wav` |
| Viola | 36 | 1–42 | 44025 | 12060-44025 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_C2_v1_1.wav` |
| Viola | 36 | 43–127 | 38073 | 11004-38073 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_C2_v2_1.wav` |
| Viola | 38 | 1–42 | 21801 | 5292-21801 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_D2_v1_1.wav` |
| Viola | 38 | 43–127 | 41385 | 8268-41385 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_D2_v2_1.wav` |
| Viola | 43 | 1–42 | 40137 | 7020-40137 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_G2_v1_1.wav` |
| Viola | 43 | 43–127 | 41913 | 12252-41913 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_G2_v2_1.wav` |
| Viola | 47 | 1–42 | 27609 | 7740-27609 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_B2_v1_1.wav` |
| Viola | 47 | 43–127 | 22089 | 5484-22089 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_B2_v2_1.wav` |
| Viola | 50 | 1–42 | 27417 | 10812-27417 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_D3_v1_1.wav` |
| Viola | 50 | 43–127 | 27369 | 7212-27369 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_D3_v2_1.wav` |
| Viola | 53 | 1–42 | 29673 | 12204-29673 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_F3_v1_1.wav` |
| Viola | 53 | 43–127 | 37929 | 5292-37929 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_F3_v2_1.wav` |
| Viola | 57 | 1–42 | 46185 | 12300-46185 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_A3_v1_1.wav` |
| Viola | 57 | 43–127 | 27417 | 9852-27417 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_A3_v2_1.wav` |
| Viola | 60 | 1–42 | 42969 | 11292-42969 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_C4_v1_1.wav` |
| Viola | 60 | 43–127 | 23529 | 6636-23529 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_C4_v2_1.wav` |
| Viola | 64 | 1–42 | 29049 | 5628-29049 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_E4_v1_1.wav` |
| Viola | 64 | 43–127 | 35337 | 9708-35337 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_E4_v2_1.wav` |
| Viola | 67 | 1–42 | 39417 | 11388-39417 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_G4_v1_1.wav` |
| Viola | 67 | 43–127 | 42201 | 11868-42201 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_G4_v2_1.wav` |
| Viola | 71 | 1–42 | 31401 | 12300-31401 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_B4_v1_1.wav` |
| Viola | 71 | 43–127 | 43737 | 10044-43737 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_B4_v2_1.wav` |
| Viola | 74 | 1–42 | 35673 | 7164-35673 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_D5_v1_1.wav` |
| Viola | 74 | 43–127 | 29145 | 8892-29145 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Viola Section/susvib/ViolaEns_susvib_D5_v2_1.wav` |
| Tuba | 17 | 1–127 | 32313 | 11676-32313 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tuba/sus/Tuba3_sus_F0_v1_rr1_Mid.wav` |
| Tuba | 22 | 1–58 | 40809 | 11628-40809 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tuba/sus/Tuba3_sus_A#0_v1_rr1_Mid.wav` |
| Tuba | 22 | 59–127 | 33657 | 9948-33657 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tuba/sus/Tuba3_sus_A#0_v3_rr1_Mid.wav` |
| Tuba | 27 | 1–58 | 33177 | 12252-33177 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tuba/sus/Tuba3_sus_D#1_v1_rr1_Mid.wav` |
| Tuba | 27 | 59–127 | 30009 | 9084-30009 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tuba/sus/Tuba3_sus_D#1_v3_rr1_Mid.wav` |
| Tuba | 29 | 1–58 | 35097 | 6588-35097 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tuba/sus/Tuba3_sus_F1_v1_rr1_Mid.wav` |
| Tuba | 29 | 59–127 | 29913 | 8124-29913 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tuba/sus/Tuba3_sus_F1_v3_rr1_Mid.wav` |
| Tuba | 34 | 1–58 | 26649 | 5436-26649 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tuba/sus/Tuba3_sus_A#1_v1_rr1_Mid.wav` |
| Tuba | 34 | 59–127 | 30105 | 7068-30105 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tuba/sus/Tuba3_sus_A#1_v3_rr1_Mid.wav` |
| Tuba | 38 | 1–58 | 27465 | 9804-27465 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tuba/sus/Tuba3_sus_D2_v1_rr1_Mid.wav` |
| Tuba | 38 | 59–127 | 29961 | 12300-29961 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tuba/sus/Tuba3_sus_D2_v3_rr1_Mid.wav` |
| Tuba | 41 | 1–58 | 40521 | 8364-40521 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tuba/sus/Tuba3_sus_F2_v1_rr1_Mid.wav` |
| Tuba | 41 | 59–127 | 44217 | 12252-44217 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tuba/sus/Tuba3_sus_F2_v3_rr1_Mid.wav` |
| Tuba | 46 | 1–58 | 31737 | 12252-31737 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tuba/sus/Tuba3_sus_A#2_v1_rr1_Mid.wav` |
| Tuba | 46 | 59–127 | 42393 | 12156-42393 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tuba/sus/Tuba3_sus_A#2_v3_rr1_Mid.wav` |
| Tuba | 50 | 1–127 | 42201 | 8316-42201 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Tuba/sus/Tuba3_sus_D3_v1_rr1_Mid.wav` |
| Vibes | 41 | 1–42 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Vibraphone/Soft Mallets/Vibes_soft_F2_v1_rr1_Main.wav` |
| Vibes | 41 | 43–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Vibraphone/Soft Mallets/Vibes_soft_F2_v2_rr1_Main.wav` |
| Vibes | 45 | 1–42 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Vibraphone/Soft Mallets/Vibes_soft_A2_v1_rr1_Main.wav` |
| Vibes | 45 | 43–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Vibraphone/Soft Mallets/Vibes_soft_A2_v2_rr1_Main.wav` |
| Vibes | 48 | 1–42 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Vibraphone/Soft Mallets/Vibes_soft_C3_v1_rr2_Main.wav` |
| Vibes | 48 | 43–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Vibraphone/Soft Mallets/Vibes_soft_C3_v2_rr1_Main.wav` |
| Vibes | 52 | 1–42 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Vibraphone/Soft Mallets/Vibes_soft_E3_v1_rr2_Main.wav` |
| Vibes | 52 | 43–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Vibraphone/Soft Mallets/Vibes_soft_E3_v2_rr1_Main.wav` |
| Vibes | 55 | 1–42 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Vibraphone/Soft Mallets/Vibes_soft_G3_v1_rr1_Main.wav` |
| Vibes | 55 | 43–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Vibraphone/Soft Mallets/Vibes_soft_G3_v2_rr1_Main.wav` |
| Vibes | 59 | 1–42 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Vibraphone/Soft Mallets/Vibes_soft_B3_v1_rr1_Main.wav` |
| Vibes | 59 | 43–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Vibraphone/Soft Mallets/Vibes_soft_B3_v2_rr1_Main.wav` |
| Vibes | 62 | 1–42 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Vibraphone/Soft Mallets/Vibes_soft_D4_v1_rr1_Main.wav` |
| Vibes | 62 | 43–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Vibraphone/Soft Mallets/Vibes_soft_D4_v2_rr1_Main.wav` |
| Vibes | 65 | 1–42 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Vibraphone/Soft Mallets/Vibes_soft_F4_v1_rr1_Main.wav` |
| Vibes | 65 | 43–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Vibraphone/Soft Mallets/Vibes_soft_F4_v2_rr1_Main.wav` |
| Vibes | 69 | 1–42 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Vibraphone/Soft Mallets/Vibes_soft_A4_v1_rr1_Main.wav` |
| Vibes | 69 | 43–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Vibraphone/Soft Mallets/Vibes_soft_A4_v2_rr1_Main.wav` |
| Vibes | 72 | 1–42 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Vibraphone/Soft Mallets/Vibes_soft_C5_v1_rr1_Main.wav` |
| Vibes | 72 | 43–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Vibraphone/Soft Mallets/Vibes_soft_C5_v2_rr1_Main.wav` |
| Vibes | 76 | 1–42 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Vibraphone/Soft Mallets/Vibes_soft_E5_v1_rr1_Main.wav` |
| Vibes | 76 | 43–127 | 105840 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Vibraphone/Soft Mallets/Vibes_soft_E5_v2_rr1_Main.wav` |
| Xylo | 55 | 1–127 | 70766 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Xylo/Xylo_Medium_G3_ff_01_far.wav` |
| Xylo | 60 | 1–127 | 77486 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Xylo/Xylo_Medium_C4_ff_01_far.wav` |
| Xylo | 67 | 1–127 | 61627 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Xylo/Xylo_Medium_G4_ff_01_far.wav` |
| Xylo | 72 | 1–127 | 45847 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Xylo/Xylo_Medium_C5_ff_01_far.wav` |
| Xylo | 79 | 1–127 | 28145 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Xylo/Xylo_Medium_G5_ff_01_far.wav` |
| Xylo | 84 | 1–127 | 23309 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Xylo/Xylo_Medium_C6_ff_01_far.wav` |
| Xylo | 91 | 1–127 | 20487 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Xylo/Xylo_Medium_G6_ff_01_far.wav` |
| Xylo | 96 | 1–127 | 18194 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Percussion/Xylo/Xylo_Medium_C7_ff_01_far.wav` |
| Harpsi | 30 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Harpsichord, Flemish/Sustains/High/HarpsiRH_High_Far_F#1_rr1.wav` |
| Harpsi | 32 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Harpsichord, Flemish/Sustains/High/HarpsiRH_High_Far_G#1_rr1.wav` |
| Harpsi | 37 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Harpsichord, Flemish/Sustains/High/HarpsiRH_High_Far_C#2_rr1.wav` |
| Harpsi | 40 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Harpsichord, Flemish/Sustains/High/HarpsiRH_High_Far_E2_rr1.wav` |
| Harpsi | 42 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Harpsichord, Flemish/Sustains/High/HarpsiRH_High_Far_F#2_rr1.wav` |
| Harpsi | 44 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Harpsichord, Flemish/Sustains/High/HarpsiRH_High_Far_G#2_rr1.wav` |
| Harpsi | 49 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Harpsichord, Flemish/Sustains/High/HarpsiRH_High_Far_C#3_rr1.wav` |
| Harpsi | 52 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Harpsichord, Flemish/Sustains/High/HarpsiRH_High_Far_E3_rr1.wav` |
| Harpsi | 54 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Harpsichord, Flemish/Sustains/High/HarpsiRH_High_Far_F#3_rr1.wav` |
| Harpsi | 57 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Harpsichord, Flemish/Sustains/High/HarpsiRH_High_Far_A3_rr2.wav` |
| Harpsi | 61 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Harpsichord, Flemish/Sustains/High/HarpsiRH_High_Far_C#4_rr1.wav` |
| Harpsi | 62 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Harpsichord, Flemish/Sustains/High/HarpsiRH_High_Far_D4_rr1.wav` |
| Harpsi | 66 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Harpsichord, Flemish/Sustains/High/HarpsiRH_High_Far_F#4_rr1.wav` |
| Harpsi | 68 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Harpsichord, Flemish/Sustains/High/HarpsiRH_High_Far_G#4_rr1.wav` |
| Harpsi | 72 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Harpsichord, Flemish/Sustains/High/HarpsiRH_High_Far_C5_rr1.wav` |
| Harpsi | 74 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Harpsichord, Flemish/Sustains/High/HarpsiRH_High_Far_D5_rr1.wav` |
| Harpsi | 78 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Harpsichord, Flemish/Sustains/High/HarpsiRH_High_Far_F#5_rr1.wav` |
| Harpsi | 80 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Harpsichord, Flemish/Sustains/High/HarpsiRH_High_Far_G#5_rr1.wav` |
| Harpsi | 84 | 1–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Harpsichord, Flemish/Sustains/High/HarpsiRH_High_Far_C6_rr1.wav` |
| FMPiano | 12 | 1–58 | 41049 | 10332-41049 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_C0_vl1.wav` |
| FMPiano | 12 | 59–127 | 43161 | 9756-43161 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_C0_vl3.wav` |
| FMPiano | 16 | 1–58 | 28185 | 5724-28185 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_E0_vl1.wav` |
| FMPiano | 16 | 59–127 | 28473 | 6012-28473 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_E0_vl3.wav` |
| FMPiano | 20 | 1–58 | 29097 | 11052-29097 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_G#0_vl1.wav` |
| FMPiano | 20 | 59–127 | 27849 | 9804-27849 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_G#0_vl3.wav` |
| FMPiano | 24 | 1–58 | 32649 | 11340-32649 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_C1_vl1.wav` |
| FMPiano | 24 | 59–127 | 39753 | 11724-39753 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_C1_vl3.wav` |
| FMPiano | 28 | 1–58 | 32121 | 11772-32121 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_E1_vl1.wav` |
| FMPiano | 28 | 59–127 | 30249 | 7788-30249 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_E1_vl3.wav` |
| FMPiano | 32 | 1–58 | 30777 | 11004-30777 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_G#1_vl1.wav` |
| FMPiano | 32 | 59–127 | 25785 | 6876-25785 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_G#1_vl3.wav` |
| FMPiano | 36 | 1–58 | 29145 | 11868-29145 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_C2_vl1.wav` |
| FMPiano | 36 | 59–127 | 35865 | 11868-35865 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_C2_vl3.wav` |
| FMPiano | 40 | 1–58 | 28905 | 12300-28905 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_E2_vl1.wav` |
| FMPiano | 40 | 59–127 | 24153 | 6492-24153 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_E2_vl3.wav` |
| FMPiano | 44 | 1–58 | 29817 | 12156-29817 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_G#2_vl1.wav` |
| FMPiano | 44 | 59–127 | 31929 | 12156-31929 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_G#2_vl3.wav` |
| FMPiano | 48 | 1–58 | 28617 | 12012-28617 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_C3_vl1.wav` |
| FMPiano | 48 | 59–127 | 31449 | 12156-31449 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_C3_vl3.wav` |
| FMPiano | 52 | 1–58 | 28377 | 10428-28377 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_E3_vl1.wav` |
| FMPiano | 52 | 59–127 | 26745 | 10140-26745 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_E3_vl3.wav` |
| FMPiano | 56 | 1–58 | 28857 | 12252-28857 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_G#3_vl1.wav` |
| FMPiano | 56 | 59–127 | 43209 | 11916-43209 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_G#3_vl3.wav` |
| FMPiano | 60 | 1–58 | 42825 | 12204-42825 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_C4_vl1.wav` |
| FMPiano | 60 | 59–127 | 40905 | 12300-40905 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_C4_vl3.wav` |
| FMPiano | 64 | 1–58 | 43545 | 12060-43545 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_E4_vl1.wav` |
| FMPiano | 64 | 59–127 | 40425 | 12012-40425 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_E4_vl3.wav` |
| FMPiano | 68 | 1–58 | 42489 | 12060-42489 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_G#4_vl1.wav` |
| FMPiano | 68 | 59–127 | 35625 | 12204-35625 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_G#4_vl3.wav` |
| FMPiano | 72 | 1–58 | 40713 | 12204-40713 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_C5_vl1.wav` |
| FMPiano | 72 | 59–127 | 33177 | 12252-33177 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_C5_vl3.wav` |
| FMPiano | 76 | 1–58 | 36441 | 12252-36441 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_E5_vl1.wav` |
| FMPiano | 76 | 59–127 | 32697 | 12252-32697 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_E5_vl3.wav` |
| FMPiano | 80 | 1–58 | 45129 | 12204-45129 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_G#5_vl1.wav` |
| FMPiano | 80 | 59–127 | 46089 | 12204-46089 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_G#5_vl3.wav` |
| FMPiano | 84 | 1–58 | 45081 | 12060-45081 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_C6_vl1.wav` |
| FMPiano | 84 | 59–127 | 43689 | 11340-43689 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_C6_vl3.wav` |
| FMPiano | 88 | 1–58 | 41529 | 8508-41529 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_E6_vl1.wav` |
| FMPiano | 88 | 59–127 | 45993 | 12300-45993 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_E6_vl3.wav` |
| FMPiano | 92 | 1–58 | 40521 | 6828-40521 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_G#6_vl1.wav` |
| FMPiano | 92 | 59–127 | 44553 | 11628-44553 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_G#6_vl3.wav` |
| FMPiano | 96 | 1–58 | 40905 | 7212-40905 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_C7_vl1.wav` |
| FMPiano | 96 | 59–127 | 46185 | 12300-46185 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/FM Piano/FMPiano_C7_vl3.wav` |
| Recorder | 53 | 1–127 | 40185 | 11772-40185 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Baroque Alto Recorder/Sustain/AltRecorder_Sus_F3_rr1_Main.wav` |
| Recorder | 56 | 1–127 | 35625 | 11340-35625 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Baroque Alto Recorder/Sustain/AltRecorder_Sus_G#3_rr1_Main.wav` |
| Recorder | 58 | 1–127 | 25689 | 7644-25689 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Baroque Alto Recorder/Sustain/AltRecorder_Sus_A#3_rr1_Main.wav` |
| Recorder | 60 | 1–127 | 36009 | 12300-36009 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Baroque Alto Recorder/Sustain/AltRecorder_Sus_C4_rr1_Main.wav` |
| Recorder | 62 | 1–127 | 29769 | 6636-29769 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Baroque Alto Recorder/Sustain/AltRecorder_Sus_D4_rr1_Main.wav` |
| Recorder | 64 | 1–127 | 41385 | 10860-41385 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Baroque Alto Recorder/Sustain/AltRecorder_Sus_E4_rr1_Main.wav` |
| Recorder | 66 | 1–127 | 34905 | 7548-34905 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Baroque Alto Recorder/Sustain/AltRecorder_Sus_F#4_rr1_Main.wav` |
| Recorder | 68 | 1–127 | 45321 | 12300-45321 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Baroque Alto Recorder/Sustain/AltRecorder_Sus_G#4_rr1_Main.wav` |
| Recorder | 70 | 1–127 | 41865 | 10284-41865 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Baroque Alto Recorder/Sustain/AltRecorder_Sus_A#4_rr1_Main.wav` |
| Recorder | 72 | 1–127 | 33177 | 8988-33177 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Baroque Alto Recorder/Sustain/AltRecorder_Sus_C5_rr1_Main.wav` |
| Recorder | 74 | 1–127 | 23577 | 6108-23577 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Baroque Alto Recorder/Sustain/AltRecorder_Sus_D5_rr1_Main.wav` |
| Recorder | 76 | 1–127 | 34521 | 10908-34521 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Baroque Alto Recorder/Sustain/AltRecorder_Sus_E5_rr1_Main.wav` |
| Ocarina | 57 | 1–127 | 32745 | 7404-32745 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Ocarina, Typical/Sustains/Sus/StdOcarina_Sus_A3.wav` |
| Ocarina | 59 | 1–127 | 42249 | 12108-42249 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Ocarina, Typical/Sustains/Sus/StdOcarina_Sus_B3.wav` |
| Ocarina | 61 | 1–127 | 30585 | 7932-30585 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Ocarina, Typical/Sustains/Sus/StdOcarina_Sus_C#4.wav` |
| Ocarina | 62 | 1–127 | 32889 | 12156-32889 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Ocarina, Typical/Sustains/Sus/StdOcarina_Sus_D4.wav` |
| Ocarina | 64 | 1–127 | 36777 | 7308-36777 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Ocarina, Typical/Sustains/Sus/StdOcarina_Sus_E4.wav` |
| Ocarina | 66 | 1–127 | 31833 | 12252-31833 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Ocarina, Typical/Sustains/Sus/StdOcarina_Sus_F#4.wav` |
| Ocarina | 69 | 1–127 | 26601 | 6348-26601 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Ocarina, Typical/Sustains/Sus/StdOcarina_Sus_A4.wav` |
| Ocarina | 70 | 1–127 | 43401 | 10284-43401 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Ocarina, Typical/Sustains/Sus/StdOcarina_Sus_A#4.wav` |
| Ocarina | 73 | 1–127 | 42393 | 10620-42393 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Ocarina, Typical/Sustains/Sus/StdOcarina_Sus_C#5.wav` |
| Harmonica | 48 | 1–127 | 31977 | 9996-31977 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Free Aerophones/Harmonica-Hohner-Special20-C/Sustains/Normal/Hohner-Special20_Normal_C3.wav` |
| Harmonica | 52 | 1–127 | 37785 | 8988-37785 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Free Aerophones/Harmonica-Hohner-Special20-C/Sustains/Normal/Hohner-Special20_Normal_E3.wav` |
| Harmonica | 60 | 1–127 | 25881 | 7932-25881 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Free Aerophones/Harmonica-Hohner-Special20-C/Sustains/Normal/Hohner-Special20_Normal_C4.wav` |
| Harmonica | 64 | 1–127 | 24201 | 7308-24201 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Free Aerophones/Harmonica-Hohner-Special20-C/Sustains/Normal/Hohner-Special20_Normal_E4.wav` |
| Harmonica | 67 | 1–127 | 24249 | 7164-24249 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Free Aerophones/Harmonica-Hohner-Special20-C/Sustains/Normal/Hohner-Special20_Normal_G4.wav` |
| Harmonica | 72 | 1–127 | 31641 | 5436-31641 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Free Aerophones/Harmonica-Hohner-Special20-C/Sustains/Normal/Hohner-Special20_Normal_C5.wav` |
| Harmonica | 76 | 1–127 | 27321 | 9180-27321 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Free Aerophones/Harmonica-Hohner-Special20-C/Sustains/Normal/Hohner-Special20_Normal_E5.wav` |
| Harmonica | 79 | 1–127 | 29289 | 9900-29289 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Free Aerophones/Harmonica-Hohner-Special20-C/Sustains/Normal/Hohner-Special20_Normal_G5.wav` |
| Harmonica | 84 | 1–127 | 28809 | 12108-28809 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Free Aerophones/Harmonica-Hohner-Special20-C/Sustains/Normal/Hohner-Special20_Normal_C6.wav` |
| Saxello | 46 | 1–72 | 26745 | 6972-26745 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Saxello/Non-Vibrato/BrettSaxello_SusNV_MainSpirit_A#2_vl2_rr2.wav` |
| Saxello | 46 | 73–127 | 30825 | 8748-30825 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Saxello/Non-Vibrato/BrettSaxello_SusNV_MainSpirit_A#2_vl3_rr1.wav` |
| Saxello | 50 | 1–72 | 30009 | 12060-30009 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Saxello/Non-Vibrato/BrettSaxello_SusNV_MainSpirit_D3_vl2_rr2.wav` |
| Saxello | 50 | 73–127 | 37977 | 11484-37977 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Saxello/Non-Vibrato/BrettSaxello_SusNV_MainSpirit_D3_vl3_rr1.wav` |
| Saxello | 54 | 1–72 | 30345 | 12300-30345 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Saxello/Non-Vibrato/BrettSaxello_SusNV_MainSpirit_F#3_vl2_rr2.wav` |
| Saxello | 54 | 73–127 | 32601 | 7164-32601 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Saxello/Non-Vibrato/BrettSaxello_SusNV_MainSpirit_F#3_vl3_rr1.wav` |
| Saxello | 58 | 1–72 | 28857 | 11964-28857 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Saxello/Non-Vibrato/BrettSaxello_SusNV_MainSpirit_A#3_vl2_rr2.wav` |
| Saxello | 58 | 73–127 | 28569 | 12252-28569 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Saxello/Non-Vibrato/BrettSaxello_SusNV_MainSpirit_A#3_vl3_rr1.wav` |
| Saxello | 62 | 1–72 | 29433 | 9276-29433 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Saxello/Non-Vibrato/BrettSaxello_SusNV_MainSpirit_D4_vl2_rr2.wav` |
| Saxello | 62 | 73–127 | 34857 | 10092-34857 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Saxello/Non-Vibrato/BrettSaxello_SusNV_MainSpirit_D4_vl3_rr1.wav` |
| Saxello | 66 | 1–72 | 28905 | 11724-28905 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Saxello/Non-Vibrato/BrettSaxello_SusNV_MainSpirit_F#4_vl2_rr2.wav` |
| Saxello | 66 | 73–127 | 41865 | 8748-41865 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Saxello/Non-Vibrato/BrettSaxello_SusNV_MainSpirit_F#4_vl3_rr1.wav` |
| Saxello | 70 | 1–72 | 23145 | 5772-23145 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Saxello/Non-Vibrato/BrettSaxello_SusNV_MainSpirit_A#4_vl2_rr2.wav` |
| Saxello | 70 | 73–127 | 37737 | 10860-37737 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Saxello/Non-Vibrato/BrettSaxello_SusNV_MainSpirit_A#4_vl3_rr1.wav` |
| Saxello | 76 | 1–72 | 31641 | 9372-31641 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Saxello/Non-Vibrato/BrettSaxello_SusNV_MainSpirit_E5_vl2_rr2.wav` |
| Saxello | 76 | 73–127 | 39225 | 5340-39225 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Reed Aerophones/Saxello/Non-Vibrato/BrettSaxello_SusNV_MainSpirit_E5_vl3_rr1.wav` |
| Balafon | 49 | 1–58 | 47134 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Balafon/Traditional Mallet/EthnicXylo_tradM_C#3_vl1_rr1_Mid.wav` |
| Balafon | 49 | 59–127 | 45114 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Balafon/Traditional Mallet/EthnicXylo_tradM_C#3_vl3_rr1_Mid.wav` |
| Balafon | 53 | 1–58 | 34240 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Balafon/Traditional Mallet/EthnicXylo_tradM_F3_vl1_rr1_Mid.wav` |
| Balafon | 53 | 59–127 | 28111 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Balafon/Traditional Mallet/EthnicXylo_tradM_F3_vl3_rr1_Mid.wav` |
| Balafon | 60 | 1–58 | 27638 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Balafon/Traditional Mallet/EthnicXylo_tradM_C4_vl1_rr1_Mid.wav` |
| Balafon | 60 | 59–127 | 30802 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Balafon/Traditional Mallet/EthnicXylo_tradM_C4_vl3_rr1_Mid.wav` |
| Balafon | 65 | 1–58 | 33537 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Balafon/Traditional Mallet/EthnicXylo_tradM_F4_vl1_rr1_Mid.wav` |
| Balafon | 65 | 59–127 | 33713 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Balafon/Traditional Mallet/EthnicXylo_tradM_F4_vl3_rr1_Mid.wav` |
| Balafon | 72 | 1–58 | 32566 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Balafon/Traditional Mallet/EthnicXylo_tradM_C5_vl1_rr1_Mid.wav` |
| Balafon | 72 | 59–127 | 28047 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Balafon/Traditional Mallet/EthnicXylo_tradM_C5_vl3_rr1_Mid.wav` |
| Balafon | 77 | 1–58 | 25662 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Balafon/Traditional Mallet/EthnicXylo_tradM_F5_vl1_rr1_Mid.wav` |
| Balafon | 77 | 59–127 | 24571 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Balafon/Traditional Mallet/EthnicXylo_tradM_F5_vl3_rr1_Mid.wav` |
| Chimes | 48 | 1–127 | 114660 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Hand Chimes/sus_C3_r01_main.wav` |
| Chimes | 50 | 1–127 | 114660 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Hand Chimes/sus_D3_r01_main.wav` |
| Chimes | 52 | 1–127 | 114660 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Hand Chimes/sus_E3_r01_main.wav` |
| Chimes | 54 | 1–127 | 114660 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Hand Chimes/sus_F#3_r01_main.wav` |
| Chimes | 56 | 1–127 | 114660 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Hand Chimes/sus_G#3_r01_main.wav` |
| Chimes | 58 | 1–127 | 114660 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Hand Chimes/sus_A#3_r01_main.wav` |
| Chimes | 60 | 1–127 | 114660 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Hand Chimes/sus_C4_r01_main.wav` |
| Chimes | 62 | 1–127 | 114660 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Hand Chimes/sus_D4_r01_main.wav` |
| Chimes | 64 | 1–127 | 114660 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Hand Chimes/sus_E4_r01_main.wav` |
| Chimes | 66 | 1–127 | 114660 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Hand Chimes/sus_F#4_r01_main.wav` |
| Chimes | 68 | 1–127 | 114660 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Hand Chimes/sus_G#4_r01_main.wav` |
| Chimes | 69 | 1–127 | 114660 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Hand Chimes/sus_A4_r01_main.wav` |
| Chimes | 72 | 1–127 | 114660 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Hand Chimes/sus_C5_r01_main.wav` |
| Chimes | 74 | 1–127 | 114660 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Hand Chimes/sus_D5_r01_main.wav` |
| Chimes | 76 | 1–127 | 114660 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Hand Chimes/sus_E5_r01_main.wav` |
| Chimes | 78 | 1–127 | 114660 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Hand Chimes/sus_F#5_r01_main.wav` |
| Chimes | 80 | 1–127 | 114660 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Hand Chimes/sus_G#5_r01_main.wav` |
| Chimes | 82 | 1–127 | 108663 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Hand Chimes/sus_A#5_r01_main.wav` |
| Chimes | 84 | 1–127 | 97607 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Hand Chimes/sus_C6_r01_main.wav` |
| Glasses | 63 | 1–127 | 25689 | 7740-25689 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Friction Idiophones/Wine Glasses/Sustains/Slow/glass1_D#4_Slow_1_Main.wav` |
| Glasses | 66 | 1–127 | 29769 | 11340-29769 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Friction Idiophones/Wine Glasses/Sustains/Slow/glass2_F#4_Slow_1_Main.wav` |
| Glasses | 70 | 1–127 | 27705 | 9948-27705 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Friction Idiophones/Wine Glasses/Sustains/Slow/glass3_A#4_Slow_1_Main.wav` |
| Glasses | 74 | 1–127 | 29049 | 7836-29049 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Friction Idiophones/Wine Glasses/Sustains/Slow/glass4_D5_Slow_2_Main.wav` |
| DanTranh | 35 | 1–92 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/B1_mf_1.wav` |
| DanTranh | 35 | 93–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/B1_ff_1.wav` |
| DanTranh | 37 | 1–92 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/C#2_mf_1.wav` |
| DanTranh | 37 | 93–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/C#2_ff_1.wav` |
| DanTranh | 42 | 1–92 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/F#2_mf_1.wav` |
| DanTranh | 42 | 93–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/F#2_ff_1.wav` |
| DanTranh | 44 | 1–92 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/G#2_mf_1.wav` |
| DanTranh | 44 | 93–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/G#2_ff_1.wav` |
| DanTranh | 47 | 1–92 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/b2_mf_1.wav` |
| DanTranh | 47 | 93–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/B2_ff_1.wav` |
| DanTranh | 49 | 1–92 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/C#3_mf_1.wav` |
| DanTranh | 49 | 93–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/C#3_ff_1.wav` |
| DanTranh | 54 | 1–92 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/F#3_mf_1.wav` |
| DanTranh | 54 | 93–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/F#3_ff_1.wav` |
| DanTranh | 56 | 1–92 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/G#3_mf_1.wav` |
| DanTranh | 56 | 93–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/G#3_ff_1.wav` |
| DanTranh | 59 | 1–92 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/B3_mf_1.wav` |
| DanTranh | 59 | 93–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/B3_ff_1.wav` |
| DanTranh | 61 | 1–92 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/C#4_mf_1.wav` |
| DanTranh | 61 | 93–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/C#4_ff_1.wav` |
| DanTranh | 66 | 1–92 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/F#4_mf_1.wav` |
| DanTranh | 66 | 93–127 | 81143 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/F#4_ff_1.wav` |
| DanTranh | 68 | 1–92 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/G#4_mf_1.wav` |
| DanTranh | 68 | 93–127 | 79696 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/G#4_ff_1.wav` |
| DanTranh | 71 | 1–92 | 63656 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/B4_mf_1.wav` |
| DanTranh | 71 | 93–127 | 56489 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Zithers/Dan Tranh/Normal/B4_ff_1.wav` |
| RenOrgan | 24 | 1–127 | 25161 | 8556-25161 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Renaissance Organ/Full/RenOrgan_Full_Room_C1_rr1.wav` |
| RenOrgan | 26 | 1–127 | 33849 | 12156-33849 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Renaissance Organ/Full/RenOrgan_Full_Room_D1_rr1.wav` |
| RenOrgan | 30 | 1–127 | 31929 | 7932-31929 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Renaissance Organ/Full/RenOrgan_Full_Room_F#1_rr1.wav` |
| RenOrgan | 32 | 1–127 | 27945 | 10284-27945 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Renaissance Organ/Full/RenOrgan_Full_Room_G#1_rr1.wav` |
| RenOrgan | 36 | 1–127 | 37497 | 9084-37497 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Renaissance Organ/Full/RenOrgan_Full_Room_C2_rr1.wav` |
| RenOrgan | 38 | 1–127 | 21945 | 5532-21945 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Renaissance Organ/Full/RenOrgan_Full_Room_D2_rr1.wav` |
| RenOrgan | 42 | 1–127 | 30921 | 8844-30921 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Renaissance Organ/Full/RenOrgan_Full_Room_F#2_rr1.wav` |
| RenOrgan | 44 | 1–127 | 23001 | 5340-23001 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Renaissance Organ/Full/RenOrgan_Full_Room_G#2_rr1.wav` |
| RenOrgan | 48 | 1–127 | 34905 | 8412-34905 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Renaissance Organ/Full/RenOrgan_Full_Room_C3_rr1.wav` |
| RenOrgan | 50 | 1–127 | 40425 | 12300-40425 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Renaissance Organ/Full/RenOrgan_Full_Room_D3_rr1.wav` |
| RenOrgan | 54 | 1–127 | 43353 | 12252-43353 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Renaissance Organ/Full/RenOrgan_Full_Room_F#3_rr1.wav` |
| RenOrgan | 56 | 1–127 | 43449 | 11772-43449 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Renaissance Organ/Full/RenOrgan_Full_Room_G#3_rr1.wav` |
| RenOrgan | 60 | 1–127 | 38793 | 11916-38793 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Renaissance Organ/Full/RenOrgan_Full_Room_C4_rr1.wav` |
| RenOrgan | 62 | 1–127 | 30153 | 12300-30153 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Renaissance Organ/Full/RenOrgan_Full_Room_D4_rr1.wav` |
| RenOrgan | 66 | 1–127 | 33321 | 5292-33321 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Renaissance Organ/Full/RenOrgan_Full_Room_F#4_rr1.wav` |
| RenOrgan | 68 | 1–127 | 26217 | 5292-26217 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Renaissance Organ/Full/RenOrgan_Full_Room_G#4_rr1.wav` |
| RenOrgan | 72 | 1–127 | 41385 | 10764-41385 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Renaissance Organ/Full/RenOrgan_Full_Room_C5_rr1.wav` |
| RenOrgan | 74 | 1–127 | 21801 | 5292-21801 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Renaissance Organ/Full/RenOrgan_Full_Room_D5_rr1.wav` |
| RenOrgan | 76 | 1–127 | 45033 | 11628-45033 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Aerophones/Edge-blown Aerophones/Renaissance Organ/Full/RenOrgan_Full_Room_E5_rr1.wav` |
| MuteTpt | 46 | 1–58 | 30825 | 12300-30825 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/harmonM-sus/Sum_SHTrumpet_harmonM-sus_A#2_v1_rr1.wav` |
| MuteTpt | 46 | 59–127 | 27993 | 6204-27993 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/harmonM-sus/Sum_SHTrumpet_harmonM-sus_A#2_v3_rr1.wav` |
| MuteTpt | 48 | 1–58 | 32457 | 12300-32457 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/harmonM-sus/Sum_SHTrumpet_harmonM-sus_C3_v1_rr1.wav` |
| MuteTpt | 48 | 59–127 | 32745 | 9132-32745 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/harmonM-sus/Sum_SHTrumpet_harmonM-sus_C3_v3_rr1.wav` |
| MuteTpt | 51 | 1–58 | 26841 | 10140-26841 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/harmonM-sus/Sum_SHTrumpet_harmonM-sus_D#3_v1_rr1.wav` |
| MuteTpt | 51 | 59–127 | 36681 | 8652-36681 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/harmonM-sus/Sum_SHTrumpet_harmonM-sus_D#3_v3_rr1.wav` |
| MuteTpt | 56 | 1–58 | 29145 | 11484-29145 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/harmonM-sus/Sum_SHTrumpet_harmonM-sus_G#3_v1_rr1.wav` |
| MuteTpt | 56 | 59–127 | 31641 | 11100-31641 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/harmonM-sus/Sum_SHTrumpet_harmonM-sus_G#3_v3_rr1.wav` |
| MuteTpt | 58 | 1–58 | 41721 | 11676-41721 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/harmonM-sus/Sum_SHTrumpet_harmonM-sus_A#3_v1_rr1.wav` |
| MuteTpt | 58 | 59–127 | 26985 | 5292-26985 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/harmonM-sus/Sum_SHTrumpet_harmonM-sus_A#3_v3_rr1.wav` |
| MuteTpt | 62 | 1–58 | 29865 | 11532-29865 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/harmonM-sus/Sum_SHTrumpet_harmonM-sus_D4_v1_rr1.wav` |
| MuteTpt | 62 | 59–127 | 27993 | 11292-27993 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/harmonM-sus/Sum_SHTrumpet_harmonM-sus_D4_v3_rr1.wav` |
| MuteTpt | 65 | 1–58 | 27753 | 7980-27753 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/harmonM-sus/Sum_SHTrumpet_harmonM-sus_F4_v1_rr1.wav` |
| MuteTpt | 65 | 59–127 | 39849 | 11724-39849 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/harmonM-sus/Sum_SHTrumpet_harmonM-sus_F4_v3_rr1.wav` |
| MuteTpt | 69 | 1–58 | 30345 | 11820-30345 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/harmonM-sus/Sum_SHTrumpet_harmonM-sus_A4_v1_rr1.wav` |
| MuteTpt | 69 | 59–127 | 31257 | 7740-31257 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Brass/Trumpet/harmonM-sus/Sum_SHTrumpet_harmonM-sus_A4_v3_rr1.wav` |
| Spiccato | 43 | 1–42 | 52920 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Spic/VlnEns_Spic_G2_v1_rr1.wav` |
| Spiccato | 43 | 43–127 | 52920 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Spic/VlnEns_Spic_G2_v2_rr1.wav` |
| Spiccato | 45 | 1–42 | 52920 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Spic/VlnEns_Spic_A2_v1_rr1.wav` |
| Spiccato | 45 | 43–127 | 52920 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Spic/VlnEns_Spic_A2_v2_rr1.wav` |
| Spiccato | 50 | 1–42 | 49402 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Spic/VlnEns_Spic_D3_v1_rr1.wav` |
| Spiccato | 50 | 43–127 | 52920 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Spic/VlnEns_Spic_D3_v2_rr1.wav` |
| Spiccato | 54 | 1–42 | 27247 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Spic/VlnEns_Spic_F#3_v1_rr1.wav` |
| Spiccato | 54 | 43–127 | 37553 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Spic/VlnEns_Spic_F#3_v2_rr1.wav` |
| Spiccato | 57 | 1–42 | 32526 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Spic/VlnEns_Spic_A3_v1_rr1.wav` |
| Spiccato | 57 | 43–127 | 35860 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Spic/VlnEns_Spic_A3_v2_rr1.wav` |
| Spiccato | 60 | 1–42 | 29536 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Spic/VlnEns_Spic_C4_v1_rr1.wav` |
| Spiccato | 60 | 43–127 | 30327 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Spic/VlnEns_Spic_C4_v2_rr1.wav` |
| Spiccato | 64 | 1–42 | 21467 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Spic/VlnEns_Spic_E4_v1_rr1.wav` |
| Spiccato | 64 | 43–127 | 25358 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Spic/VlnEns_Spic_E4_v2_rr1.wav` |
| Spiccato | 67 | 1–42 | 43036 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Spic/VlnEns_Spic_G4_v1_rr1.wav` |
| Spiccato | 67 | 43–127 | 33224 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Spic/VlnEns_Spic_G4_v2_rr1.wav` |
| Spiccato | 71 | 1–42 | 36353 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Spic/VlnEns_Spic_B4_v1_rr1.wav` |
| Spiccato | 71 | 43–127 | 31034 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Spic/VlnEns_Spic_B4_v2_rr1.wav` |
| Spiccato | 74 | 1–42 | 23935 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Spic/VlnEns_Spic_D5_v1_rr1.wav` |
| Spiccato | 74 | 43–127 | 26314 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VSCO-2-CE/Strings/Violin Section/Spic/VlnEns_Spic_D5_v2_rr1.wav` |
| Clavi | 12 | 1–58 | 44457 | 11724-44457 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_C0_vl1.wav` |
| Clavi | 12 | 59–127 | 38265 | 10908-38265 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_C0_vl3.wav` |
| Clavi | 16 | 1–58 | 37545 | 8172-37545 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_E0_vl1.wav` |
| Clavi | 16 | 59–127 | 40617 | 11244-40617 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_E0_vl3.wav` |
| Clavi | 20 | 1–58 | 30249 | 12204-30249 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_G#0_vl1.wav` |
| Clavi | 20 | 59–127 | 41577 | 11244-41577 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_G#0_vl3.wav` |
| Clavi | 24 | 1–58 | 40089 | 6684-40089 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_C1_vl1.wav` |
| Clavi | 24 | 59–127 | 37545 | 6828-37545 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_C1_vl3.wav` |
| Clavi | 28 | 1–58 | 39081 | 7020-39081 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_E1_vl1.wav` |
| Clavi | 28 | 59–127 | 27801 | 6684-27801 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_E1_vl3.wav` |
| Clavi | 32 | 1–58 | 30009 | 11100-30009 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_G#1_vl1.wav` |
| Clavi | 32 | 59–127 | 31929 | 8988-31929 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_G#1_vl3.wav` |
| Clavi | 36 | 1–58 | 21945 | 5532-21945 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_C2_vl1.wav` |
| Clavi | 36 | 59–127 | 24249 | 7164-24249 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_C2_vl3.wav` |
| Clavi | 40 | 1–58 | 34905 | 5628-34905 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_E2_vl1.wav` |
| Clavi | 40 | 59–127 | 34089 | 10956-34089 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_E2_vl3.wav` |
| Clavi | 44 | 1–58 | 35577 | 5628-35577 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_G#2_vl1.wav` |
| Clavi | 44 | 59–127 | 28329 | 7500-28329 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_G#2_vl3.wav` |
| Clavi | 48 | 1–58 | 34329 | 5532-34329 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_C3_vl1.wav` |
| Clavi | 48 | 59–127 | 39897 | 11100-39897 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_C3_vl3.wav` |
| Clavi | 52 | 1–58 | 31113 | 5292-31113 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_E3_vl1.wav` |
| Clavi | 52 | 59–127 | 28761 | 11292-28761 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_E3_vl3.wav` |
| Clavi | 56 | 1–58 | 24537 | 6300-24537 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_G#3_vl1.wav` |
| Clavi | 56 | 59–127 | 29481 | 11244-29481 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_G#3_vl3.wav` |
| Clavi | 60 | 1–58 | 26985 | 5292-26985 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_C4_vl1.wav` |
| Clavi | 60 | 59–127 | 39561 | 5868-39561 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_C4_vl3.wav` |
| Clavi | 64 | 1–58 | 25737 | 5388-25737 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_E4_vl1.wav` |
| Clavi | 64 | 59–127 | 25737 | 5388-25737 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_E4_vl3.wav` |
| Clavi | 68 | 1–58 | 22521 | 5340-22521 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_G#4_vl1.wav` |
| Clavi | 68 | 59–127 | 22665 | 5484-22665 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_G#4_vl3.wav` |
| Clavi | 72 | 1–58 | 27730 | 6933-27730 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_C5_vl1.wav` |
| Clavi | 72 | 59–127 | 24969 | 5292-24969 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_C5_vl3.wav` |
| Clavi | 76 | 1–58 | 19223 | 4806-19223 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_E5_vl1.wav` |
| Clavi | 76 | 59–127 | 26735 | 6684-26735 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_E5_vl3.wav` |
| Clavi | 80 | 1–58 | 17689 | 4423-17689 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_G#5_vl1.wav` |
| Clavi | 80 | 59–127 | 23356 | 5840-23356 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_G#5_vl3.wav` |
| Clavi | 84 | 1–58 | 12582 | 3146-12582 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_C6_vl1.wav` |
| Clavi | 84 | 59–127 | 17979 | 4495-17979 | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Electrophones/TX81Z/Clavisynth/Clavisynth_C6_vl3.wav` |
| StrumStk | 38 | 1–58 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Strumstick/Finger/Strumstick_Finger_Str1_Main_D2_vl1_rr1.wav` |
| StrumStk | 38 | 59–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Strumstick/Finger/Strumstick_Finger_Str1_Main_D2_vl3_rr1.wav` |
| StrumStk | 40 | 1–58 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Strumstick/Finger/Strumstick_Finger_Str1_Main_E2_vl1_rr1.wav` |
| StrumStk | 40 | 59–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Strumstick/Finger/Strumstick_Finger_Str1_Main_E2_vl3_rr1.wav` |
| StrumStk | 43 | 1–58 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Strumstick/Finger/Strumstick_Finger_Str1_Main_G2_vl1_rr1.wav` |
| StrumStk | 43 | 59–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Strumstick/Finger/Strumstick_Finger_Str1_Main_G2_vl3_rr1.wav` |
| StrumStk | 47 | 1–58 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Strumstick/Finger/Strumstick_Finger_Str2_Main_B2_vl1_rr1.wav` |
| StrumStk | 47 | 59–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Strumstick/Finger/Strumstick_Finger_Str2_Main_B2_vl3_rr1.wav` |
| StrumStk | 50 | 1–58 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Strumstick/Finger/Strumstick_Finger_Str2_Main_D3_vl1_rr2.wav` |
| StrumStk | 50 | 59–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Strumstick/Finger/Strumstick_Finger_Str2_Main_D3_vl3_rr1.wav` |
| StrumStk | 52 | 1–58 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Strumstick/Finger/Strumstick_Finger_Str3_Main_E3_vl1_rr1.wav` |
| StrumStk | 52 | 59–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Strumstick/Finger/Strumstick_Finger_Str3_Main_E3_vl3_rr1.wav` |
| StrumStk | 55 | 1–58 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Strumstick/Finger/Strumstick_Finger_Str3_Main_G3_vl1_rr1.wav` |
| StrumStk | 55 | 59–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Strumstick/Finger/Strumstick_Finger_Str3_Main_G3_vl3_rr1.wav` |
| StrumStk | 59 | 1–58 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Strumstick/Finger/Strumstick_Finger_Str3_Main_B3_vl1_rr1.wav` |
| StrumStk | 59 | 59–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Strumstick/Finger/Strumstick_Finger_Str3_Main_B3_vl3_rr1.wav` |
| StrumStk | 62 | 1–58 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Strumstick/Finger/Strumstick_Finger_Str3_Main_D4_vl1_rr1.wav` |
| StrumStk | 62 | 59–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Strumstick/Finger/Strumstick_Finger_Str3_Main_D4_vl3_rr1.wav` |
| StrumStk | 64 | 1–58 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Strumstick/Finger/Strumstick_Finger_Str3_Main_E4_vl1_rr1.wav` |
| StrumStk | 64 | 59–127 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Strumstick/Finger/Strumstick_Finger_Str3_Main_E4_vl3_rr1.wav` |
| StrumStk | 67 | 1–58 | 88200 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Strumstick/Finger/Strumstick_Finger_Str3_Main_G4_vl1_rr1.wav` |
| StrumStk | 67 | 59–127 | 43402 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Strumstick/Finger/Strumstick_Finger_Str3_Main_G4_vl3_rr1.wav` |
| StrumStk | 69 | 1–58 | 61691 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Strumstick/Finger/Strumstick_Finger_Str3_Main_A4_vl1_rr1.wav` |
| StrumStk | 69 | 59–127 | 35080 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Chordophones/Composite Chordophones/Strumstick/Finger/Strumstick_Finger_Str3_Main_A4_vl3_rr1.wav` |
| Gong | 36 | 1–127 | 141120 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Gong 1/gong_p.wav` |
| Gong | 43 | 1–127 | 141120 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Gong 1/gong_mf.wav` |
| Gong | 48 | 1–127 | 141120 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Gong 1/gong_fff.wav` |
| KitXtra | 48 | 1–127 | 30328 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Cajon/Cajon_hit2_pp_rr1.wav` |
| KitXtra | 50 | 1–127 | 19583 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Cajon/Cajon_hit1_fff_rr1.wav` |
| KitXtra | 60 | 1–127 | 32650 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Membranophones/Struck Membranophones/Bongos/BongoH_Hit1_v1_rr1_Mid.wav` |
| KitXtra | 62 | 1–127 | 61739 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Membranophones/Struck Membranophones/Bongos/BongoL_Roll_v3_rr1_Mid.wav` |
| KitXtra | 72 | 1–127 | 29291 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Cowbells/Cowbell1_Hit_v2_rr1_Mid.wav` |
| KitXtra | 74 | 1–127 | 29791 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Cowbells/Cowbell1_Hit_v4_rr1_Mid.wav` |
| KitXtra | 76 | 1–127 | 17859 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Woodblock/wood_click_pp_rr1.wav` |
| KitXtra | 77 | 1–127 | 18676 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Woodblock/wood_click_ff.wav` |
| KitXtra | 79 | 1–127 | 42782 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Agogo Bells/Agogo_High_v1_rr1_Mid.wav` |
| KitXtra | 81 | 1–127 | 27626 | — | `/home/hatch/workspace/xen-plus-rebuild/libs/meridian-samples/multi/VCSL/Idiophones/Struck Idiophones/Agogo Bells/Legacy/agogoBell3_ff_1.wav` |
| ChoirAh | 36 | 1–127 | 55288 | 1102-55288 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/ChoirAh_36.wav` |
| ChoirAh | 48 | 1–127 | 55288 | 1102-55288 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/ChoirAh_48.wav` |
| ChoirAh | 60 | 1–127 | 55120 | 1102-55120 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/ChoirAh_60.wav` |
| ChoirAh | 72 | 1–127 | 55120 | 1102-55120 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/ChoirAh_72.wav` |
| ChoirAh | 84 | 1–127 | 55120 | 1102-55120 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/ChoirAh_84.wav` |
| ChoirOo | 36 | 1–127 | 55288 | 1102-55288 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/ChoirOo_36.wav` |
| ChoirOo | 48 | 1–127 | 55288 | 1102-55288 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/ChoirOo_48.wav` |
| ChoirOo | 60 | 1–127 | 55120 | 1102-55120 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/ChoirOo_60.wav` |
| ChoirOo | 72 | 1–127 | 55120 | 1102-55120 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/ChoirOo_72.wav` |
| ChoirOo | 84 | 1–127 | 55120 | 1102-55120 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/ChoirOo_84.wav` |
| ChoirMm | 36 | 1–127 | 55288 | 1102-55288 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/ChoirMm_36.wav` |
| ChoirMm | 48 | 1–127 | 55288 | 1102-55288 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/ChoirMm_48.wav` |
| ChoirMm | 60 | 1–127 | 55120 | 1102-55120 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/ChoirMm_60.wav` |
| ChoirMm | 72 | 1–127 | 55120 | 1102-55120 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/ChoirMm_72.wav` |
| ChoirMm | 84 | 1–127 | 55120 | 1102-55120 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/ChoirMm_84.wav` |
| TineEP | 36 | 1–127 | 48568 | 1102-48568 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/TineEP_36.wav` |
| TineEP | 48 | 1–127 | 48568 | 1102-48568 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/TineEP_48.wav` |
| TineEP | 60 | 1–127 | 48568 | 1102-48568 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/TineEP_60.wav` |
| TineEP | 72 | 1–127 | 48482 | 1102-48482 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/TineEP_72.wav` |
| TineEP | 84 | 1–127 | 48525 | 1102-48525 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/TineEP_84.wav` |
| BellAdd | 48 | 1–127 | 52928 | 1102-52928 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/BellAdd_48.wav` |
| BellAdd | 60 | 1–127 | 52928 | 1102-52928 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/BellAdd_60.wav` |
| BellAdd | 72 | 1–127 | 52928 | 1102-52928 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/BellAdd_72.wav` |
| BellAdd | 84 | 1–127 | 52928 | 1102-52928 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/BellAdd_84.wav` |
| BellAdd | 96 | 1–127 | 52928 | 1102-52928 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/BellAdd_96.wav` |
| Drawbar | 36 | 1–127 | 43826 | 1102-43826 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/Drawbar_36.wav` |
| Drawbar | 48 | 1–127 | 44163 | 1102-44163 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/Drawbar_48.wav` |
| Drawbar | 60 | 1–127 | 44163 | 1102-44163 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/Drawbar_60.wav` |
| Drawbar | 72 | 1–127 | 44079 | 1102-44079 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/Drawbar_72.wav` |
| Drawbar | 84 | 1–127 | 44121 | 1102-44121 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/Drawbar_84.wav` |
| SynBras | 36 | 1–127 | 43826 | 1102-43826 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/SynBras_36.wav` |
| SynBras | 48 | 1–127 | 44163 | 1102-44163 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/SynBras_48.wav` |
| SynBras | 60 | 1–127 | 44163 | 1102-44163 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/SynBras_60.wav` |
| SynBras | 72 | 1–127 | 44079 | 1102-44079 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/SynBras_72.wav` |
| SynBras | 84 | 1–127 | 44121 | 1102-44121 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/SynBras_84.wav` |
| VocalPad | 36 | 1–127 | 62031 | 1102-62031 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/VocalPad_36.wav` |
| VocalPad | 48 | 1–127 | 61694 | 1102-61694 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/VocalPad_48.wav` |
| VocalPad | 60 | 1–127 | 61694 | 1102-61694 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/VocalPad_60.wav` |
| VocalPad | 72 | 1–127 | 61778 | 1102-61778 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/VocalPad_72.wav` |
| VocalPad | 84 | 1–127 | 61736 | 1102-61736 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/VocalPad_84.wav` |
| WindNs | 36 | 1–127 | 70560 | 1102-70560 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/WindNs_36.wav` |
| WindNs | 48 | 1–127 | 70560 | 1102-70560 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/WindNs_48.wav` |
| WindNs | 60 | 1–127 | 70560 | 1102-70560 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/WindNs_60.wav` |
| WindNs | 72 | 1–127 | 70560 | 1102-70560 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/WindNs_72.wav` |
| WindNs | 84 | 1–127 | 70560 | 1102-70560 | `/home/hatch/workspace/xen-plus-rebuild/work/synth/WindNs_84.wav` |

## v1.1.0 groups (appended)

| Group | Our name | Waves | Size | Source / licence |
|---|---|---|---|---|
| 60 | FingerBass | 33 | 4.46MB | Karoryfer Samples Fashionbass (CC0) |
| 61 | CleanGtr | 24 | 4.04MB | FreePats (CC0) |
| 62 | JazzGtr | 24 | 4.04MB | FreePats (CC0) |
| 63 | DriveGtr | 24 | 1.52MB | FreePats (CC0) |
| 64 | TineEP2 | 38 | 7.03MB | AC3 Technologies original render (Meridian engine) |
| 65 | ReedEP | 34 | 5.72MB | AC3 Technologies original render (Meridian engine) |
| 66 | FMEP | 38 | 6.39MB | AC3 Technologies original render (Meridian engine) |
| 67 | WheelRock | 21 | 1.38MB | AC3 Technologies original render (Meridian engine) |
| 68 | WheelJazz | 21 | 1.33MB | AC3 Technologies original render (Meridian engine) |
| 69 | AnaBass | 20 | 1.05MB | AC3 Technologies original render (Meridian engine) |
| 70 | GrowlBass | 20 | 1.13MB | AC3 Technologies original render (Meridian engine) |
| 71 | SawLead | 16 | 1.05MB | AC3 Technologies original render (Meridian engine) |
| 72 | SawPad | 16 | 0.98MB | AC3 Technologies original render (Meridian engine) |
| 73 | PWMStr | 16 | 1.30MB | AC3 Technologies original render (Meridian engine) |
| 74 | VoxPadWT | 16 | 0.99MB | AC3 Technologies original render (Meridian engine) |
| 75 | SynBras2 | 12 | 0.78MB | FreePats (CC0) |
| 76 | AkSaw | 15 | 0.63MB | AKWF single-cycle waveforms (CC0, Kristoffer Ekstrand) |
| 77 | AkSquare | 15 | 0.63MB | AKWF single-cycle waveforms (CC0, Kristoffer Ekstrand) |
| 78 | AkVoice | 15 | 0.63MB | AKWF single-cycle waveforms (CC0, Kristoffer Ekstrand) |
| 79 | AkChip | 15 | 0.63MB | AKWF single-cycle waveforms (CC0, Kristoffer Ekstrand) |
| 80 | AkFM | 15 | 0.63MB | AKWF single-cycle waveforms (CC0, Kristoffer Ekstrand) |
| 81 | AkOver | 15 | 0.63MB | AKWF single-cycle waveforms (CC0, Kristoffer Ekstrand) |
| 82 | ZP500-Air_Choir | 10 | 0.98MB | Zen-Plus 500 Preset Bank (Wallace, synthesized) |
| 83 | ZP500-Analog_Lead | 10 | 0.98MB | Zen-Plus 500 Preset Bank (Wallace, synthesized) |
| 84 | ZP500-Crystal_Bell | 10 | 1.68MB | Zen-Plus 500 Preset Bank (Wallace, synthesized) |
| 85 | ZP500-Felt_Piano | 10 | 0.98MB | Zen-Plus 500 Preset Bank (Wallace, synthesized) |
| 86 | ZP500-Metal_Perc | 10 | 1.68MB | Zen-Plus 500 Preset Bank (Wallace, synthesized) |
| 87 | ZP500-Round_Bass | 10 | 0.98MB | Zen-Plus 500 Preset Bank (Wallace, synthesized) |
| 88 | ZP500-Soft_Strings | 10 | 0.98MB | Zen-Plus 500 Preset Bank (Wallace, synthesized) |
| 89 | ZP500-Velvet_EP | 10 | 0.98MB | Zen-Plus 500 Preset Bank (Wallace, synthesized) |
| 90 | ZP500-Warm_Pad | 10 | 0.98MB | Zen-Plus 500 Preset Bank (Wallace, synthesized) |
| 91 | ZP500-Wood_Mallet | 10 | 1.68MB | Zen-Plus 500 Preset Bank (Wallace, synthesized) |

Source folders: Karoryfer `fashionbass_clean.sfz`; FreePats `EGuitarFSBS-{clean,jazz,dist1}`, `SynthBrass1`; Meridian renders `meridian-ep-rhodes`, `meridian-ep-wurli`, `meridian-fm-classic`, `meridian-tonewheel-rock-full`, `meridian-tonewheel-jazz-perc`, `meridian-analog-{bass,supersaw-lead,supersaw-pad,pwm-strings}`, `meridian-wt-{growl-bass,vocal-pad}`; AKWF `bw_sawbright/0001`, `bw_squ/0010`, `hvoice/0010`, `oscchip/0005`, `fmsynth/0010`, `overtone/0005`. Importer: `tools/append_waves.py` + `tools/sfz_collect.py`.


APPEND NOTE (v1.2.7): groups 82-91 (100 waves) are the Zen-Plus 500 Preset Bank timbres, synthesised by Wallace and converted with the v1.2.7 release; the first 1,632 waves and the whole original PCM region are byte-identical to the v1.2.5 bank.
