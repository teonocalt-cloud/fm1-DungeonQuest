# DUNGEONQUEST pour le M-VAVE FM-1

*[English version](README.md)*

![Les écrans de DUNGEONQUEST : l'écran de démarrage, Crypts et Tombs en train de jouer, la page du Drone, la grille d'effets, PERFORM, Drums & Tape](docs/img/dq/screens.png)

**[Essayez-le dans votre navigateur](https://teonocalt-cloud.github.io/fm1-DungeonQuest/)** : l'émulateur fait tourner le même code que le FM-1 (appuyez sur *Switch on*, puis PLAY ; la page est en anglais).

## Qu'est-ce que c'est ?

DUNGEONQUEST fait du M-VAVE FM-1 une machine générative de **dungeon synth**, dans l'esprit des cassettes du genre
dans les années 90 : orgues d'église et chœurs dans l'obscurité, harpes et luths pincés, lentes mélodies modales,
cloches, vent et gouttes d'eau, et le souffle d'une cassette usée par-dessus. Il propose **neuf aventures** (Crypts,
Vespers, Bivouac, Tavern, Necromancer, Winter, Throne, Tombs, Dungeon), chacune avec son mode, sa mesure et ses
instruments ; chacune joue sans fin, jamais tout à fait pareille.

Laissez-le tourner des heures, ou jouez avec : les touches blanches jouent la mélodie, toujours dans le mode de
l'aventure ; jouez quelques notes, faites une pause, et le Lead vous répond. Les touches noires déclenchent le
tonnerre, un tambour de guerre, un glas, le grand orgue, ou la musique entendue depuis une autre salle.

DUNGEONQUEST est un fork de [NACHTFAHRT](https://github.com/FartyPants/fm1-nachtfahrt), le firmware génératif Berlin
School de FartyPants pour le FM-1. Il garde le moteur de NACHTFAHRT (l'arc, les séquences, les questions-réponses du
Lead, le mouvement des filtres, les effets) et sa plateforme, et remplace sa musique : modes, mélodies, instruments,
ambiances, percussions, couleurs et écran sont ceux de DUNGEONQUEST.

**État :** en cours de développement, en pré-versions : le firmware se télécharge dans les
[Releases](https://github.com/teonocalt-cloud/fm1-DungeonQuest/releases) (une nouvelle version peut remettre les
sauvegardes à zéro). Il fonctionne sur le FM-1 et dans un [émulateur pour navigateur](https://teonocalt-cloud.github.io/fm1-DungeonQuest/) compilé à partir du même code.

## Les aventures

| # | Aventure | Mode, mesure, tempo | Drone · Séquence · Séquence 2 · Lead | Ambiance | Percussions |
|---|---|---|---|---|---|
| 1 | **Crypts** | do phrygien, 4/4, 60 | Orgue · Harpe · Cloche grave · Cor | Gouttes | rares, rituelles |
| 2 | **Vespers** | ré dorien, 4/4, 64 | Moines · Cloches · – · Voix en organum | Cloches | aucune |
| 3 | **Bivouac** | mi dorien, 3/4, 72 | Cordes · Harpe · – · Luth | Feu | rares, procession |
| 4 | **Tavern** | ré mixolydien, 6/8, 66 | Harmonium · Tympanon · Pizz · Cornemuse et vièle en dialogue | Feu | tambour sur cadre, dansé |
| 5 | **Necromancer** | fa phrygien dominant, 4/4, 62 | Chœur sur bande · Cloches · Cloche grave · Cloches graves | Spectres | rares, rituelles |
| 6 | **Winter** | la mineur, 4/4, 66 | Cordes · Harpe · – · Célesta | Vent | aucune |
| 7 | **Throne** | ré mineur, 3/4, 64 | Orgue · Virginal · Pédalier d'orgue · Cors en organum | Vent | rares, procession |
| 8 | **Tombs** | si phrygien dominant, 4/4, 90 | Chœur sur bande · Luth · Cloche grave · Chalemie | Grotte | rares, rituelles |
| 9 | **Dungeon** | mi mineur, 4/4, 70 | Cors · Harpe · Harpe grave · Harpe et flûte à l'unisson | Gouttes | rares, rituelles |

Chaque instrument peut être changé sur le FM-1 (ALGORITHM sur la page d'une couche), et chaque aventure garde vos
réglages une fois sauvegardés. Sur l'appareil, les noms restent en anglais (Organ, Harp, Monks, TapeChoir…).

## Ce qu'il joue

- un **Drone** : un accord à l'orgue (le plein-jeu d'une église), aux cordes, aux cors, à l'harmonium, ou par l'un
  de deux chœurs de vrais chanteurs, les Moines (des hommes) et le chœur sur bande (des hommes et une femme une
  octave au-dessus, sur une bande usée), avec une pédale dessous ; les accords cheminent dans le mode, quintes à vide
  au début, plus riches (sus4, add9, septièmes) à mesure que l'aventure avance ;
- une **Séquence** et une **Séquence 2** : des figures pincées et frappées qui portent le rythme (harpe, luth,
  virginal, tympanon, cloches, célesta ; harpe grave, pizz, cloche grave, sub, pédalier d'orgue) : arpèges en arche,
  bourdons dansés, basses obstinées, quintes, pédales, une figure par mesure, une note qui tourne de temps en temps ;
- un **Lead** : une mélodie modale en questions et réponses, avec des rythmes médiévaux, des cadences sur la
  finale, une sensible relevée, de temps en temps une cadence de Landini ou un trille ; des voix tenues (flûte,
  flûte à bec, chalemie, vièle, cor, voix, cornemuse) ou pincées et frappées (luth, harpe, virginal, cloches,
  célesta), seules ou avec une seconde voix (organum, octave, unisson ou dialogue). Jouez-le sur les touches
  blanches : trois notes ou plus suivies d'une pause deviennent son thème ;
- une **Ambiance** : vent, cloches, spectres, air, grotte, gouttes, grêle, pluie stéréo, eau ou feu ;
- des **percussions** : timbales, toms, tambours sur cadre, grosse caisse, caisse claire, gong : coups rituels,
  processions, une danse ;
- **Tape** : une cassette usée des années 90 sur le mixage, pleurage, saturation et souffle, du son propre à la copie
  de copie ;
- un **arc** sans fin : Emerge (les couches entrent), Flow, Solo (le Lead et les percussions au premier plan) et Bridge
  (les couches s'écartent puis se rejoignent), et la brillance de chaque couche qui erre à son propre rythme.

## En bref

| | |
|---|---|
| Touches blanches | Jouent le Lead dans le mode de l'aventure (la touche qui sonne est allumée) |
| Touches noires | Onze effets, chacun tant qu'on le tient : Thunder (tonnerre), Roll (roulement), War drum (tambour de guerre), Call (le son de l'ambiance), Repeat, Shimmer, Freeze, Octave, Tutti (le grand orgue), Distant (depuis une autre salle), Organum (les séquences doublées à la quinte) |
| PLAY · REC · EDIT | Lecture / repos · un appui : maintien, tenu : la grille d'effets (16 effets sur les touches blanches) · un appui : la page des accords, tenu : l'accord suivant |
| SEL | PERFORM : les boutons Filter, Wet, Energy, Sweep ; blanches 1–5 coupent le Drone, la Séquence, le Lead, la Séquence 2, l'Ambiance, noires 1–5 les mettent en solo ; blanche 12 et noire 9 pour les percussions ; blanche 6 tenue : les niveaux ; la touche du haut : le Lead oublie ses idées. Tenu : Lock |
| HOME | La page DungeonQuest (Filter, Evolve, Motion, Drift) ; encore : la page Key (Tempo, Root, Mode, Transpose) |
| ENV | Le Drone (Pedal, Room, Swell, Attack) ; encore : son timbre ; encore : sa page Move |
| ARP | La Séquence (Density, Octave, Length, Grid) ; encore : son timbre ; encore : ses répétitions ; encore : sa page Move |
| LFO | Le Lead (Phrases, Drive, Glide, Vibrato ; son octave sur OCT− / OCT+) ; encore : son timbre ; encore : sa page Move |
| SEQ | La Séquence 2 (Chance, Octave, Length, Level) ; encore : son timbre ; encore : la page Pattern ; encore : sa page Move |
| SAVE | L'Ambiance ; encore : son timbre ; encore : sa page Move ; encore : Drums & Tape |
| FX | Space (Echo, Echo time, Feedback, Reverb) ; encore : Blur, Tone, Width, Size |
| GLO | Setup (Tune, MIDI out, Lights, Save) ; encore : l'Arc (Lead in, Bridge, Arc, Memory). Tenu : sauvegarde les neuf aventures ; tenu plus longtemps : l'aventure revient à sa recette |
| ALGORITHM · PRESETS · SELECT | L'instrument d'une couche · l'aventure · le niveau d'une couche |

Le [manuel](docs/MANUAL.fr.md) détaille le reste : chaque page, réglage et touche, l'arc, les aventures, le MIDI,
la sauvegarde et le dépannage (en anglais : [docs/MANUAL.md](docs/MANUAL.md)).

## Installation

DUNGEONQUEST s'installe comme tout firmware du FM-1. Téléchargez le dernier `.fwsc` sur la page [Releases](https://github.com/teonocalt-cloud/fm1-DungeonQuest/releases)
(ou compilez vous-même `build/amb.fwsc`, voir plus bas), puis écrivez-le dans le FM-1 avec l'outil de M-VAVE
(M-Flasher) ou en USB avec `python3 tools/fm1_install.py dungeonquest-X.Y.Z.fwsc`. Pour
revenir au firmware d'usine, flashez celui de M-VAVE ; [BUILDING.md](BUILDING.md) explique aussi comment récupérer
un FM-1 qui ne démarre plus. Une nouvelle version peut effacer vos sauvegardes quand ses aventures changent.

## Compiler et tester

La chaîne de compilation est celle de NACHTFAHRT (voir [BUILDING.md](BUILDING.md) et [EMULATOR.md](EMULATOR.md),
en anglais) ; compilez les programmes hôtes avec clang (`CC=clang`) :

```
CC=clang tests/run_tests.sh   # le moteur, l'application dans un simulateur, les scénarios
web/emu/build.sh              # l'émulateur pour navigateur : build/emu (le servir, ouvrir index.html)
./build.sh                    # build/amb.fwsc, pour le FM-1
```

`build/host/amb_host SCRIPT DOSSIER` fait tourner toute l'application sur un ordinateur d'après un script
(`tests/scenarios/*.amb`), et en tire le son et des captures d'écran.

## Crédits

DUNGEONQUEST est de Polo, réalisé avec Claude (Anthropic) comme partenaire de code. Il repose sur le travail de
nombreuses autres personnes :

- **[NACHTFAHRT](https://github.com/FartyPants/fm1-nachtfahrt)** de FartyPants (Cranky Man) : le moteur dont
  DUNGEONQUEST est issu (l'arc, les séquences, les questions-réponses du Lead et sa mémoire, le mouvement des
  filtres, la grille d'effets, PERFORM, le lecteur d'écran, l'émulateur) ; ses propres enregistrements de pluie et
  de l'eau d'Umeda sont les ambiances Stereo Rain et Water. NACHTFAHRT est un fork de
  [DUB-1](https://github.com/sbegueria/fm1-dub), lui-même fork d'[AMB-1](https://github.com/charlesvestal/fm1-amb) de
  Charles Vestal : la chaîne d'écho, le système de morceaux, la marche des accords, l'interface.
- **[Felucca](https://github.com/hugelton/Felucca)** de Leo Kuroshita (Hügelton Instruments) : la plateforme (couche
  matérielle, USB, chargeur de mise à jour, stockage, installateur), via [X0X](https://github.com/charlesvestal/fm1-x0x)
  et [FoMni-1](https://github.com/charlesvestal/fm1-fomni) ; le décaleur d'octave du Shimmer d'après OCT UP de
  Felucca ; le bruit des ambiances d'après NOISE de [Skiff](https://github.com/illuminus5/skiff) (le filtre rose de
  Paul Kellet) ; des correctifs de flash et de mise à jour de [felucca-bsp](https://github.com/hugelton/felucca-bsp)
  et [fm1-gm](https://github.com/jartificer/fm1-gm).
- **[GR!MM](https://github.com/teonocalt-cloud/grimm)** : les chœurs, des chanteurs mesurés sur de vraies voix
  (Gregorian, Nuns et Cathedral), pour les Moines, le chœur sur bande et la voix du Lead.
- **[VocalSet: A Singing Voice Dataset](https://doi.org/10.5281/zenodo.1442513)** de Julia Wilkins, Prem
  Seetharaman, Alison Wahl et Bryan Pardo (Northwestern University, 2018), CC BY 4.0 : les enregistrements dont sont
  tirées les tables d'onde des chœurs (modifiés : des cycles uniques mesurés sur eux ; voir
  [LICENSING.md](LICENSING.md)).
- **[AISLING](https://github.com/stephencummins/fm1-aisling)** de Stephen Cummins : le rendu audio un bloc à l'avance ;
  ses instruments médiévaux sur le FM-1 ont été une source d'idées.
- La réverbération à plaque est celle de Jon Dattorro (« Effect Design, Part 1 », JAES 1997), comme dans FoMni-1 ;
  les cordes pincées suivent `pluck.c` de [fm1_open](https://github.com/m-vave/fm1_open) de M-VAVE (d'après le String
  de DaisySP, Electrosmith et Emilie Gillet ; MIT) ; le nuage granulaire de Freeze suit CLOUD de
  [JIANT](https://github.com/juanjiant-bit/JIANT) ; Stereo Rain est décodée avec [SEA](https://github.com/Daninet/sea-codec)
  (Dani Biro).
- Polices (SIL OFL 1.1) : Alegreya SC (The Alegreya Project Authors), Pirata One (Rodrigo Fuenzalida, Nicolas
  Massi), UnifrakturMaguntia (j. 'mach' wust).
- Le lecteur d'écran parle le protocole du [FM-1 Screen Reader](https://charlesvestal.github.io/fm1-reader/) ; l'idée
  de faire tourner un firmware du FM-1 dans le navigateur vient de [Groove OS](https://www.groove-os.com/).

GPL-3.0-only, voir [LICENSE](LICENSE) et [LICENSING.md](LICENSING.md) (en anglais) pour l'origine de chaque partie.
Les tables d'onde des chœurs sont sous CC BY 4.0.

M-VAVE et FM-1 sont des marques de leurs propriétaires. DUNGEONQUEST n'est affilié ni à M-VAVE, ni à Hügelton
Instruments, ni aux auteurs des travaux cités.
