# DUNGEONQUEST for the M-VAVE FM-1

*[Version française](README.fr.md)*

![DUNGEONQUEST's screens: the launch screen, Crypts and Tombs playing, the Drone's page, the effects grid, PERFORM, Drums & Tape](docs/img/dq/screens.png)

**[Play it in your browser](https://teonocalt-cloud.github.io/fm1-DungeonQuest/)**: the emulator runs the same code as the FM-1 (press *Switch on*, then PLAY).

## What is it?

DUNGEONQUEST turns the M-VAVE FM-1 into a generative **dungeon synth** machine, after the 1990s tapes of the genre:
church organs and choirs in the dark, plucked harps and lutes, slow modal melodies, bells, wind and dripping water,
a worn cassette's hiss over it all. It has **nine adventures** (Crypts, Vespers, Bivouac, Tavern, Necromancer, Winter,
Throne, Tombs, Dungeon), each in its own mode, metre and instruments, and each plays for ever, never quite the same.

Let it run for hours, or join in: the white keys play the melody, always in the adventure's mode; play a few notes
and pause, and the Lead answers you. The black keys bring thunder, a war drum, a toll, the full organ, or the music
heard from another hall.

DUNGEONQUEST is a fork of [NACHTFAHRT](https://github.com/FartyPants/fm1-nachtfahrt), FartyPants' generative Berlin
School firmware for the FM-1. It keeps NACHTFAHRT's engine (the arc, the sequences, the Lead's calls and answers, the
filter motion, the effects) and its platform, and replaces its music: modes, melodies, instruments, atmospheres,
drums, colours and screen are DUNGEONQUEST's own.

**Status:** work in progress, in pre-releases: download the firmware from the
[Releases](https://github.com/teonocalt-cloud/fm1-DungeonQuest/releases) (a new version may reset the saves). It runs on
the FM-1 and in a [browser emulator](https://teonocalt-cloud.github.io/fm1-DungeonQuest/) built from the same code.

## The adventures

| # | Adventure | Mode, metre, tempo | Drone · Sequence · Sequence 2 · Lead | Atmosphere | Drums |
|---|---|---|---|---|---|
| 1 | **Crypts** | C Phrygian, 4/4, 60 | Organ · Harp · Low Bell · Horn | Drops | rare, ritual |
| 2 | **Vespers** | D Dorian, 4/4, 64 | Monks · Bells · – · Voice in organum | Bells | none |
| 3 | **Bivouac** | E Dorian, 3/4, 72 | Strings · Harp · – · Lute | Fire | rare, procession |
| 4 | **Tavern** | D Mixolydian, 6/8, 66 | Harmonium · Dulcimer · Pizz · Pipes and Fiddle in dialogue | Fire | a frame drum, dancing |
| 5 | **Necromancer** | F Phrygian dominant, 4/4, 62 | TapeChoir · Bells · Low Bell · low Bells | Wraiths | rare, ritual |
| 6 | **Winter** | A Minor, 4/4, 66 | Strings · Harp · – · Celesta | Wind | none |
| 7 | **Throne** | D Minor, 3/4, 64 | Organ · Virginal · Organ Ped · Horns in organum | Wind | rare, procession |
| 8 | **Tombs** | B Phrygian dominant, 4/4, 90 | TapeChoir · Lute · Low Bell · Shawm | Cave | rare, ritual |
| 9 | **Dungeon** | E Minor, 4/4, 70 | Horns · Harp · Low Harp · Harp and Flute in unison | Drops | rare, ritual |

Every instrument can be changed on the FM-1 (ALGORITHM on a layer's page), and each adventure remembers how you left
it once saved.

## What it plays

- a **Drone**: a chord on Organ (a church's full chorus), Strings, Horns, Harmonium, or one of two choirs of real
  singers, the Monks (men) and the TapeChoir (men and a woman an octave up, on a worn tape), with a pedal under it;
  the chords walk in the mode, bare fifths at first, richer (sus4, add9, sevenths) as the adventure goes on;
- a **Sequence** and a **Sequence 2**: plucked and struck figures that carry the rhythm (Harp, Lute, Virginal,
  Dulcimer, Bells, Celesta; Low Harp, Pizz, Low Bell, Sub, Organ Ped): arpeggios in an arch, danced drones, grounds,
  fifths, pedals, one figure a bar, a note turned now and then;
- a **Lead**: a modal melody in calls and answers, with medieval rhythms, cadences on the final, a raised leading
  note, a Landini cadence or a trill now and then; held voices (Flute, Recorder, Shawm, Fiddle, Horn, Voice, Pipes)
  or plucked and struck ones (Lute, Harp, Virginal, Bells, Celesta), alone or with a second voice (organum, octave,
  unison or dialogue). Play it on the white keys: three notes or more and a pause become its theme;
- an **Atmosphere**: Wind, Bells, Wraiths, Air, Cave, Drops, Hail, Stereo Rain, Water or Fire;
- **drums**: timpani, toms, frame drums, a bass drum, a field drum, a gong: ritual strokes, processions, a dance;
- **Tape**: a worn 90s cassette over the mix, wow, saturation and hiss, from clean to a copy of a copy;
- an **arc** that never ends: Emerge (the layers come in), Flow, Solo (the Lead and the drums to the fore) and
  Bridge (the layers part and come back), and every layer's brightness wandering on its own clock.

## In short

| | |
|---|---|
| White keys | Play the Lead, in the adventure's mode (the key it sounds is lit) |
| Black keys | Eleven effects, each while held: Thunder, Roll, War drum, Call (the atmosphere's sound), Repeat, Shimmer, Freeze, Octave, Tutti (the full organ), Distant (from another hall), Organum (the sequences doubled a fifth above) |
| PLAY · REC · EDIT | Play / rest · a tap: hold, held: the effects grid (16 effects on the white keys) · a tap: the Chords page, held: the next chord |
| SEL | PERFORM: the knobs Filter, Wet, Energy, Sweep; white 1–5 mute the Drone, Sequence, Lead, Sequence 2, Atmosphere, black 1–5 solo them; white 12 and black 9 the drums; white 6 held: the levels; the top key: the Lead forgets its ideas. Held: Lock |
| HOME | The DungeonQuest page (Filter, Evolve, Motion, Drift); again, the Key page (Tempo, Root, Mode, Transpose) |
| ENV | The Drone (Pedal, Room, Swell, Attack); again, its sound; again, its Move page |
| ARP | The Sequence (Density, Octave, Length, Grid); again, its sound; again, its Repeats; again, its Move page |
| LFO | The Lead (Phrases, Drive, Glide, Vibrato; its octave on OCT− / OCT+); again, its sound; again, its Move page |
| SEQ | Sequence 2 (Chance, Octave, Length, Level); again, its sound; again, the Pattern page; again, its Move page |
| SAVE | The Atmosphere; again, its sound; again, its Move page; again, Drums & Tape |
| FX | Space (Echo, Echo time, Feedback, Reverb); again, Blur, Tone, Width, Size |
| GLO | Setup (Tune, MIDI out, Lights, Save); again, the Arc (Lead in, Bridge, Arc, Memory). Held: saves all nine adventures; held on: the adventure back to its recipe |
| ALGORITHM · PRESETS · SELECT | A layer's instrument · the adventure · a layer's level |

The [manual](docs/MANUAL.md) has the rest: every page, knob and key, the arc, the adventures, MIDI, saving and
troubleshooting.

## Installing

DUNGEONQUEST is installed like any FM-1 firmware. Download the latest `.fwsc` from the [Releases](https://github.com/teonocalt-cloud/fm1-DungeonQuest/releases) page (or build
`build/amb.fwsc` yourself, below), then write it to the FM-1 with M-VAVE's flasher (M-Flasher) or over USB with
`python3 tools/fm1_install.py dungeonquest-X.Y.Z.fwsc`. To go back to the
factory firmware, flash M-VAVE's own; [BUILDING.md](BUILDING.md) also covers recovering an FM-1 that won't start.
A new version may reset what you saved, when its adventures change.

## Building and testing

The toolchain is NACHTFAHRT's (see [BUILDING.md](BUILDING.md) and [EMULATOR.md](EMULATOR.md)); build the host
programs with clang (`CC=clang`):

```
CC=clang tests/run_tests.sh   # the engine, the app in a simulator, the scenarios
web/emu/build.sh              # the browser emulator: build/emu (serve it, open index.html)
./build.sh                    # build/amb.fwsc, for the FM-1
```

`build/host/amb_host SCRIPT OUTDIR` runs the whole app on a computer from a script (`tests/scenarios/*.amb`), with
audio and screenshots coming out.

## Credits

DUNGEONQUEST is by Polo, made with Claude (Anthropic) as a coding partner. It stands on the work of many others:

- **[NACHTFAHRT](https://github.com/FartyPants/fm1-nachtfahrt)** by FartyPants (Cranky Man): the engine DUNGEONQUEST
  grew from (the arc, the sequences, the Lead's calls and answers and its memory, the filter motion, the effects
  grid, PERFORM, the screen reader, the browser emulator); its own recordings of rain and of the water at Umeda are
  the Stereo Rain and Water atmospheres. NACHTFAHRT is a fork of [DUB-1](https://github.com/sbegueria/fm1-dub), a
  fork of [AMB-1](https://github.com/charlesvestal/fm1-amb) by Charles Vestal: the echo chain, the pieces system,
  the chord walk, the UI.
- **[Felucca](https://github.com/hugelton/Felucca)** by Leo Kuroshita (Hügelton Instruments): the platform (hardware
  layer, USB, update loader, storage, installer), by way of [X0X](https://github.com/charlesvestal/fm1-x0x) and
  [FoMni-1](https://github.com/charlesvestal/fm1-fomni); Shimmer's octave shifter after Felucca's OCT UP; the
  atmospheres' noise after NOISE in [Skiff](https://github.com/illuminus5/skiff) (Paul Kellet's pink filter); flash
  and update fixes from [felucca-bsp](https://github.com/hugelton/felucca-bsp) and
  [fm1-gm](https://github.com/jartificer/fm1-gm).
- **[GR!MM](https://github.com/teonocalt-cloud/grimm)**: the choirs, singers measured from real voices (Gregorian,
  Nuns and Cathedral), for the Monks, the TapeChoir and the Lead's Voice.
- **[VocalSet: A Singing Voice Dataset](https://doi.org/10.5281/zenodo.1442513)** by Julia Wilkins, Prem
  Seetharaman, Alison Wahl and Bryan Pardo (Northwestern University, 2018), CC BY 4.0: the recordings the choirs'
  wavetables are made from (changed: single cycles measured from them; see [LICENSING.md](LICENSING.md)).
- **[AISLING](https://github.com/stephencummins/fm1-aisling)** by Stephen Cummins: the audio rendered a block ahead;
  its medieval instruments on the FM-1 were a source of ideas.
- The plate reverb is Jon Dattorro's ("Effect Design, Part 1", JAES 1997), as in FoMni-1; the plucked strings
  follow `pluck.c` in M-VAVE's [fm1_open](https://github.com/m-vave/fm1_open) (after DaisySP's String, Electrosmith
  and Emilie Gillet; MIT); Freeze's granular cloud follows CLOUD in [JIANT](https://github.com/juanjiant-bit/JIANT);
  Stereo Rain is decoded with [SEA](https://github.com/Daninet/sea-codec) (Dani Biro).
- Fonts (SIL OFL 1.1): Alegreya SC (The Alegreya Project Authors), Pirata One (Rodrigo Fuenzalida, Nicolas Massi),
  UnifrakturMaguntia (j. 'mach' wust).
- The screen reader speaks the protocol of the [FM-1 Screen Reader](https://charlesvestal.github.io/fm1-reader/);
  the idea of running FM-1 firmware in the browser comes from [Groove OS](https://www.groove-os.com/).

GPL-3.0-only, see [LICENSE](LICENSE) and [LICENSING.md](LICENSING.md) for where every part comes from. The choirs'
wavetables are CC BY 4.0.

M-VAVE and FM-1 are trademarks of their owners. DUNGEONQUEST is not affiliated with M-VAVE, Hügelton Instruments, or
the authors of the works above.
