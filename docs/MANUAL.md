# DUNGEONQUEST

*[Version française](MANUAL.fr.md)*

DUNGEONQUEST turns the M-VAVE FM-1 into a generative **dungeon synth** machine, after the tapes of the 1990s:
church organs and choirs in the dark, plucked harps and lutes, slow modal melodies, bells, wind and dripping water,
and a worn cassette's hiss over it all. It has nine **adventures**, each in its own mode, metre and instruments,
and each plays for ever, never quite the same.

A drone holds a chord in the mode; two plucked or struck figures carry the rhythm over it; a melody, the Lead,
sings in calls and answers; an atmosphere (fire, wind, wraiths, a cave) and the drums pass behind. Each adventure
opens from the drone, flows, gives the Lead its turn, crosses a bridge, and goes on. Listen, and play: let it run
for hours, or join in. Play a melody on the white keys and the Lead answers it, takes it as its theme and grows new
ideas out of it; hold a black key for thunder, a war drum, the full organ or the music from another hall.

Source: [github.com/teonocalt-cloud/fm1-DungeonQuest](https://github.com/teonocalt-cloud/fm1-DungeonQuest).
DUNGEONQUEST is a fork of [NACHTFAHRT](https://github.com/FartyPants/fm1-nachtfahrt), FartyPants' Berlin School
firmware for the FM-1, itself a fork of DUB-1 and AMB-1: it keeps their engine and platform, and replaces their music.

**Status: work in progress**, no release yet. It runs on the FM-1 (installed from a build) and in the browser
emulator, from the same code.

![DUNGEONQUEST playing Crypts: the adventure and its mode at the top, Flow on the left over six meters, the chord C5 in the rosace in the middle, the skull under ECHO on the right, two lanes of lozenges below, the DungeonQuest page's four knobs at the bottom](img/dq/main_crypts.png "Crypts playing")

---

## Contents

1. Install
2. Getting started
3. Controls
4. The screen
5. The layers
6. The arc and the filter motion
7. The adventures
8. The pages
9. The effects grid and the black keys
10. PERFORM
11. MIDI
12. Saving
13. Troubleshooting
14. Credits

---

## 1. Install

**Try it first in the emulator.** It is the same code the FM-1 runs, with sound, in a browser. Build it
with `web/emu/build.sh`, serve `build/emu` (for example `python3 -m http.server --directory build/emu`) and
open the page. [EMULATOR.md](../EMULATOR.md) has the details.

**On the FM-1:** `./build.sh` makes `build/amb.fwsc` ([BUILDING.md](../BUILDING.md) has the toolchain). Write it
to the FM-1 with M-VAVE's flasher (M-Flasher), or over USB with

```
python3 tools/fm1_install.py build/amb.fwsc
```

(Python 3 with `pip3 install mido python-rtmidi`, the FM-1 connected by a USB data cable and switched on.)
Don't unplug it while it's writing; when it finishes, the FM-1 restarts into DUNGEONQUEST. M-VAVE's own updater
puts the stock firmware back.

A new version may start again from the nine recipes, forgetting what you saved, when the adventures themselves
change.

> Installing other firmware is at your own risk. If the FM-1 ever won't start, see
> [Recovering an FM-1 that won't start](#recovering-an-fm-1-that-wont-start).

---

## 2. Getting started

![The launch screen: a sword in a frame, DungeonQuest in red fraktur, An Endless Quest by Polo](img/dq/launch.png "The launch screen")

When the FM-1 starts, the launch screen stays about three seconds, then the main screen comes up, **resting**:
DUNGEONQUEST waits for you to press PLAY. A few minutes with it:

1. **Listen.** Press **PLAY**. The first adventure, Crypts (C Phrygian, 60), opens from its organ, with water
   dripping in the dark; the harp comes in, then the horn sings. Turn MASTER for the volume.
2. **Try another adventure.** Turn PRESETS. Each of the nine has its own mode, metre, tempo, instruments,
   atmosphere and drums: Vespers sings, Tavern dances in 6/8, Tombs is a slow procession under a choir on tape.
3. **Play the Lead.** Press a white key: the Lead plays that step of the mode, from the root up, and its key
   lights while it sounds. Play three notes or more and pause: the Lead takes them as its theme, answers you a
   beat or two later in your rhythm, and brings your notes back later.
4. **Hold a black key.** The black keys stay lit: each plays an effect while you hold it. The first is
   **Thunder**; the ninth, **Tutti**, pulls out the full organ (see [The black keys](#the-black-keys)). While an
   effect is held, the skull's eyes glow red.
5. **Shape the rhythm.** Press ARP: the Sequence page. KNOB 1 (Density) thins it out or fills it in; KNOB 3
   (Length) makes it shorter or longer. Press ARP again for its sound (Cutoff, Decay), again for its **Repeats**
   (each note played again by the echo), and once more for its **Move** page.
6. **Hold the echo.** Tap REC: the echo stops listening and repeats what it holds while the music goes on dry
   above it. Tap REC again to let it go. Hold REC: the effects grid, sixteen effects on the white keys.
7. **Perform.** Tap SEL: white keys 1–5 mute the five layers, black keys 1–5 solo them, white 12 mutes the
   drums, and white keys 7–11, held, sweep, open or shut the filter, drop both sequences out or push the echo.
8. **Change the sound.** On a layer's page, turn **ALGORITHM**: a new instrument (the Drone's organ becomes
   Strings, Horns, Monks…). **SELECT** sets the layer's level. Press SAVE four times: **Drums & Tape**, the drums'
   level and how worn the cassette sounds.
9. **Rest.** Press PLAY: the music stops and the echo and reverb ring away. PLAY again and the adventure opens
   again from the top.

What you change is kept with the adventure. DUNGEONQUEST saves it by itself while resting; or hold GLO for half a
second.

---

## 3. Controls

| Control | What it does |
|---|---|
| MASTER | The volume |
| SELECT | On a layer's pages (the Drone, the Sequence, the Lead, Sequence 2, the Atmosphere, and each one's further pages), the layer's level, 1 a click: a ring in the middle of the screen shows it, and the header says it ("SEQ 64"). On the DungeonQuest page it turns **Energy**, PERFORM's, so you can play the keys and push Energy at once. Elsewhere it does nothing |
| PRESETS | The adventure (nine) |
| ALGORITHM | On a layer's page, its instrument (on the Atmosphere's pages, its character). On the Chords page, how the chords walk (Home, Wander, Free, Modal) |
| OCT− / OCT+ | On the Sequence's, the Lead's and Sequence 2's pages, the layer's octave, a step a press (the Sequence −2 to 2, the Lead and Sequence 2 −2 to 1). OCT+ is lit while that octave is above where the adventure was loaded, OCT− while it's below. On the other pages they do nothing. Both held 5 s: the update mode |
| KNOB 1–4 | The four values at the bottom of the page. The rule above them says what the one turning does |
| White keys | Play the Lead in the adventure's mode: the first white key is the root, the next the mode's second step, and so on up. While the Lead sounds a note, that key is lit. Three notes or more and a pause become the Lead's theme (see [The layers](#5-the-layers)). On the Pattern page they write the steps instead; in PERFORM they mute, play moves, and the top one makes the Lead forget; with REC held they're the effects |
| Black keys | Eleven effects, each while the key is held: Thunder, Roll, War drum, Call, Repeat, Shimmer, Freeze, Octave, Tutti, Distant, Organum (see [The black keys](#the-black-keys)). They stay lit; a key goes dark while its effect is held. In PERFORM, the solos; on the Pattern page, the accents |
| PLAY | Play / rest |
| REC | A tap: hold (the echo and the cloud repeat what they hold). Held: the effects grid |
| EDIT | A tap: the Chords page. Held: the next chord, on the next bar. Held on (1.5 s): new chords |
| SEL | A tap: PERFORM. Held: **Lock** (the sequences stop varying, each pass as the last, until SEL is held again; not saved) |
| HOME | The DungeonQuest page; again, the Key page |
| ENV | The Drone; again, its sound page; again, its Move page |
| ARP | The Sequence; again, its sound page; again, its Repeats; again, its Move page |
| LFO | The Lead; again, its sound page; again, its Move page |
| SEQ | Sequence 2; again, its sound page; again, the Pattern page; again, its Move page |
| SAVE | The Atmosphere; again, its sound page; again, its Move page; again, Drums & Tape |
| FX | The Space page; again, the Echo page |
| GLO | The Setup page; again, the Arc page. Held half a second: save. Held on (1.5 s): the adventure back to its recipe |

**Nudges.** Hold a layer's button (ENV, ARP, LFO, SEQ) for half a second: its sound takes a small step
somewhere new (its filter, envelope, tone or vibrato, never its sends or octave). Hold it on for 1.5 s: a
shake, a new instrument and bigger steps. HOME held on shakes every layer at once. Each step is pulled back
towards the adventure's recipe, so nudges explore around its sound rather than wander off. With Evolve over 40,
DUNGEONQUEST nudges a layer by itself now and then.

A long press says what it did on a card in the middle of the screen.

---

## 4. The screen

The screen is a page of a grimoire: a warm black, bone-white letters, a vermilion rubric, and each layer in its
own pigment: the Drone ochre, the Sequence verdigris, the Lead vermilion, Sequence 2 azurite, the Atmosphere stone,
the drums rust. A little fixed dust lies on it.

- **Top:** the adventure's name on a vermilion band, its root and mode in small capitals; on the right, the tempo
  (EXT under MIDI clock) with a cross pattée that beats with it (a play triangle while resting), and a dot while
  there are unsaved changes. Messages take its place for a moment.
- **Top left:** the section of the arc (Emerge, Flow, Solo, Bridge), with **hold** and **lock** after it while
  they're on, and under it the eight bars of the phrase as small lozenges.
- **Top right:** the page's name, in red blackletter.
- **Left:** six **meters**, one for each layer in its pigment: the Drone, the Sequence, the Lead, Sequence 2, the
  Atmosphere, the drums. Each rises with what its layer is playing. Across the first five, a tick shows where that
  layer's filter has moved to: above the middle, brighter; below, darker; six pixels for each octave.
- **Middle: the rosace.** The chord the Drone plays, its name in the middle (C5 is a bare fifth, the chords
  growing richer as the adventure goes). Round it, a rosace of twelve lozenges: each note of the Sequence lights
  one on the inner circle (verdigris), each note of Sequence 2 one on the outer (azurite), in turn, clockwise from
  the top; the echo's repeats are dimmer. **Hold** turns them purple. A new chord comes in bright for a moment.
- **The crown:** round the rosace, a ring of ochre lozenges shows how far the chord has gone: it grows clockwise
  from 12 o'clock, bar by bar, and is full when the chord changes. In the chord's last bar it is brighter, so you
  can play a phrase into the change. With Drift at Hold (the chord never changes) there is no crown.
- **Right:** the echo's level (ECHO), and under it **the skull**: its eyes glow red while an effect is held (the
  grid, a black key, a PERFORM move), and fade a second after.
- **A ring in the middle:** while you turn SELECT on a layer's page, its level as a big knob in its pigment, the
  number inside and the layer's name under it (grey and MUTED if it's muted); it fades a moment after.
- **Below:** two **lanes**, the Sequence and Sequence 2, each as long as its sequence: a lozenge for each step
  that plays, a speck for a rest, and a cursor on the step playing now. On a layer's page, the other lane is
  greyed.
- **Bottom:** the layer's instrument, then the page's four knobs and their values, under a rule with a lozenge in
  its middle. While a knob turns, the rule says what it does.

![The Tutti key held: the skull's eyes glow red](img/dq/tutti.png "An effect held: the skull's eyes")

**The filter motion, shown.** On a layer's *sound* page (the one with its brightness knob), a small dot sits on
that knob's ring where the filter really is now: the knob's own pointer stays where you set it. Under the lanes the
screen says how far it has moved: "MOVING DARKER, -1.5 OCT" or "DARKER, -0.8 OCT" once it has arrived (not shown
while it is within a tenth of an octave of the knob). The screen reader says it too.

![The Sequence's sound page: Cutoff, Decay, Reverb and Echo, with DARKER, -0.8 OCT under the lanes](img/dq/seqsound.png "A sound page: where the filter is now")

---

## 5. The layers

**The Sequence** (ARP; MIDI channel 2) carries the rhythm. It plays **figures**, one a bar, in the mode: an
arpeggio in an arch, a danced drone, a ground (the same steps by degree each bar), fifths, a pedal, a low
arpeggio; each adventure has its own. The first step of each bar is accented. Now and then (Evolve, Motion) a note
of the figure turns to its neighbour; the figure never changes its length. It follows the Drone's chord
(Transpose, on the Key page). In 4/4 a bar is eight eighths; in 3/4 and 6/8, six.

It plays them on a plucked or struck instrument: **Harp**, **Lute** (a course of two strings, a little apart),
**Virginal** (a small harpsichord: a plectrum, and a damper when the note ends), **Dulcimer** (struck strings),
**Bells** and **Celesta** (struck bars and bells, their partials tuned as real ones). The strings are physical
models (a pluck ringing round a delay line, as a string does), the bells sets of resonators. **Cutoff** is how
bright, **Decay** how long a note rings, from a third to three times the instrument's own.

**Density** decides how many of the figure's notes sound, the least important dropping out first. It also
drifts by itself, slowly, as the music goes, up to 85% of the way each side of the knob's value; **Motion**
(the DungeonQuest page) is how far. On the Sequence's page the Density knob shows where it is now as a second arc
inside its ring, with "MOVING DENSER, +N" or "MOVING SPARSER, -N" under the lanes.

How it plays follows the arc: in Emerge, only the beats; in Solo, denser, with passing notes; in a Bridge, the
Sequence comes down to the chord's root an octave under, on the strong beat.

![The Sequence page: Density, Octave, Length, Grid](img/dq/sequence.png "The Sequence page")

**The Repeats** (ARP, third page): each note played again at one of the echo's times (**Repeat A**, 100 is as
loud as the note), and a second time (**Repeat B**) into the rests only. They are real notes, so they go through
the filter and the echo like the rest. The adventures set them on the beat.

**Sequence 2** (SEQ; channel 4) is a second line, lower: **Low Harp**, **Pizz** (plucked strings), **Low Bell**,
**Sub** (a sine and its octave below) or **Organ Ped** (the organ's pedal). Its own figure (often fifths or a
pedal), its own length, so the two can drift apart and come back together. **Chance** thins it at random. With
**Motion**, at a change of section, Sequence 2 may move an octave up or down from where its Octave knob is set, and
back at the next change of section. Its **Pattern** page (SEQ a third time) lets you write the steps yourself.

**The Drone** (ENV; channel 1) holds the chord, with the root an octave under (the **Pedal**). Its instruments:

- **Organ:** a church organ's full chorus (8', 4', 2 2/3', 2' and a mixture);
- **Strings:** two saws a voice, drifting against each other;
- **Horns:** a brass body, warm and low;
- **Harmonium:** reeds and a bellows that breathes;
- **TapeChoir:** a choir of two men and a woman an octave above, on a worn tape (its wow);
- **Monks:** three men singing.

The two choirs are **real singers**: single cycles measured from recordings of real voices (VocalSet, by way of
GR!MM), each singer a little out of tune with the others, drifting, with his own vibrato. **Colour** chooses their
vowel, from 'oo' to 'ee'; for the other instruments it is darker or brighter. Every instrument plays through an
ensemble, so the chord is wide.

**Room** sets the drone further into the hall: less of it direct, more of it in the reverb. **Swell** is the
organ's swell box: the drone breathes, louder and a little brighter as the box opens, about every eleven seconds
(at 100, up to ±4 dB). The chord walks from degree to degree every **Drift** bars (the DungeonQuest page), or
follows the eight slots of the Chords page. The walk the adventures use, **Modal**, moves as the modes do (in
Aeolian, VI to VII; in Mixolydian, ♭VII to IV), never on a diminished or augmented chord, and colours each chord
by the arc: bare fifths and open triads in Emerge, sus4 and add9 in Flow, sevenths and ninths in Solo and the
Bridge.

![The Drone's page: Pedal, Room, Swell, Attack](img/dq/drone.png "The Drone's page")

**The Lead** (LFO; channel 3) is the melody. Its instruments:

- held: **Flute**, **Recorder**, **Shawm** (a double reed), **Fiddle** (a bowed string), **Horn**, **Voice** (four
  women singing, real singers as the choirs) and **Pipes** (bagpipes, with their drone on the root);
- plucked and struck: **Lute**, **Harp**, **Virginal**, **Bells** and **Celesta**: each note rings on, the ones
  before it ringing under it.

It plays in pairs of phrases, two to four bars long, with medieval rhythms (sung, slow or danced, after the
tempo): a call that ends open, on the mode's tenor, then its answer, ending closed on the final. At a close it may
raise the leading note, end on a Landini cadence (the seventh, the sixth, then the octave) or trill on the note
before. It moves mostly by step, never leaps a tritone, and keeps about an octave. In Tavern it may play an
**estampie**: each phrase twice, the first time open, the second closed.

It remembers its motifs: it plays one for a few pairs, then keeps it, varies it a little or finds a new one. How
much it keeps is **Memory** (the Arc page). Its first idea is the adventure's theme, and the theme comes back when
Solo begins, when a Bridge begins, and when it hasn't been heard for a while. Between pairs it breathes for bars
(**Phrases**: how often). Its vibrato comes in late. It may start **Lead in** bars after the adventure starts (the
Arc page), and plays from Emerge on, fully in Flow and Solo.

Some adventures give it a **second voice**: in **organum** (a fifth under, in the mode: Vespers, Throne), in
**unison** (Dungeon: a harp and a flute) or in **dialogue** (Tavern: the pipes call, the fiddle answers). The
second voice sits to the left, the first to the right. It is part of the adventure's recipe.

![The Lead's page: Phrases, Drive, Glide, Vibrato](img/dq/lead.png "The Lead's page")

The white keys play the Lead too, and **write its theme**. Play three notes or more (the last four bars of what you
play are kept, at most sixteen notes and rests) and pause for two beats. What you played was the call, and the Lead
**answers** it a beat or two later: your rhythm, its own notes but close to yours, ending on the chord. It does this
in any part of the adventure, even before **Lead in** (but not with Lead in **Off**, the Arc page: then your notes
are only played, and the Lead plays nothing else). From then on your notes are the adventure's theme: they come back
whole where the theme does, varied a little at a time like any of its ideas. One or two notes are just played,
nothing is kept; notes played while the Lead is muted aren't kept either. Stopping the music, or PANIC, forgets
notes you are in the middle of playing. A new adventure starts with new ideas, and so does PERFORM's **Forget**
(the top key).

After your theme, the Lead's own ideas **grow out of it**: the next one starts from it (its first notes carried on
in a new way, or the same again from another note of the chord, or its shape turned upside down), the ones after
stray further, and after a while its ideas are its own again: about 45 seconds at Memory 0, a minute and a half at
50, two and a half minutes at 100. Your theme itself keeps coming back.

**The Atmosphere** (SAVE) is a background. Its characters (ALGORITHM):

| Character | What it is |
|---|---|
| **None** | Nothing |
| **Wind** | Gusts of soft noise through a narrow band that wanders, sometimes whistling |
| **Bells** | A bell tolling far off, now and then |
| **Wraiths** | Moans of spectres, one or two at a time, rising then falling under where they began, over a low breath |
| **Air** | Slow breaths |
| **Cave** | Drips in a hollow place, over a deep hush |
| **Drops** | Water dripping, each drop a short ring at its own pitch |
| **Hail** | Heavy hail over a muffled rain |
| **Stereo Rain** | A recording of rain, a different rain in each ear |
| **Water** | Running water, noise shaped to a recording, never repeating |
| **Fire** | A fire: its rumble, crackles in clusters, a log popping now and then, the flames flickering |

Its knobs are named after what they do for that character (on Fire: Crackle, Flicker, Hiss, Tone, Pops; on
Wraiths: Moans, Spread, Hiss, Tone, Ring); a knob shown "-" does nothing for it. Width, Reverb and Echo are the
same for all.

**The drums** (channel 5 for the timpani, 10 for the others) are timpani, toms, frame drums, a bass drum, a field
drum and a gong. They play nothing in Emerge. Each adventure has its own amount (none, rare, moderate) and its own
manner: a **ritual** (strokes at the turns of the arc, a gong as Solo begins), a **procession**, a **dance** (a
frame drum, Tavern). Their strokes come at the entries of Solo, at the returns from a Bridge and at changes of
chord; a moderate one plays a pattern under the chords, more in Solo than in a Bridge, and a timpani roll may close a
Bridge. Their level is on the **Drums & Tape** page.

**Tape** (on the same page) puts the whole mix on a worn 90s cassette: wow (the pitch wavering slowly) and flutter,
a soft tape saturation that rounds the attacks, the highs lost, and a hiss that plays only while the music does.
At 0 it is clean; at 100, a copy of a copy. Each adventure sets its own, from 10 (Tavern) to 45 (Tombs).

![The Drums & Tape page: Level and Tape](img/dq/drums_tape.png "Drums & Tape")

---

## 6. The arc and the filter motion

An adventure is not a loop: it goes through sections, chosen as it plays. But it never ends by itself: once it has
opened, it goes on through Flow, Solo and Bridge for ever, until you stop it or change the adventure.

### The filter motion

Nothing fades behind your back. A layer whose level is up and which isn't muted always plays at its level (your
mutes, your solos and PERFORM's Drop are the only ways a layer goes quiet, and they are shown). What moves is each
layer's **brightness**: the Drone's Colour, the Sequence's and Sequence 2's Cutoff, the Lead's Tone and the
Atmosphere's Colour. DUNGEONQUEST moves each one's filter by an **offset in octaves from the knob**, never to a value
of its own. The knob keeps the value you gave it; turn it and the whole movement moves with it at once.

Each layer has a **Move** page: ENV (the Drone), LFO (the Lead) or SAVE (the Atmosphere) pressed a third time;
ARP (the Sequence) or SEQ (Sequence 2) a fourth time. Its four knobs are the same on every layer:

| Knob | What it does |
|---|---|
| **Width** | How far the filter may move, either way: up to 2 octaves at 100 (the Lead: three quarters of an octave). 0: no wandering. On the Sequence's page this is the **Sweep** knob |
| **Time** | How long one move takes to arrive, eased: from about a bar to 32 bars (the Lead never under 4) |
| **Rate** | How often a new move starts: 100, about every 2 bars; 50, about every 11; lower, rarer; 0, never |
| **Intro** | 0–64 bars. When the adventure starts, the filter begins closed and opens over this many bars. 0: open from the start |

![The Sequence's Move page: Width, Time, Rate, Intro](img/dq/seqmove.png "A Move page")

Each layer picks its own moves at random, so the layers diverge and converge. A new target near the knob's setting
is a little likelier than one at the edge, so the music comes back to the sound you set. The clock is the
transport's bars, so the motion stands still while the music rests, and follows an external MIDI clock.

### The sections

- **Emerge:** the opening, a few bars: the layers come in, the Sequence on the beats only, no drums.
- **Flow:** the figures, the Lead's phrases.
- **Solo:** the Lead and the drums to the fore; the Sequence denser.
- **Bridge:** each layer's filter takes an extra move of its own, darker or brighter at random, of up to
  **Bridge**'s amount (the Arc page), eased in and out again; the Sequence plays the chord's root, low. The layers
  part, and come together again at the end.

Sections last 16 to 64 bars; **Motion** (the DungeonQuest page) makes them shorter, and at 0 the adventure stays in
Flow.

### The master actions move by themselves

With Motion, PERFORM's **Filter**, **Wet** and **Energy** move on their own, slowly, and their knobs show it:
Filter swings gently between shut and open, Wet comes and goes, Energy follows the Sequence's long rise (the Arc
knob). Motion sets how far: at 0 none of them moves. Turn one of the three knobs (or SELECT on the DungeonQuest
page, for Energy) and your value holds until the next change of section; then the motion takes over again from your
value, without a jump. Lock holds all three where they are. A new adventure, or PLAY from the top, starts the motion
from its beginning.

### The Arc page

![The Arc page: Lead in, Bridge, Arc, Memory](img/dq/arc.png "The Arc page")

GLO twice. **Lead in** (0–64 bars): how long after the adventure starts the Lead may play. Past 64 it is **Off**:
the Lead plays only what you play on the white keys or over MIDI in, in its own voice. **Bridge** (0–100): how far
the Bridge moves the filters. **Arc** (0–100): the length of the Sequence's slow rise to a peak and back (0: none).
**Memory** (0–100): how much the Lead keeps its ideas: at 100 it holds on to a motif, at 0 it changes it nearly every
phrase.

---

## 7. The adventures

| # | Adventure | Mode, metre, tempo | Drone | Sequence · Sequence 2 | Lead | Atmosphere | Drums | Tape |
|---|---|---|---|---|---|---|---|---|
| 1 | **Crypts** | C Phrygian, 4/4, 60 | Organ | Harp · Low Bell (level 0) | Horn | Drops | rare, ritual | 35 |
| 2 | **Vespers** | D Dorian, 4/4, 64 | Monks | Bells · – | Voice, a second Voice in organum | Bells | none | 25 |
| 3 | **Bivouac** | E Dorian, 3/4, 72 | Strings | Harp · – | Lute | Fire | rare, procession | 20 |
| 4 | **Tavern** | D Mixolydian, 6/8, 66 | Harmonium | Dulcimer · Pizz | Pipes and Fiddle in dialogue | Fire | moderate, dance | 10 |
| 5 | **Necromancer** | F Phrygian dominant, 4/4, 62 | TapeChoir | Bells · Low Bell (level 0) | Bells, low | Wraiths | rare, ritual | 40 |
| 6 | **Winter** | A Minor, 4/4, 66 | Strings | Harp · – | Celesta | Wind | none | 25 |
| 7 | **Throne** | D Minor, 3/4, 64 | Organ | Virginal · Organ Ped | Horn, a second Horn in organum | Wind | rare, procession | 20 |
| 8 | **Tombs** | B Phrygian dominant, 4/4, 90 | TapeChoir | Lute · Low Bell | Shawm | Cave | rare, ritual | 45 |
| 9 | **Dungeon** | E Minor, 4/4, 70 | Horns | Harp · Low Harp | Harp and Flute in unison | Drops | rare, ritual | 30 |

In 6/8 the tempo is the dotted quarter. A Sequence 2 at level 0 is there to bring in with SELECT on its page.

- **Crypts:** the organ in the dark, a harp, a horn calling; water dripping.
- **Vespers:** monks, bells, and two women's voices a fifth apart, as in the oldest polyphony.
- **Bivouac:** a camp at night in 3/4: strings, a harp and a lute by the fire.
- **Tavern:** a dance in 6/8 by the hearth: harmonium, dulcimer, pizzicato, the pipes and the fiddle answering each
  other, a frame drum, the Lead's phrases in estampie.
- **Necromancer:** a choir on tape in Phrygian dominant, low bells, wraiths moaning.
- **Winter:** strings and a celesta in the wind; no drums.
- **Throne:** a court in 3/4: organ, virginal, the organ's pedal in fifths, two horns in organum.
- **Tombs:** the slowest procession, under a choir on tape: a lute, a low bell, a shawm; a cave.
- **Dungeon:** horns, two harps, a harp and a flute in unison; water dripping.

Everything in the table can be changed and saved, adventure by adventure. A few things are the recipe's only and come
back with it when the adventure is loaded: the metre, the figures, the drums' amount and manner, the Lead's second
voice and the estampie.

---

## 8. The pages

Each layer's pages share a layout: its main page has how much (K1), its octave (K2) and two of its own; its
sound page has brightness, envelope, Reverb and Echo (the layer's sends); its **Move** page has Width, Time,
Rate and Intro (see [The arc and the filter motion](#6-the-arc-and-the-filter-motion)).

![The DungeonQuest page: Filter, Evolve, Motion, Drift](img/dq/home.png "The DungeonQuest page")

**HOME: DungeonQuest:** Filter (on everything, Off in the middle: turned down it shuts; turned up it opens), Evolve
(how often a figure changes a note), Motion (how much, and how quickly the sections move; 0: Flow for ever), Drift
(bars per chord: 2–64, or Hold).

**HOME again: Key:** Tempo (60–160), Root, Mode (Major, Dorian, Phrygian, Lydian, Mixolydian, Minor, Pentatonic
major and minor, Harmonic minor, Phrygian dominant), Transpose: how the sequences follow the chord. **Parallel**
moves the whole figure by the chord's interval (it may leave the mode), **Diatonic** moves it by steps of the mode
(it stays in the mode) and **Bed** doesn't move it (the chord changes under it).

**ENV: Drone:** Pedal (the root an octave under), Room, Swell, Attack (how slowly the chord swells in). **Its
sound:** Colour (darker or brighter and wider; on the choirs, their vowel), Release (how long it fades at a
change), Reverb, Echo. **Its Move page:** Width, Time, Rate, Intro (on the choirs they move the vowel).

**ARP: Sequence:** Density, Octave (−2 to 2), Length (3–16), Grid (8ths or 16ths). **Its sound:** Cutoff, Decay,
Reverb, Echo. **Repeats:** Repeat A, A time, Repeat B, B time (an eighth to a bar, dotted or not). **Its Move page**
(a fourth press): Width (this is Sweep), Time, Rate, Intro.

![The Repeats page: Repeat A, A time, Repeat B, B time](img/dq/repeats.png "The Repeats page")

**LFO: Lead:** Phrases, Drive (0 clean, up to a fuzz at 100; its level kept, the echo and reverb take it driven;
0 in every recipe), Glide (how long it slides, note to note), Vibrato. Its octave (−2 to +1) is on OCT− / OCT+. **Its sound:** Tone
(dark and soft, or bright; on the Voice, its vowel), Attack, Reverb, Echo. **Its Move page:** Width, Time, Rate,
Intro (the tone's wander is kept gentle).

**SEQ: Sequence 2:** Chance, Octave, Length, Level. **Its sound:** Cutoff, Decay, Reverb, Echo. **SEQ a third
time: Pattern:** write the sequences yourself. KNOB 1 picks a lane: Steps (which of the Sequence's steps play),
Steps 2 (Sequence 2's), Octaves and Octaves 2 (which steps jump an octave), Skips (steps passed over). The white
keys are its sixteen steps, the black keys accent them. KNOB 2 is the Accent, KNOB 3 the lane's
chance, KNOB 4 Play: **Auto** (generated) or **Pattern** (as written). **SEQ a fourth time: its Move page**.

![The Pattern page: the lanes Seq, Seq 2, Oct, Oct 2, Skip, and Lane, Accent, Chance, Play](img/dq/pattern.png "The Pattern page")

**SAVE: Atmosphere:** four knobs named for its character (Density, Width, Drift and Air by role), ALGORITHM its
character. **Its sound:** Colour and Ring (named for its character too), Reverb, Echo. **Its Move page:** Width,
Time, Rate, Intro. **SAVE a fourth time: Drums & Tape:** Level (the drums), Tape.

![The Atmosphere page on Drops: Drops, Width, Showers, Hiss](img/dq/atmos.png "The Atmosphere page")

**FX: Space:** Echo (how much of everything goes into it), Echo time (an eighth to a bar), Feedback (how long the
repeats go on, in seconds), Reverb. The echo is a tape echo that ping-pongs left and right. **FX again: Echo:**
Blur (clean repeats to a dissolving wash), Tone, Width, Size (how long the plate rings).

![The Space page: Echo, Echo time, Feedback, Reverb](img/dq/space.png "The Space page")

**GLO: Setup:** Tune (±50 cents), MIDI out (On, Off), Lights (On, Keys, Off), Save. The audio load shows top right
(see [Troubleshooting](#13-troubleshooting)). **GLO again: Arc:** Lead in, Bridge, Arc, Memory.

**EDIT: Chords:** eight slots. In **Endless** the walk writes them and slot 1 plays; on each change they move up a
slot. A key writes a slot's root, KNOB 2 its kind (Empty is a gap, Major, Minor, Sus2, Sus4, Dim, Aug), KNOB 3 its
type (Triad, 6, 7, Maj7, 9, 11, Add9), KNOB 4 Play: Endless or **Loop** (the slots in turn, nothing new). ALGORITHM
sets the walk: Home, Wander, Free, or **Modal** (the adventures' own, see [The layers](#5-the-layers)).

![The Chords page: eight slots, the walk Modal](img/dq/chords.png "The Chords page")

---

## 9. The effects grid and the black keys

![The effects grid, REC held: four rows of four](img/dq/grid.png "The effects grid")

Hold REC: the grid fills the screen, four rows of four, one effect on each white key. An effect lasts while its key
is held; several can be held together. Let go of REC and the keys still held keep theirs until they're let go.

| | | | | |
|---|---|---|---|---|
| **Echo** | **Repeat:** the Sequence thrown into the echo | **Time:** the echo's time doubled | **Hall:** a great stone hall, the plate's tail long, the music into it | **Shimmer:** the plate climbing in octaves |
| **Tone** | **Low:** a low-pass on everything | **High:** a high-pass on everything | **Choir:** a men's choir swelling on the chord | **Toll:** a deep bell tolling while held |
| **Space** | **Reverb:** the dry music into the plate | **Storm:** thunder, far off: a crack, then the rumble rolling | **Freeze:** the cloud holds what it has | **Wash:** everything into the echo and the plate, the dry down |
| **Moves** | **Octave:** the Sequence an octave up | **Call:** the atmosphere's own sound, now | **Drum:** the war drum, very low, a long ring | **Roll:** the timpani rolling on the root, swelling, a stroke when let go |

**Shimmer:** while it is held, the plate's tail is pitched an octave up and fed back into the plate, so each time
round it climbs another octave, darker as it climbs and fading out after about two octaves. Let go and what is
already in the plate dies away with its tail.

**Call** brings the atmosphere's own event at once, and again every 2.5 seconds while held: a moan (Wraiths), a
stroke of the bell (Bells), a drip (Cave, Drops), the fire's rumble swelling as a log catches (Fire), a gust (Wind),
a swell (the others). Nothing with None, or with the atmosphere at 0 or muted. **Drum** and **Roll** follow the
drums' level and mute.

### The black keys

In normal playing the black keys play effects too, each **while it is held**, so one hand can play the Lead on the
white keys and the other the effects. Left to right, the sounds first, then the effects:

| Black key | Effect |
|---|---|
| 1 | **Thunder** (the grid's Storm) |
| 2 | **Roll** (the grid's) |
| 3 | **War drum** (the grid's Drum) |
| 4 | **Call** (the grid's) |
| 5 | **Repeat** (the grid's) |
| 6 | **Shimmer** (the grid's) |
| 7 | **Freeze** (the grid's) |
| 8 | **Octave** (the grid's) |
| 9 | **Tutti:** the organ's full stops: the pedal and the drone up, the sequences denser, everything a little brighter |
| 10 | **Distant:** the music heard from another hall: darker, less of it direct, more of it in the reverb |
| 11 | **Organum:** both sequences doubled a fifth above, in the mode (never a tritone: a perfect fifth instead), a little softer |

The first eight are the grid's own effects, not copies: a black key and the grid's white key for the same effect are
one effect, on while either is held. Tutti, Distant and Organum ease in over about a second and back over about
three when you let go. In PERFORM the black keys solo, and on the Pattern page they accent steps. The screen reader
names the effect as each key goes down.

---

## 10. PERFORM

![PERFORM: the knobs Filter, Wet, Energy and Sweep](img/dq/perform.png "PERFORM")

Tap SEL. The knobs become the master actions: **Filter** (as on the DungeonQuest page), **Wet** (the whole music
dry, or drowned in the echo: every layer's echo send), **Energy** (sparser or busier: the Sequence's Density,
levels, Sweep, note length, Cutoff, and Repeat B), and **Sweep** (how far the Sequence's cutoff wanders on its own:
its Width on the Move page). With Motion, Filter, Wet and Energy also move by themselves (see
[The master actions move by themselves](#the-master-actions-move-by-themselves)). The keys that do something are
lit:

- **White 1–5:** the Drone, the Sequence, the Lead, Sequence 2, the Atmosphere, muted and back (their levels
  kept). A mute is complete: a muted Lead lets go of its note at once, and a muted layer sends no MIDI notes.
- **Black 1–5:** the same, soloed (more than one: they play together).
- **White 12:** the drums muted and back; **black 9:** the drums soloed.
- **White 6, held:** the **Mix** page: the knobs become the levels (Drone, Seq, Lead, Seq 2).
- **White 7–11, held:** **Sweep** (the Sequence's filter swept), **Open**, **Shut** (the filter pushed),
  **Drop** (both sequences out), **Echo** (the echo pushed, everything in and feeding back).
- **The top key:** **Forget**. The Lead forgets everything it remembers: its ideas, its theme (yours too), a figure
  you were in the middle of playing, and an answer it was about to give. It thinks of a new theme, as at the start of
  an adventure, and plays again within a few bars. Nothing else changes.

SEL again, or a page's button, leaves.

---

## 11. MIDI

MIDI comes in over USB and the TRS jack, and goes out over USB.

- **Out** (MIDI out On, the Setup page; a muted layer sends nothing): the Drone on channel 1, the Sequence (and its
  repeats) on 2, the Lead on 3, Sequence 2 on 4, the timpani on 5, the other drums on 10, and, on its own tempo,
  clock with start and stop.
- **In, clock:** the music follows MIDI clock, and start, continue and stop start, continue and stop it. The screen
  shows EXT for the tempo; when the clock stops, DUNGEONQUEST goes back to its own.
- **In, notes (any channel):** they play the **Lead**, as the white keys do: each note sounds as the nearest note of
  the mode, one at a time; the Lead's Octave shifts it. A figure you play is taken as the Lead's theme, as the keys'
  is. The Lead must be on, not muted.

### Screen reader

DUNGEONQUEST can tell the [FM-1 Screen Reader](https://charlesvestal.github.io/fm1-reader/) what its screen shows,
over USB: the page and its knobs, a knob's value as it turns, the adventure, its key and tempo, the chord as it
moves, the effects as they're held, and every message. Press W in the reader to hear the whole screen again, with
the section of the arc and how far a filter has moved. The FM-1 says nothing until the page connects.

---

## 12. Saving

DUNGEONQUEST keeps all nine adventures in the FM-1's memory, each as you left it (its levels, instruments, knobs,
the drums' level and Tape), with Tune, MIDI out and Lights.

- **By itself:** a few seconds after a change, while resting (writing to the memory interrupts the sound for a
  moment, so it never happens while the music plays). A dot at the top means unsaved changes.
- **GLO held** half a second: saves now ("SAVED").
- **Setup's KNOB 4 (Save):** shows Save while there are unsaved changes, Saved once there aren't; a turn saves.
- **GLO held on** (1.5 s): the adventure back to its recipe ("RESET"); not saved until the next save.

Lock and PERFORM's Filter, Wet and Energy aren't saved; a change of adventure (or GLO's reset) returns the three to
0. Projects saved by NACHTFAHRT, DUB-1, AMB-1 or an earlier DUNGEONQUEST build whose adventures were different
aren't read: DUNGEONQUEST starts with its nine recipes.

---

## 13. Troubleshooting

**The audio load:** the Setup page shows it top right, `CPU x/y`: x the load now, y the heaviest block of the last
two seconds, in percent; `!n` after it counts the times the sound could not keep up. DUNGEONQUEST renders the audio
a block ahead, so a peak over 100 is absorbed; if `!` appears, lower Tape or the atmosphere, or choose lighter
instruments.

**Update mode:** hold OCT− and OCT+ together for five seconds. A countdown appears; let go before it ends to cancel.

**Calibration:** if a button or knob does the wrong thing, hold OCT− and OCT+ while you switch the FM-1 on. The
screen asks you to press each button and turn each knob in turn.

**After a crash:** DUNGEONQUEST shows a red CRASH screen and restarts by itself. The next start shows RESTARTED AFTER
A CRASH and an address (PC ...) for a moment; if you report the problem, include it and what you were doing.

**Safe mode:** if DUNGEONQUEST crashes twice in a row while starting, it starts in SAFE MODE: no sound, but USB works,
so you can reinstall with `tools/fm1_install.py` or put the stock firmware back with M-VAVE's updater. Press PLAY to
try starting DUNGEONQUEST normally. If even safe mode fails twice, the FM-1 drops into the chip's own update mode,
and only the rescue below can reach it.

### Recovering an FM-1 that won't start

An FM-1 in the chip's own update mode shows a blank screen, and neither the installer nor M-VAVE's updater can see
it. It goes there by itself when safe mode fails twice, and you can send it there: hold **OCT−** and **OCT+** for 5
seconds, until the screen goes dark. The computer then sees a USB disk called `WL82 UBOOT1.00` (a Mac says it cannot
read it: press Ignore, never Initialise). On a Mac or Linux, in a checkout of the source, run:

```
bash tools/fm1_rescue.sh
```

Install the command line developer tools if asked, type your computer's password if asked, then plug the FM-1 in and
switch it on when the script says it's waiting. It checks the chip, saves a backup of the FM-1's whole memory in
`fm1-rescue` in your home folder, and asks before it writes. Type **yes**; don't unplug anything until it says it's
restarting the FM-1, which then starts into its original firmware. The script downloads X0X's rescue tool, M-VAVE's
FM-1 firmware and JieLi's flash loader, each checked against known fingerprints; it never writes the bootloader. On
Windows, the community's [MvaveFM1Unbricker](https://github.com/Quixotic7/MvaveFM1Unbricker) does the same job (its
own guide; not part of DUNGEONQUEST). If the FM-1 never shows up at all, Felucca's
[FM-1-transporter](https://github.com/kurogedelic/FM-1-transporter) can still reach it.

---

## 14. Credits

DUNGEONQUEST is by Polo, made with Claude (Anthropic) as a coding partner. Source:
[github.com/teonocalt-cloud/fm1-DungeonQuest](https://github.com/teonocalt-cloud/fm1-DungeonQuest).

DUNGEONQUEST is free software under the GNU General Public License, version 3. If you share the firmware, you must
also share its source code. [LICENSING.md](../LICENSING.md) says where every part comes from.

- DUNGEONQUEST is a fork of [NACHTFAHRT](https://github.com/FartyPants/fm1-nachtfahrt) by FartyPants (Cranky Man):
  the arc, the filter motion, the sequences' engine, the Lead's calls and answers and its memory, the effects grid,
  PERFORM, the screen reader, the emulator. Its recordings of rain and of the water at Umeda are the Stereo Rain and
  Water atmospheres. NACHTFAHRT is a fork of [DUB-1](https://github.com/sbegueria/fm1-dub), a fork of
  [AMB-1](https://github.com/charlesvestal/fm1-amb) by Charles Vestal: the echo chain, the plate, the pieces system,
  the chord walk, the UI.
- The choirs (the Monks, the TapeChoir, the Lead's Voice) play singers measured from real voices, after the choirs of
  [GR!MM](https://github.com/teonocalt-cloud/grimm). Their wavetables are made from **VocalSet: A Singing Voice
  Dataset** by Julia Wilkins, Prem Seetharaman, Alison Wahl and Bryan Pardo (Northwestern University, 2018;
  [doi:10.5281/zenodo.1442513](https://doi.org/10.5281/zenodo.1442513)), under the Creative Commons Attribution 4.0
  licence (changed: single cycles measured from the recordings).
- The audio rendered a block ahead comes from [AISLING](https://github.com/stephencummins/fm1-aisling) by Stephen
  Cummins, whose medieval instruments on the FM-1 were a source of ideas.
- The plucked strings (Karplus-Strong) follow `pluck.c` in M-VAVE's [fm1_open](https://github.com/m-vave/fm1_open),
  an adaptation of DaisySP's String (Electrosmith, Emilie Gillet; MIT), written again for this engine.
- The reverb is Jon Dattorro's plate ("Effect Design, Part 1", JAES 1997), by way of
  [FoMni-1](https://github.com/charlesvestal/fm1-fomni).
- Shimmer's octave shifter follows OCT UP and its SHIMMER in **Felucca**'s performance layer by Leo Kuroshita,
  Hügelton Instruments (GPL-3.0), also in [Skiff](https://github.com/illuminus5/skiff).
- The granular cloud (Freeze) follows the design of CLOUD in [JIANT](https://github.com/juanjiant-bit/JIANT).
- The atmospheres' noise follows NOISE in [Skiff](https://github.com/illuminus5/skiff) (Leo Kuroshita, Hügelton
  Instruments; Paul Kellet's pink filter).
- Stereo Rain is stored in the SEA format, after SEA by Dani Biró
  ([Daninet/sea-codec](https://github.com/Daninet/sea-codec), MIT).
- The platform (hardware layer, USB, update loader, installer and storage) is from
  [Felucca](https://github.com/hugelton/Felucca) by Leo Kuroshita, Hügelton Instruments, by way of
  [X0X](https://github.com/charlesvestal/fm1-x0x), FoMni-1, AMB-1, DUB-1 and NACHTFAHRT.
- The idea of running FM-1 firmware in the browser comes from [Groove OS](https://www.groove-os.com/).
- The fonts are Alegreya SC (The Alegreya Project Authors), Pirata One (Rodrigo Fuenzalida, Nicolas Massi) and
  UnifrakturMaguntia (j. 'mach' wust), under the SIL Open Font License.

M-VAVE and FM-1 are trademarks of their owners. DUNGEONQUEST is not affiliated with M-VAVE, Hügelton Instruments, or
the authors of the works above.
