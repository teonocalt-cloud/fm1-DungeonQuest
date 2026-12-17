# DUNGEONQUEST

*[English version](MANUAL.md)*

DUNGEONQUEST fait du M-VAVE FM-1 une machine générative de **dungeon synth**, dans l'esprit des cassettes des années
90 : orgues d'église et chœurs dans l'obscurité, harpes et luths pincés, lentes mélodies modales, cloches, vent et
gouttes d'eau, et le souffle d'une cassette usée par-dessus. Il propose neuf **aventures**, chacune avec son mode, sa
mesure et ses instruments ; chacune joue sans fin, jamais tout à fait pareille.

Un drone tient un accord dans le mode ; deux figures pincées ou frappées portent le rythme par-dessus ; une mélodie,
le Lead, chante en questions et réponses ; une ambiance (feu, vent, spectres, grotte) et les percussions passent
derrière. Chaque aventure s'ouvre sur le drone, s'écoule, laisse son tour au Lead, traverse un pont, et continue.
Écoutez, et jouez : laissez-la tourner des heures, ou joignez-vous à elle. Jouez une mélodie sur les touches blanches
et le Lead y répond, en fait son thème et en tire de nouvelles idées ; tenez une touche noire pour le tonnerre, un
tambour de guerre, le grand orgue ou la musique entendue depuis une autre salle.

Source : [github.com/teonocalt-cloud/fm1-DungeonQuest](https://github.com/teonocalt-cloud/fm1-DungeonQuest).
DUNGEONQUEST est un fork de [NACHTFAHRT](https://github.com/FartyPants/fm1-nachtfahrt), le firmware Berlin School de
FartyPants pour le FM-1, lui-même fork de DUB-1 et d'AMB-1 : il garde leur moteur et leur plateforme, et remplace leur
musique.

**État : en cours de développement**, pas encore de version publiée. Il fonctionne sur le FM-1 (installé depuis une
compilation) et dans l'émulateur pour navigateur, à partir du même code.

Sur l'appareil, tout est en anglais : les noms des pages, des réglages, des instruments et des messages sont donnés
ici tels qu'ils s'affichent, avec leur sens en français quand c'est utile.

![DUNGEONQUEST joue Crypts : l'aventure et son mode en haut, Flow à gauche au-dessus de six vumètres, l'accord C5 dans la rosace au milieu, le crâne sous ECHO à droite, deux rangées de losanges dessous, les quatre boutons de la page DungeonQuest en bas](img/dq/main_crypts.png "Crypts en train de jouer")

---

## Sommaire

1. Installation
2. Prise en main
3. Commandes
4. L'écran
5. Les couches
6. L'arc et le mouvement des filtres
7. Les aventures
8. Les pages
9. La grille d'effets et les touches noires
10. PERFORM
11. MIDI
12. Sauvegarde
13. Dépannage
14. Crédits

---

## 1. Installation

**Essayez-le d'abord dans l'émulateur.** C'est le même code que celui du FM-1, avec le son, dans un navigateur.
Compilez-le avec `web/emu/build.sh`, servez `build/emu` (par exemple `python3 -m http.server --directory build/emu`)
et ouvrez la page. [EMULATOR.md](../EMULATOR.md) (en anglais) donne les détails.

**Sur le FM-1 :** `./build.sh` produit `build/amb.fwsc` ([BUILDING.md](../BUILDING.md) décrit la chaîne de
compilation). Écrivez-le dans le FM-1 avec l'outil de M-VAVE (M-Flasher), ou en USB avec

```
python3 tools/fm1_install.py build/amb.fwsc
```

(Python 3 avec `pip3 install mido python-rtmidi`, le FM-1 branché par un câble USB de données et allumé.) Ne le
débranchez pas pendant l'écriture ; à la fin, le FM-1 redémarre sur DUNGEONQUEST. L'outil de mise à jour de M-VAVE
remet le firmware d'origine.

Une nouvelle version peut repartir des neuf recettes, en oubliant ce que vous aviez sauvegardé, quand les aventures
elles-mêmes changent.

> Installer un autre firmware se fait à vos risques. Si le FM-1 ne démarre plus, voir
> [Récupérer un FM-1 qui ne démarre plus](#récupérer-un-fm-1-qui-ne-démarre-plus).

---

## 2. Prise en main

![L'écran de démarrage : une épée dans un cadre, DungeonQuest en fraktur rouge, An Endless Quest by Polo](img/dq/launch.png "L'écran de démarrage")

Au démarrage du FM-1, l'écran de démarrage reste environ trois secondes, puis l'écran principal apparaît, **au
repos** : DUNGEONQUEST attend que vous appuyiez sur PLAY. Quelques minutes avec lui :

1. **Écoutez.** Appuyez sur **PLAY**. La première aventure, Crypts (do phrygien, 60), s'ouvre sur son orgue, avec de
   l'eau qui goutte dans le noir ; la harpe entre, puis le cor chante. MASTER règle le volume.
2. **Essayez une autre aventure.** Tournez PRESETS. Chacune des neuf a son mode, sa mesure, son tempo, ses
   instruments, son ambiance et ses percussions : Vespers chante, Tavern danse en 6/8, Tombs est une lente procession
   sous un chœur sur bande.
3. **Jouez le Lead.** Appuyez sur une touche blanche : le Lead joue ce degré du mode, à partir de la tonique, et sa
   touche s'allume tant qu'il sonne. Jouez trois notes ou plus et faites une pause : le Lead en fait son thème, vous
   répond un temps ou deux plus tard dans votre rythme, et ramène vos notes plus tard.
4. **Tenez une touche noire.** Les touches noires restent allumées : chacune joue un effet tant qu'on la tient. La
   première est **Thunder** (le tonnerre) ; la neuvième, **Tutti**, tire le grand orgue (voir
   [Les touches noires](#les-touches-noires)). Tant qu'un effet est tenu, les yeux du crâne rougeoient.
5. **Façonnez le rythme.** Appuyez sur ARP : la page de la Séquence. KNOB 1 (Density) l'éclaircit ou la remplit ;
   KNOB 3 (Length) la raccourcit ou l'allonge. ARP encore pour son timbre (Cutoff, Decay), encore pour ses
   **répétitions** (chaque note rejouée par l'écho), et une fois de plus pour sa page **Move**.
6. **Retenez l'écho.** Un appui sur REC : l'écho cesse d'écouter et répète ce qu'il contient pendant que la musique
   continue, sèche, par-dessus. Un nouvel appui le relâche. REC tenu : la grille d'effets, seize effets sur les
   touches blanches.
7. **Jouez en direct.** Un appui sur SEL : les touches blanches 1 à 5 coupent les cinq couches, les noires 1 à 5 les
   mettent en solo, la blanche 12 coupe les percussions, et les blanches 7 à 11, tenues, balaient, ouvrent ou ferment
   le filtre, retirent les deux séquences ou poussent l'écho.
8. **Changez le son.** Sur la page d'une couche, tournez **ALGORITHM** : un autre instrument (l'orgue du Drone
   devient Strings, Horns, Monks…). **SELECT** règle le niveau de la couche. Appuyez quatre fois sur SAVE : **Drums &
   Tape**, le niveau des percussions et l'usure de la cassette.
9. **Reposez-vous.** Appuyez sur PLAY : la musique s'arrête et l'écho et la réverbération s'éteignent. PLAY de nouveau
   et l'aventure repart du début.

Ce que vous changez est gardé avec l'aventure. DUNGEONQUEST le sauvegarde de lui-même au repos ; ou tenez GLO une
demi-seconde.

---

## 3. Commandes

| Commande | Ce qu'elle fait |
|---|---|
| MASTER | Le volume |
| SELECT | Sur les pages d'une couche (le Drone, la Séquence, le Lead, la Séquence 2, l'Ambiance, et les pages suivantes de chacune), le niveau de la couche, 1 par cran : un anneau au milieu de l'écran le montre, et l'en-tête l'annonce (« SEQ 64 »). Sur la page DungeonQuest, il règle **Energy**, celle de PERFORM, pour jouer des touches et pousser l'énergie en même temps. Ailleurs, rien |
| PRESETS | L'aventure (neuf) |
| ALGORITHM | Sur la page d'une couche, son instrument (sur les pages de l'Ambiance, son caractère). Sur la page Chords, la façon dont les accords cheminent (Home, Wander, Free, Modal) |
| OCT− / OCT+ | Sur les pages de la Séquence, du Lead et de la Séquence 2, l'octave de la couche, un cran par appui (la Séquence de −2 à 2, le Lead et la Séquence 2 de −2 à 1). OCT+ est allumé tant que l'octave est au-dessus de celle du chargement de l'aventure, OCT− tant qu'elle est en dessous. Sur les autres pages, rien. Les deux tenus 5 s : le mode de mise à jour |
| KNOB 1–4 | Les quatre valeurs en bas de la page. Le filet au-dessus dit ce que fait celle qu'on tourne |
| Touches blanches | Jouent le Lead dans le mode de l'aventure : la première est la tonique, la suivante le deuxième degré, et ainsi de suite. Tant que le Lead joue une note, sa touche est allumée. Trois notes ou plus suivies d'une pause deviennent le thème du Lead (voir [Les couches](#5-les-couches)). Sur la page Pattern, elles écrivent les pas ; en PERFORM, elles coupent, jouent des gestes, et celle du haut fait oublier le Lead ; avec REC tenu, ce sont les effets |
| Touches noires | Onze effets, chacun tant que la touche est tenue : Thunder, Roll, War drum, Call, Repeat, Shimmer, Freeze, Octave, Tutti, Distant, Organum (voir [Les touches noires](#les-touches-noires)). Elles restent allumées ; une touche s'éteint tant que son effet est tenu. En PERFORM, les solos ; sur la page Pattern, les accents |
| PLAY | Lecture / repos |
| REC | Un appui : maintien (l'écho et le nuage répètent ce qu'ils contiennent). Tenu : la grille d'effets |
| EDIT | Un appui : la page Chords. Tenu : l'accord suivant, à la mesure suivante. Tenu plus longtemps (1,5 s) : de nouveaux accords |
| SEL | Un appui : PERFORM. Tenu : **Lock** (les séquences cessent de varier, chaque passage comme le précédent, jusqu'à ce que SEL soit tenu de nouveau ; non sauvegardé) |
| HOME | La page DungeonQuest ; encore, la page Key |
| ENV | Le Drone ; encore, sa page de timbre ; encore, sa page Move |
| ARP | La Séquence ; encore, sa page de timbre ; encore, ses répétitions ; encore, sa page Move |
| LFO | Le Lead ; encore, sa page de timbre ; encore, sa page Move |
| SEQ | La Séquence 2 ; encore, sa page de timbre ; encore, la page Pattern ; encore, sa page Move |
| SAVE | L'Ambiance ; encore, sa page de timbre ; encore, sa page Move ; encore, Drums & Tape |
| FX | La page Space ; encore, la page Echo |
| GLO | La page Setup ; encore, la page Arc. Tenu une demi-seconde : sauvegarde. Tenu plus longtemps (1,5 s) : l'aventure revient à sa recette |

**Coups de pouce.** Tenez le bouton d'une couche (ENV, ARP, LFO, SEQ) une demi-seconde : son timbre fait un petit pas
ailleurs (son filtre, son enveloppe, sa couleur ou son vibrato, jamais ses envois ni son octave). Tenez-le 1,5 s : une
secousse, un nouvel instrument et de plus grands pas. HOME tenu longtemps secoue toutes les couches à la fois. Chaque
pas est ramené vers la recette de l'aventure, si bien que les coups de pouce explorent autour de son son au lieu de
s'en éloigner. Avec Evolve au-dessus de 40, DUNGEONQUEST donne de lui-même un coup de pouce à une couche de temps en
temps.

Un appui long dit ce qu'il a fait sur une carte au milieu de l'écran.

---

## 4. L'écran

L'écran est une page de grimoire : un noir chaud, des lettres couleur d'os, une rubrique vermillon, et chaque couche
dans son pigment : le Drone ocre, la Séquence vert-de-gris, le Lead vermillon, la Séquence 2 azurite, l'Ambiance
pierre, les percussions rouille. Un peu de poussière immobile s'y dépose.

- **En haut :** le nom de l'aventure sur un bandeau vermillon, sa tonique et son mode en petites capitales ; à droite,
  le tempo (EXT sous horloge MIDI) avec une croix pattée qui bat avec lui (un triangle de lecture au repos), et un
  point tant qu'il reste des changements non sauvegardés. Les messages prennent sa place un instant.
- **En haut à gauche :** la section de l'arc (Emerge, Flow, Solo, Bridge), suivie de **hold** et **lock** quand ils
  sont actifs, et dessous les huit mesures de la phrase en petits losanges.
- **En haut à droite :** le nom de la page, en lettres gothiques rouges.
- **À gauche :** six **vumètres**, un par couche dans son pigment : le Drone, la Séquence, le Lead, la Séquence 2,
  l'Ambiance, les percussions. Chacun monte avec ce que joue sa couche. Sur les cinq premiers, un trait montre où le
  filtre de la couche s'est déplacé : au-dessus du milieu, plus brillant ; en dessous, plus sombre ; six pixels par
  octave.
- **Au milieu : la rosace.** L'accord que joue le Drone, son nom au centre (C5 est une quinte à vide ; les accords
  s'enrichissent à mesure que l'aventure avance). Autour, une rosace de douze losanges : chaque note de la Séquence en
  allume un sur le cercle intérieur (vert-de-gris), chaque note de la Séquence 2 un sur le cercle extérieur (azurite),
  à tour de rôle, dans le sens des aiguilles d'une montre depuis le haut ; les répétitions de l'écho sont plus pâles.
  **Hold** les passe en pourpre. Un nouvel accord arrive brillant un instant.
- **La couronne :** autour de la rosace, un anneau de losanges ocre montre où en est l'accord : il grandit dans le
  sens des aiguilles d'une montre depuis midi, mesure après mesure, et se remplit au changement d'accord. Dans la
  dernière mesure de l'accord il brille davantage, pour qu'on puisse jouer une phrase jusqu'au changement. Avec Drift
  sur Hold (l'accord ne change jamais), il n'y a pas de couronne.
- **À droite :** le niveau de l'écho (ECHO), et dessous **le crâne** : ses yeux rougeoient tant qu'un effet est tenu
  (la grille, une touche noire, un geste de PERFORM), puis s'éteignent en une seconde.
- **Un anneau au milieu :** quand on tourne SELECT sur la page d'une couche, son niveau en gros bouton dans son
  pigment, le nombre dedans et le nom de la couche dessous (gris et MUTED si elle est coupée) ; il s'efface un instant
  après.
- **Dessous :** deux **rangées**, la Séquence et la Séquence 2, chacune aussi longue que sa séquence : un losange par
  pas joué, un point pour un silence, et un curseur sur le pas en cours. Sur la page d'une couche, l'autre rangée est
  grisée.
- **En bas :** l'instrument de la couche, puis les quatre boutons de la page et leurs valeurs, sous un filet orné d'un
  losange. Quand on tourne un bouton, le filet dit ce qu'il fait.

![La touche Tutti tenue : les yeux du crâne rougeoient](img/dq/tutti.png "Un effet tenu : les yeux du crâne")

**Le mouvement des filtres, montré.** Sur la page de *timbre* d'une couche (celle qui a son bouton de brillance), un
petit point se place sur l'anneau de ce bouton là où le filtre se trouve réellement : l'aiguille du bouton reste là où
vous l'avez mise. Sous les rangées, l'écran dit de combien il s'est déplacé : « MOVING DARKER, -1.5 OCT » (en train de
s'assombrir), ou « DARKER, -0.8 OCT » une fois arrivé (rien tant qu'il reste à moins d'un dixième d'octave du bouton).
Le lecteur d'écran le dit aussi.

![La page de timbre de la Séquence : Cutoff, Decay, Reverb et Echo, avec DARKER, -0.8 OCT sous les rangées](img/dq/seqsound.png "Une page de timbre : où est le filtre")

---

## 5. Les couches

**La Séquence** (ARP ; canal MIDI 2) porte le rythme. Elle joue des **figures**, une par mesure, dans le mode : un
arpège en arche, un bourdon dansé, une basse obstinée (les mêmes pas, par degrés, à chaque mesure), des quintes, une
pédale, un arpège grave ; chaque aventure a la sienne. Le premier pas de chaque mesure est accentué. De temps en temps
(Evolve, Motion), une note de la figure se tourne vers sa voisine ; la figure ne change jamais de longueur. Elle suit
l'accord du Drone (Transpose, sur la page Key). En 4/4, une mesure fait huit croches ; en 3/4 et 6/8, six.

Elle les joue sur un instrument pincé ou frappé : **Harp** (harpe), **Lute** (luth : un chœur de deux cordes
légèrement désaccordées), **Virginal** (un petit clavecin : un plectre, et un étouffoir à la fin de la note),
**Dulcimer** (tympanon : cordes frappées), **Bells** et **Celesta** (cloches et lames frappées, leurs partiels accordés
comme les vrais). Les cordes sont des modèles physiques (un pincement qui tourne dans une ligne à retard, comme sur une
corde), les cloches des ensembles de résonateurs. **Cutoff** règle la brillance, **Decay** la durée de résonance, du
tiers au triple de celle de l'instrument.

**Density** décide combien de notes de la figure sonnent, les moins importantes disparaissant les premières. Elle
dérive aussi d'elle-même, lentement, au fil de la musique, jusqu'à 85 % du chemin de part et d'autre de la valeur du
bouton ; **Motion** (page DungeonQuest) en règle l'ampleur. Sur la page de la Séquence, le bouton Density montre où elle
en est par un second arc à l'intérieur de son anneau, avec « MOVING DENSER, +N » ou « MOVING SPARSER, -N » sous les
rangées.

Son jeu suit l'arc : en Emerge, les temps seulement ; en Solo, plus dense, avec des notes de passage ; dans un Bridge,
la Séquence se réduit à la fondamentale de l'accord une octave plus bas, sur le temps fort.

![La page de la Séquence : Density, Octave, Length, Grid](img/dq/sequence.png "La page de la Séquence")

**Les répétitions** (ARP, troisième page) : chaque note rejouée à l'un des temps de l'écho (**Repeat A** ; à 100, aussi
fort que la note), et une deuxième fois (**Repeat B**) dans les silences seulement. Ce sont de vraies notes, qui passent
par le filtre et l'écho comme les autres. Les aventures les placent sur le temps.

**La Séquence 2** (SEQ ; canal 4) est une seconde ligne, plus grave : **Low Harp** (harpe grave), **Pizz** (cordes
pincées), **Low Bell** (cloche grave), **Sub** (une sinusoïde et son octave inférieure) ou **Organ Ped** (le pédalier
de l'orgue). Sa propre figure (souvent des quintes ou une pédale), sa propre longueur, pour que les deux lignes
s'écartent puis se rejoignent. **Chance** l'éclaircit au hasard. Avec **Motion**, à un changement de section, la
Séquence 2 peut monter ou descendre d'une octave par rapport à son bouton Octave, et revenir au changement suivant. Sa
page **Pattern** (SEQ une troisième fois) permet d'écrire les pas soi-même.

**Le Drone** (ENV ; canal 1) tient l'accord, avec la tonique une octave dessous (la **pédale**, Pedal). Ses
instruments :

- **Organ :** le plein-jeu d'un orgue d'église (8', 4', 2 2/3', 2' et une fourniture) ;
- **Strings :** deux dents de scie par voix, qui dérivent l'une contre l'autre ;
- **Horns :** un corps de cuivres, chaud et grave ;
- **Harmonium :** des anches et un soufflet qui respire ;
- **TapeChoir :** un chœur de deux hommes et d'une femme une octave au-dessus, sur une bande usée (son pleurage) ;
- **Monks :** trois moines qui chantent.

Les deux chœurs sont de **vrais chanteurs** : des cycles uniques mesurés sur des enregistrements de vraies voix
(VocalSet, via GR!MM), chaque chanteur un peu désaccordé par rapport aux autres, qui dérive, avec son propre vibrato.
**Colour** choisit leur voyelle, de « ou » à « i » ; pour les autres instruments, c'est plus sombre ou plus brillant.
Chaque instrument passe par un effet d'ensemble, si bien que l'accord est large.

**Room** recule le drone dans la salle : moins de son direct, plus de réverbération. **Swell** est la boîte expressive
de l'orgue : le drone respire, plus fort et un peu plus brillant quand la boîte s'ouvre, environ toutes les onze
secondes (à 100, jusqu'à ±4 dB). L'accord chemine de degré en degré toutes les **Drift** mesures (page DungeonQuest),
ou suit les huit emplacements de la page Chords. La marche qu'utilisent les aventures, **Modal**, avance comme les modes
(en éolien, VI vers VII ; en mixolydien, ♭VII vers IV), jamais sur un accord diminué ou augmenté, et colore chaque
accord selon l'arc : quintes à vide et triades ouvertes en Emerge, sus4 et add9 en Flow, septièmes et neuvièmes en Solo
et dans le Bridge.

![La page du Drone : Pedal, Room, Swell, Attack](img/dq/drone.png "La page du Drone")

**Le Lead** (LFO ; canal 3) est la mélodie. Ses instruments :

- tenus : **Flute** (flûte), **Recorder** (flûte à bec), **Shawm** (chalemie, une anche double), **Fiddle** (vièle,
  une corde frottée), **Horn** (cor), **Voice** (quatre femmes qui chantent, de vraies chanteuses comme les chœurs) et
  **Pipes** (cornemuse, avec son bourdon sur la tonique) ;
- pincés et frappés : **Lute**, **Harp**, **Virginal**, **Bells** et **Celesta** : chaque note continue de résonner,
  les précédentes sonnant encore dessous.

Il joue par paires de phrases, de deux à quatre mesures, sur des rythmes médiévaux (chantés, lents ou dansés, selon le
tempo) : une question qui finit ouverte, sur la teneur du mode, puis sa réponse, qui finit close sur la finale. À une
fin close, il peut relever la sensible, finir sur une cadence de Landini (la septième, la sixte, puis l'octave) ou
faire un trille sur la note d'avant. Il avance surtout par degrés conjoints, ne saute jamais de triton et tient dans
une octave environ. Dans Tavern, il peut jouer une **estampie** : chaque phrase deux fois, ouverte la première, close
la seconde.

Il se souvient de ses motifs : il en joue un pendant quelques paires, puis le garde, le varie un peu ou en trouve un
nouveau. **Memory** (page Arc) règle combien il en garde. Sa première idée est le thème de l'aventure, et le thème
revient au début du Solo, au début d'un Bridge, et quand on ne l'a pas entendu depuis un moment. Entre deux paires, il
respire pendant quelques mesures (**Phrases** : à quelle fréquence il joue). Son vibrato arrive tard. Il peut commencer
**Lead in** mesures après le début de l'aventure (page Arc), et joue dès l'Emerge, pleinement en Flow et en Solo.

Certaines aventures lui donnent une **seconde voix** : en **organum** (une quinte dessous, dans le mode : Vespers,
Throne), à l'**unisson** (Dungeon : une harpe et une flûte) ou en **dialogue** (Tavern : la cornemuse appelle, la vièle
répond). La seconde voix est à gauche, la première à droite. Elle fait partie de la recette de l'aventure.

![La page du Lead : Phrases, Drive, Glide, Vibrato](img/dq/lead.png "La page du Lead")

Les touches blanches jouent aussi le Lead, et **écrivent son thème**. Jouez trois notes ou plus (les quatre dernières
mesures de ce que vous jouez sont gardées, seize notes et silences au plus) et faites une pause de deux temps. Ce que
vous avez joué était la question, et le Lead y **répond** un temps ou deux plus tard : votre rythme, ses propres notes
mais proches des vôtres, en finissant sur l'accord. Il le fait dans n'importe quelle partie de l'aventure, même avant
**Lead in** (mais pas avec Lead in sur **Off**, page Arc : vos notes sont alors seulement jouées, et le Lead ne joue rien
d'autre). Dès lors, vos notes sont le thème de l'aventure : elles reviennent entières là où revient le thème, variées
peu à peu comme n'importe laquelle de ses idées. Une ou deux notes sont simplement jouées, rien n'est gardé ; les notes
jouées pendant que le Lead est coupé ne sont pas gardées non plus. Arrêter la musique, ou PANIC, oublie les notes en
cours de jeu. Une nouvelle aventure commence avec de nouvelles idées, tout comme **Forget** en PERFORM (la touche du
haut).

Après votre thème, les idées du Lead **en découlent** : la suivante part de lui (ses premières notes prolongées
autrement, ou reprises depuis une autre note de l'accord, ou son contour renversé), celles d'après s'en éloignent, et au
bout d'un moment ses idées redeviennent les siennes : environ 45 secondes à Memory 0, une minute et demie à 50, deux
minutes et demie à 100. Votre thème lui-même continue de revenir.

**L'Ambiance** (SAVE) est un fond sonore. Ses caractères (ALGORITHM) :

| Caractère | Ce que c'est |
|---|---|
| **None** | Rien |
| **Wind** | Des rafales de bruit doux dans une bande étroite qui erre, parfois en sifflant |
| **Bells** | Une cloche qui sonne au loin, de temps en temps |
| **Wraiths** | Les plaintes de spectres, une ou deux à la fois, qui montent puis retombent sous leur point de départ, sur un souffle grave |
| **Air** | De lentes respirations |
| **Cave** | Des gouttes dans un lieu creux, sur un sourd murmure |
| **Drops** | De l'eau qui goutte, chaque goutte un bref tintement à sa hauteur |
| **Hail** | Une grêle lourde sur une pluie étouffée |
| **Stereo Rain** | Un enregistrement de pluie, une pluie différente dans chaque oreille |
| **Water** | De l'eau qui coule, un bruit façonné d'après un enregistrement, qui ne se répète jamais |
| **Fire** | Un feu : son grondement, des crépitements en grappes, une bûche qui éclate de temps en temps, les flammes qui vacillent |

Ses boutons portent le nom de ce qu'ils font pour ce caractère (sur Fire : Crackle, Flicker, Hiss, Tone, Pops ; sur
Wraiths : Moans, Spread, Hiss, Tone, Ring) ; un bouton affiché « - » n'a pas d'effet pour lui. Width, Reverb et Echo
sont les mêmes pour tous.

**Les percussions** (canal 5 pour les timbales, 10 pour les autres) sont des timbales, des toms, des tambours sur
cadre, une grosse caisse, une caisse claire et un gong. Elles ne jouent rien en Emerge. Chaque aventure a sa quantité
(aucune, rare, modérée) et sa manière : un **rituel** (des coups aux tournants de l'arc, un gong à l'entrée du Solo),
une **procession**, une **danse** (un tambour sur cadre, Tavern). Leurs coups tombent aux entrées du Solo, aux retours
d'un Bridge et aux changements d'accord ; une batterie modérée joue un motif sous les accords, plus en Solo que dans un
Bridge, et un roulement de timbales peut clore un Bridge. Leur niveau est sur la page **Drums & Tape**.

**Tape** (sur la même page) place tout le mixage sur une cassette usée des années 90 : pleurage (la hauteur qui ondule
lentement) et scintillement, une douce saturation de bande qui arrondit les attaques, les aigus perdus, et un souffle
qui ne joue que pendant la musique. À 0, le son est propre ; à 100, une copie de copie. Chaque aventure a sa valeur, de
10 (Tavern) à 45 (Tombs).

![La page Drums & Tape : Level et Tape](img/dq/drums_tape.png "Drums & Tape")

---

## 6. L'arc et le mouvement des filtres

Une aventure n'est pas une boucle : elle traverse des sections, choisies en jouant. Mais elle ne finit jamais d'elle-même :
une fois ouverte, elle passe par Flow, Solo et Bridge sans fin, jusqu'à ce que vous l'arrêtiez ou changiez d'aventure.

### Le mouvement des filtres

Rien ne baisse dans votre dos. Une couche dont le niveau est monté et qui n'est pas coupée joue toujours à son niveau
(vos coupures, vos solos et le Drop de PERFORM sont les seules façons de faire taire une couche, et l'écran les montre).
Ce qui bouge, c'est la **brillance** de chaque couche : la Colour du Drone, le Cutoff de la Séquence et de la
Séquence 2, la Tone du Lead et la Colour de l'Ambiance. DUNGEONQUEST déplace le filtre de chacune d'un **écart en
octaves par rapport au bouton**, jamais vers une valeur à lui. Le bouton garde la valeur que vous lui avez donnée ;
tournez-le, et tout le mouvement se déplace avec lui aussitôt.

Chaque couche a une page **Move** : ENV (le Drone), LFO (le Lead) ou SAVE (l'Ambiance) appuyé trois fois ; ARP (la
Séquence) ou SEQ (la Séquence 2) quatre fois. Ses quatre boutons sont les mêmes pour toutes les couches :

| Bouton | Ce qu'il fait |
|---|---|
| **Width** | Jusqu'où le filtre peut aller, dans un sens ou dans l'autre : jusqu'à 2 octaves à 100 (le Lead : trois quarts d'octave). 0 : pas d'errance. Sur la page de la Séquence, c'est le bouton **Sweep** |
| **Time** | Combien de temps met un mouvement pour arriver, adouci : d'environ une mesure à 32 mesures (le Lead jamais moins de 4) |
| **Rate** | À quelle fréquence un nouveau mouvement part : 100, environ toutes les 2 mesures ; 50, environ toutes les 11 ; moins, plus rarement ; 0, jamais |
| **Intro** | 0 à 64 mesures. Au début de l'aventure, le filtre part fermé et s'ouvre sur ce nombre de mesures. 0 : ouvert dès le début |

![La page Move de la Séquence : Width, Time, Rate, Intro](img/dq/seqmove.png "Une page Move")

Chaque couche choisit ses mouvements au hasard, si bien que les couches s'écartent et se rejoignent. Une nouvelle cible
proche du réglage du bouton est un peu plus probable qu'une cible au bord, pour que la musique revienne au son que vous
avez réglé. L'horloge est celle des mesures du transport : le mouvement s'arrête quand la musique se repose, et suit une
horloge MIDI externe.

### Les sections

- **Emerge :** l'ouverture, quelques mesures : les couches entrent, la Séquence sur les temps seulement, sans
  percussions.
- **Flow :** les figures, les phrases du Lead.
- **Solo :** le Lead et les percussions au premier plan ; la Séquence plus dense.
- **Bridge :** le filtre de chaque couche fait un mouvement de plus, à lui, plus sombre ou plus brillant au hasard,
  jusqu'à la valeur de **Bridge** (page Arc), adouci à l'entrée et à la sortie ; la Séquence joue la fondamentale de
  l'accord, grave. Les couches s'écartent, puis se rejoignent à la fin.

Les sections durent de 16 à 64 mesures ; **Motion** (page DungeonQuest) les raccourcit, et à 0 l'aventure reste en Flow.

### Les actions maîtresses bougent d'elles-mêmes

Avec Motion, les boutons **Filter**, **Wet** et **Energy** de PERFORM bougent seuls, lentement, et leurs boutons le
montrent : Filter oscille doucement entre fermé et ouvert, Wet va et vient, Energy suit la longue montée de la Séquence
(le bouton Arc). Motion règle leur ampleur : à 0, aucun ne bouge. Tournez l'un des trois (ou SELECT sur la page
DungeonQuest, pour Energy) et votre valeur tient jusqu'au prochain changement de section ; le mouvement reprend alors à
partir de votre valeur, sans saut. Lock tient les trois là où ils sont. Une nouvelle aventure, ou PLAY depuis le début,
fait repartir le mouvement de son commencement.

### La page Arc

![La page Arc : Lead in, Bridge, Arc, Memory](img/dq/arc.png "La page Arc")

GLO deux fois. **Lead in** (0 à 64 mesures) : combien de temps après le début de l'aventure le Lead peut jouer. Au-delà
de 64, c'est **Off** : le Lead ne joue que ce que vous jouez sur les touches blanches ou en MIDI, avec sa voix.
**Bridge** (0 à 100) : jusqu'où le Bridge déplace les filtres. **Arc** (0 à 100) : la longueur de la lente montée de la
Séquence jusqu'à un sommet et retour (0 : aucune). **Memory** (0 à 100) : combien le Lead garde ses idées : à 100 il
s'accroche à un motif, à 0 il en change presque à chaque phrase.

---

## 7. Les aventures

| # | Aventure | Mode, mesure, tempo | Drone | Séquence · Séquence 2 | Lead | Ambiance | Percussions | Tape |
|---|---|---|---|---|---|---|---|---|
| 1 | **Crypts** | do phrygien, 4/4, 60 | Organ | Harp · Low Bell (niveau 0) | Horn | Drops | rares, rituel | 35 |
| 2 | **Vespers** | ré dorien, 4/4, 64 | Monks | Bells · – | Voice, une seconde Voice en organum | Bells | aucune | 25 |
| 3 | **Bivouac** | mi dorien, 3/4, 72 | Strings | Harp · – | Lute | Fire | rares, procession | 20 |
| 4 | **Tavern** | ré mixolydien, 6/8, 66 | Harmonium | Dulcimer · Pizz | Pipes et Fiddle en dialogue | Fire | modérées, danse | 10 |
| 5 | **Necromancer** | fa phrygien dominant, 4/4, 62 | TapeChoir | Bells · Low Bell (niveau 0) | Bells, graves | Wraiths | rares, rituel | 40 |
| 6 | **Winter** | la mineur, 4/4, 66 | Strings | Harp · – | Celesta | Wind | aucune | 25 |
| 7 | **Throne** | ré mineur, 3/4, 64 | Organ | Virginal · Organ Ped | Horn, un second Horn en organum | Wind | rares, procession | 20 |
| 8 | **Tombs** | si phrygien dominant, 4/4, 90 | TapeChoir | Lute · Low Bell | Shawm | Cave | rares, rituel | 45 |
| 9 | **Dungeon** | mi mineur, 4/4, 70 | Horns | Harp · Low Harp | Harp et Flute à l'unisson | Drops | rares, rituel | 30 |

En 6/8, le tempo est celui de la noire pointée. Une Séquence 2 au niveau 0 est là pour être amenée avec SELECT sur sa
page.

- **Crypts :** l'orgue dans le noir, une harpe, un cor qui appelle ; de l'eau qui goutte.
- **Vespers :** des moines, des cloches, et deux voix de femmes à la quinte, comme dans la plus ancienne polyphonie.
- **Bivouac :** un camp la nuit, en 3/4 : cordes, harpe et luth au coin du feu.
- **Tavern :** une danse en 6/8 près de l'âtre : harmonium, tympanon, pizzicati, la cornemuse et la vièle qui se
  répondent, un tambour sur cadre, les phrases du Lead en estampie.
- **Necromancer :** un chœur sur bande en phrygien dominant, des cloches graves, des spectres qui gémissent.
- **Winter :** des cordes et un célesta dans le vent ; sans percussions.
- **Throne :** une cour en 3/4 : orgue, virginal, le pédalier de l'orgue en quintes, deux cors en organum.
- **Tombs :** la procession la plus lente, sous un chœur sur bande : un luth, une cloche grave, une chalemie ; une
  grotte.
- **Dungeon :** des cors, deux harpes, une harpe et une flûte à l'unisson ; de l'eau qui goutte.

Tout ce que montre le tableau peut être changé et sauvegardé, aventure par aventure. Quelques éléments n'appartiennent
qu'à la recette et reviennent avec elle au chargement de l'aventure : la mesure, les figures, la quantité et la manière
des percussions, la seconde voix du Lead et l'estampie.

---

## 8. Les pages

Les pages de chaque couche suivent la même disposition : sa page principale a la quantité (K1), l'octave (K2) et deux
réglages à elle ; sa page de timbre a la brillance, l'enveloppe, Reverb et Echo (les envois de la couche) ; sa page
**Move** a Width, Time, Rate et Intro (voir [L'arc et le mouvement des filtres](#6-larc-et-le-mouvement-des-filtres)).

![La page DungeonQuest : Filter, Evolve, Motion, Drift](img/dq/home.png "La page DungeonQuest")

**HOME : DungeonQuest :** Filter (sur tout, Off au milieu : vers le bas il ferme, vers le haut il ouvre), Evolve (à
quelle fréquence une figure change une note), Motion (de combien, et à quelle vitesse les sections avancent ; 0 : Flow
pour toujours), Drift (mesures par accord : 2 à 64, ou Hold).

**HOME encore : Key :** Tempo (60 à 160), Root (la tonique), Mode (Major, Dorian, Phrygian, Lydian, Mixolydian,
Minor, pentatoniques majeure et mineure, Harmonic minor, Phrygian dominant), Transpose : comment les séquences suivent
l'accord. **Parallel** déplace toute la figure de l'intervalle de l'accord (elle peut sortir du mode), **Diatonic** la
déplace par degrés du mode (elle reste dans le mode) et **Bed** ne la déplace pas (l'accord change dessous).

**ENV : Drone :** Pedal (la tonique une octave dessous), Room, Swell, Attack (la lenteur avec laquelle l'accord
gonfle). **Son timbre :** Colour (plus sombre, ou plus brillant et plus large ; sur les chœurs, leur voyelle), Release
(la durée du fondu à un changement), Reverb, Echo. **Sa page Move :** Width, Time, Rate, Intro (sur les chœurs, ils
déplacent la voyelle).

**ARP : Séquence :** Density, Octave (−2 à 2), Length (3 à 16), Grid (croches ou doubles croches). **Son timbre :**
Cutoff, Decay, Reverb, Echo. **Repeats :** Repeat A, A time, Repeat B, B time (de la croche à la mesure, pointé ou non).
**Sa page Move** (un quatrième appui) : Width (c'est Sweep), Time, Rate, Intro.

![La page des répétitions : Repeat A, A time, Repeat B, B time](img/dq/repeats.png "La page des répétitions")

**LFO : Lead :** Phrases, Drive (la saturation : 0 propre, jusqu'à une fuzz à 100 ; son volume gardé, l'écho et la
réverbération la reçoivent saturée ; 0 dans toutes les recettes), Glide (la durée du glissé d'une note à l'autre),
Vibrato. Son octave (−2 à +1) est sur OCT− / OCT+. **Son timbre :**
Tone (sombre et doux, ou brillant ; sur la Voice, sa voyelle), Attack, Reverb, Echo. **Sa page Move :** Width, Time,
Rate, Intro (l'errance de la couleur reste douce).

**SEQ : Séquence 2 :** Chance, Octave, Length, Level. **Son timbre :** Cutoff, Decay, Reverb, Echo. **SEQ une troisième
fois : Pattern :** écrivez les séquences vous-même. KNOB 1 choisit une rangée : Steps (quels pas de la Séquence jouent),
Steps 2 (ceux de la Séquence 2), Octaves et Octaves 2 (quels pas sautent d'une octave), Skips (les pas sautés). Les
touches blanches sont ses seize pas, les touches noires les accentuent. KNOB 2 est l'accent (Accent), KNOB 3 la chance
de la rangée, KNOB 4 Play : **Auto** (généré) ou **Pattern** (tel qu'écrit). **SEQ une quatrième fois : sa page Move**.

![La page Pattern : les rangées Seq, Seq 2, Oct, Oct 2, Skip, et Lane, Accent, Chance, Play](img/dq/pattern.png "La page Pattern")

**SAVE : Ambiance :** quatre boutons nommés selon son caractère (dans l'ordre, les rôles de Density, Width, Drift et
Air), ALGORITHM son caractère. **Son timbre :** Colour et Ring (nommés selon son caractère eux aussi), Reverb, Echo.
**Sa page Move :** Width, Time, Rate, Intro. **SAVE une quatrième fois : Drums & Tape :** Level (les percussions), Tape.

![La page de l'Ambiance sur Drops : Drops, Width, Showers, Hiss](img/dq/atmos.png "La page de l'Ambiance")

**FX : Space :** Echo (la part de tout qui y va), Echo time (de la croche à la mesure), Feedback (combien de temps
durent les répétitions, en secondes), Reverb. L'écho est un écho à bande qui rebondit de gauche à droite. **FX encore :
Echo :** Blur (des répétitions nettes jusqu'à un lavis qui se dissout), Tone, Width, Size (la durée de la plaque).

![La page Space : Echo, Echo time, Feedback, Reverb](img/dq/space.png "La page Space")

**GLO : Setup :** Tune (±50 cents), MIDI out (On, Off), Lights (On, Keys, Off), Save. La charge audio s'affiche en haut à
droite (voir [Dépannage](#13-dépannage)). **GLO encore : Arc :** Lead in, Bridge, Arc, Memory.

**EDIT : Chords :** huit emplacements. En **Endless**, la marche les écrit et l'emplacement 1 joue ; à chaque
changement, ils montent d'un emplacement. Une touche écrit la fondamentale d'un emplacement, KNOB 2 sa nature (Empty
est un vide, Major, Minor, Sus2, Sus4, Dim, Aug), KNOB 3 son type (Triad, 6, 7, Maj7, 9, 11, Add9), KNOB 4 Play :
Endless ou **Loop** (les emplacements à tour de rôle, rien de nouveau). ALGORITHM choisit la marche : Home, Wander, Free,
ou **Modal** (celle des aventures, voir [Les couches](#5-les-couches)).

![La page Chords : huit emplacements, la marche Modal](img/dq/chords.png "La page Chords")

---

## 9. La grille d'effets et les touches noires

![La grille d'effets, REC tenu : quatre rangées de quatre](img/dq/grid.png "La grille d'effets")

Tenez REC : la grille remplit l'écran, quatre rangées de quatre, un effet par touche blanche. Un effet dure tant que sa
touche est tenue ; on peut en tenir plusieurs à la fois. Relâchez REC : les touches encore tenues gardent leur effet
jusqu'à ce qu'on les relâche.

| | | | | |
|---|---|---|---|---|
| **Echo** | **Repeat :** la Séquence jetée dans l'écho | **Time :** le temps de l'écho doublé | **Hall :** une grande salle de pierre, la queue de la plaque longue, la musique dedans | **Shimmer :** la plaque qui monte par octaves |
| **Tone** | **Low :** un passe-bas sur tout | **High :** un passe-haut sur tout | **Choir :** un chœur d'hommes qui enfle sur l'accord | **Toll :** une cloche grave qui sonne le glas tant qu'on tient |
| **Space** | **Reverb :** la musique sèche dans la plaque | **Storm :** le tonnerre au loin : un craquement, puis le grondement qui roule | **Freeze :** le nuage garde ce qu'il contient | **Wash :** tout dans l'écho et la plaque, le son sec baissé |
| **Moves** | **Octave :** la Séquence une octave plus haut | **Call :** le son propre de l'ambiance, tout de suite | **Drum :** le tambour de guerre, très grave, une longue résonance | **Roll :** les timbales qui roulent sur la tonique, en enflant, un coup final au relâchement |

**Shimmer :** tant qu'il est tenu, la queue de la plaque est transposée d'une octave et réinjectée dans la plaque : à
chaque tour elle monte d'une octave, s'assombrit en montant et s'éteint après environ deux octaves. Au relâchement, ce
qui est déjà dans la plaque s'éteint avec sa queue.

**Call** déclenche aussitôt l'événement propre de l'ambiance, puis de nouveau toutes les 2,5 secondes tant qu'on le
tient : une plainte (Wraiths), un coup de cloche (Bells), une goutte (Cave, Drops), le grondement du feu qui enfle quand
une bûche reprend (Fire), une rafale (Wind), une houle (les autres). Rien avec None, ou avec l'ambiance à 0 ou coupée.
**Drum** et **Roll** suivent le niveau et la coupure des percussions.

### Les touches noires

En jeu normal, les touches noires jouent aussi des effets, chacune **tant qu'on la tient** : une main joue le Lead sur
les touches blanches, l'autre les effets. De gauche à droite, les sons d'abord, puis les effets :

| Touche noire | Effet |
|---|---|
| 1 | **Thunder** (le Storm de la grille) |
| 2 | **Roll** (celui de la grille) |
| 3 | **War drum** (le Drum de la grille) |
| 4 | **Call** (celui de la grille) |
| 5 | **Repeat** (celui de la grille) |
| 6 | **Shimmer** (celui de la grille) |
| 7 | **Freeze** (celui de la grille) |
| 8 | **Octave** (celui de la grille) |
| 9 | **Tutti :** les grands jeux de l'orgue : la pédale et le drone plus forts, les séquences plus denses, tout un peu plus brillant |
| 10 | **Distant :** la musique entendue depuis une autre salle : plus sombre, moins de son direct, plus de réverbération |
| 11 | **Organum :** les deux séquences doublées à la quinte supérieure, dans le mode (jamais de triton : une quinte juste à la place), un peu plus douces |

Les huit premières sont les effets de la grille eux-mêmes, pas des copies : une touche noire et la touche blanche de la
grille pour le même effet sont un seul effet, actif tant que l'une ou l'autre est tenue. Tutti, Distant et Organum
arrivent en une seconde environ et repartent en trois environ au relâchement. En PERFORM, les touches noires font les
solos, et sur la page Pattern elles accentuent les pas. Le lecteur d'écran nomme l'effet à chaque appui.

---

## 10. PERFORM

![PERFORM : les boutons Filter, Wet, Energy et Sweep](img/dq/perform.png "PERFORM")

Un appui sur SEL. Les boutons deviennent les actions maîtresses : **Filter** (comme sur la page DungeonQuest), **Wet**
(toute la musique sèche, ou noyée dans l'écho : l'envoi d'écho de chaque couche), **Energy** (plus clairsemé ou plus
chargé : la Density de la Séquence, les niveaux, Sweep, la longueur des notes, Cutoff et Repeat B), et **Sweep**
(jusqu'où le Cutoff de la Séquence erre de lui-même : son Width de la page Move). Avec Motion, Filter, Wet et Energy
bougent aussi d'eux-mêmes (voir [Les actions maîtresses bougent
d'elles-mêmes](#les-actions-maîtresses-bougent-delles-mêmes)). Les touches qui font quelque chose sont allumées :

- **Blanches 1 à 5 :** le Drone, la Séquence, le Lead, la Séquence 2, l'Ambiance, coupés et rétablis (leurs niveaux
  gardés). Une coupure est complète : un Lead coupé lâche sa note aussitôt, et une couche coupée n'envoie pas de notes
  MIDI.
- **Noires 1 à 5 :** les mêmes, en solo (plusieurs à la fois : ils jouent ensemble).
- **Blanche 12 :** les percussions coupées et rétablies ; **noire 9 :** les percussions en solo.
- **Blanche 6, tenue :** la page **Mix** : les boutons deviennent les niveaux (Drone, Seq, Lead, Seq 2).
- **Blanches 7 à 11, tenues :** **Sweep** (le filtre de la Séquence balayé), **Open**, **Shut** (le filtre poussé),
  **Drop** (les deux séquences retirées), **Echo** (l'écho poussé, tout dedans et en réinjection).
- **La touche du haut :** **Forget**. Le Lead oublie tout ce dont il se souvient : ses idées, son thème (le vôtre
  aussi), une figure que vous étiez en train de jouer, et une réponse qu'il s'apprêtait à donner. Il imagine un
  nouveau thème, comme au début d'une aventure, et rejoue en quelques mesures. Rien d'autre ne change.

SEL de nouveau, ou le bouton d'une page, en sort.

---

## 11. MIDI

Le MIDI entre par l'USB et la prise TRS, et sort par l'USB.

- **Sortie** (MIDI out sur On, page Setup ; une couche coupée n'envoie rien) : le Drone sur le canal 1, la Séquence
  (et ses répétitions) sur le 2, le Lead sur le 3, la Séquence 2 sur le 4, les timbales sur le 5, les autres
  percussions sur le 10, et, sur son propre tempo, l'horloge avec start et stop.
- **Entrée, horloge :** la musique suit l'horloge MIDI, et start, continue et stop la démarrent, la reprennent et
  l'arrêtent. L'écran affiche EXT pour le tempo ; quand l'horloge s'arrête, DUNGEONQUEST reprend la sienne.
- **Entrée, notes (tout canal) :** elles jouent le **Lead**, comme les touches blanches : chaque note sonne comme la
  note du mode la plus proche, une à la fois ; l'Octave du Lead la décale. Une figure que vous jouez devient le thème du
  Lead, comme avec les touches. Le Lead doit être actif, pas coupé.

### Lecteur d'écran

DUNGEONQUEST peut dire au [FM-1 Screen Reader](https://charlesvestal.github.io/fm1-reader/) ce que montre son écran,
par l'USB : la page et ses boutons, la valeur d'un bouton qu'on tourne, l'aventure, sa tonalité et son tempo, l'accord
qui change, les effets tenus, et chaque message. Appuyez sur W dans le lecteur pour réentendre tout l'écran, avec la
section de l'arc et le déplacement d'un filtre. Le FM-1 ne dit rien tant que la page n'est pas connectée.

---

## 12. Sauvegarde

DUNGEONQUEST garde les neuf aventures dans la mémoire du FM-1, chacune comme vous l'avez laissée (ses niveaux,
instruments, réglages, le niveau des percussions et Tape), avec Tune, MIDI out et Lights.

- **De lui-même :** quelques secondes après un changement, au repos (écrire dans la mémoire interrompt le son un
  instant, donc jamais pendant la musique). Un point en haut signale des changements non sauvegardés.
- **GLO tenu** une demi-seconde : sauvegarde tout de suite (« SAVED »).
- **KNOB 4 de Setup (Save) :** affiche Save tant qu'il reste des changements, Saved sinon ; un cran sauvegarde.
- **GLO tenu longtemps** (1,5 s) : l'aventure revient à sa recette (« RESET ») ; non sauvegardé avant la prochaine
  sauvegarde.

Lock et les Filter, Wet et Energy de PERFORM ne sont pas sauvegardés ; un changement d'aventure (ou la remise à zéro par
GLO) remet les trois à 0. Les projets sauvegardés par NACHTFAHRT, DUB-1, AMB-1 ou une version de DUNGEONQUEST aux
aventures différentes ne sont pas relus : DUNGEONQUEST repart de ses neuf recettes.

---

## 13. Dépannage

**La charge audio :** la page Setup l'affiche en haut à droite, `CPU x/y` : x la charge actuelle, y le bloc le plus
lourd des deux dernières secondes, en pourcentage ; `!n` à la suite compte les fois où le son n'a pas suivi.
DUNGEONQUEST calcule l'audio un bloc à l'avance, si bien qu'un pic au-dessus de 100 est absorbé ; si `!` apparaît,
baissez Tape ou l'ambiance, ou choisissez des instruments plus légers.

**Mode de mise à jour :** tenez OCT− et OCT+ ensemble cinq secondes. Un compte à rebours apparaît ; relâchez avant la
fin pour annuler.

**Calibrage :** si un bouton ou une molette fait la mauvaise chose, tenez OCT− et OCT+ en allumant le FM-1. L'écran
vous demande d'appuyer sur chaque bouton et de tourner chaque molette tour à tour.

**Après un plantage :** DUNGEONQUEST affiche un écran CRASH rouge et redémarre de lui-même. Le démarrage suivant affiche
un instant RESTARTED AFTER A CRASH et une adresse (PC ...) ; si vous signalez le problème, joignez-la avec ce que vous
faisiez.

**Mode sans échec :** si DUNGEONQUEST plante deux fois de suite au démarrage, il démarre en SAFE MODE : pas de son, mais
l'USB fonctionne, pour réinstaller avec `tools/fm1_install.py` ou remettre le firmware d'origine avec l'outil de M-VAVE.
Appuyez sur PLAY pour essayer de démarrer DUNGEONQUEST normalement. Si même le mode sans échec échoue deux fois, le FM-1
passe dans le mode de mise à jour de la puce elle-même, que seule la récupération ci-dessous peut atteindre.

### Récupérer un FM-1 qui ne démarre plus

Un FM-1 dans le mode de mise à jour de la puce affiche un écran vide, et ni l'installateur ni l'outil de M-VAVE ne le
voient. Il y passe de lui-même quand le mode sans échec échoue deux fois, et vous pouvez l'y envoyer : tenez **OCT−** et
**OCT+** 5 secondes, jusqu'à ce que l'écran s'éteigne. L'ordinateur voit alors un disque USB nommé `WL82 UBOOT1.00` (un
Mac dit qu'il ne peut pas le lire : choisissez Ignorer, jamais Initialiser). Sur un Mac ou sous Linux, dans une copie du
code source, lancez :

```
bash tools/fm1_rescue.sh
```

Installez les outils de développement en ligne de commande si on vous le demande, tapez le mot de passe de votre
ordinateur si on vous le demande, puis branchez le FM-1 et allumez-le quand le script dit qu'il attend. Il vérifie la
puce, sauvegarde toute la mémoire du FM-1 dans `fm1-rescue` dans votre dossier personnel, et demande avant d'écrire.
Tapez **yes** ; ne débranchez rien avant qu'il annonce le redémarrage du FM-1, qui repart alors sur son firmware
d'origine. Le script télécharge l'outil de récupération de X0X, le firmware du FM-1 de M-VAVE et le chargeur de flash de
JieLi, chacun vérifié par son empreinte ; il n'écrit jamais le chargeur d'amorçage. Sous Windows,
[MvaveFM1Unbricker](https://github.com/Quixotic7/MvaveFM1Unbricker), un outil de la communauté, fait le même travail (avec
son propre guide ; il ne fait pas partie de DUNGEONQUEST). Si le FM-1 n'apparaît jamais, le
[FM-1-transporter](https://github.com/kurogedelic/FM-1-transporter) de Felucca peut encore l'atteindre.

---

## 14. Crédits

DUNGEONQUEST est de Polo, réalisé avec Claude (Anthropic) comme partenaire de code. Source :
[github.com/teonocalt-cloud/fm1-DungeonQuest](https://github.com/teonocalt-cloud/fm1-DungeonQuest).

DUNGEONQUEST est un logiciel libre sous licence publique générale GNU, version 3. Si vous partagez le firmware, vous
devez aussi partager son code source. [LICENSING.md](../LICENSING.md) (en anglais) indique d'où vient chaque partie.

- DUNGEONQUEST est un fork de [NACHTFAHRT](https://github.com/FartyPants/fm1-nachtfahrt) de FartyPants (Cranky Man) :
  l'arc, le mouvement des filtres, le moteur des séquences, les questions-réponses du Lead et sa mémoire, la grille
  d'effets, PERFORM, le lecteur d'écran, l'émulateur. Ses enregistrements de pluie et de l'eau d'Umeda sont les
  ambiances Stereo Rain et Water. NACHTFAHRT est un fork de [DUB-1](https://github.com/sbegueria/fm1-dub), lui-même fork
  d'[AMB-1](https://github.com/charlesvestal/fm1-amb) de Charles Vestal : la chaîne d'écho, la plaque, le système de
  morceaux, la marche des accords, l'interface.
- Les chœurs (Monks, TapeChoir, la Voice du Lead) jouent des chanteurs mesurés sur de vraies voix, d'après les chœurs de
  [GR!MM](https://github.com/teonocalt-cloud/grimm). Leurs tables d'onde sont tirées de **VocalSet: A Singing Voice
  Dataset** de Julia Wilkins, Prem Seetharaman, Alison Wahl et Bryan Pardo (Northwestern University, 2018 ;
  [doi:10.5281/zenodo.1442513](https://doi.org/10.5281/zenodo.1442513)), sous licence Creative Commons Attribution 4.0
  (modifiés : des cycles uniques mesurés sur les enregistrements).
- Le rendu audio un bloc à l'avance vient d'[AISLING](https://github.com/stephencummins/fm1-aisling) de Stephen
  Cummins, dont les instruments médiévaux sur le FM-1 ont été une source d'idées.
- Les cordes pincées (Karplus-Strong) suivent `pluck.c` de [fm1_open](https://github.com/m-vave/fm1_open) de M-VAVE,
  une adaptation du String de DaisySP (Electrosmith, Emilie Gillet ; MIT), réécrite pour ce moteur.
- La réverbération est la plaque de Jon Dattorro (« Effect Design, Part 1 », JAES 1997), via
  [FoMni-1](https://github.com/charlesvestal/fm1-fomni).
- Le décaleur d'octave du Shimmer suit OCT UP et son SHIMMER dans la couche de jeu de **Felucca**, de Leo Kuroshita,
  Hügelton Instruments (GPL-3.0), aussi dans [Skiff](https://github.com/illuminus5/skiff).
- Le nuage granulaire (Freeze) suit la conception de CLOUD dans [JIANT](https://github.com/juanjiant-bit/JIANT).
- Le bruit des ambiances suit NOISE dans [Skiff](https://github.com/illuminus5/skiff) (Leo Kuroshita, Hügelton
  Instruments ; le filtre rose de Paul Kellet).
- Stereo Rain est stockée au format SEA, d'après SEA de Dani Biró
  ([Daninet/sea-codec](https://github.com/Daninet/sea-codec), MIT).
- La plateforme (couche matérielle, USB, chargeur de mise à jour, installateur et stockage) vient de
  [Felucca](https://github.com/hugelton/Felucca) de Leo Kuroshita, Hügelton Instruments, via
  [X0X](https://github.com/charlesvestal/fm1-x0x), FoMni-1, AMB-1, DUB-1 et NACHTFAHRT.
- L'idée de faire tourner un firmware du FM-1 dans le navigateur vient de [Groove OS](https://www.groove-os.com/).
- Les polices sont Alegreya SC (The Alegreya Project Authors), Pirata One (Rodrigo Fuenzalida, Nicolas Massi) et
  UnifrakturMaguntia (j. 'mach' wust), sous licence SIL Open Font License.

M-VAVE et FM-1 sont des marques de leurs propriétaires. DUNGEONQUEST n'est affilié ni à M-VAVE, ni à Hügelton
Instruments, ni aux auteurs des travaux cités.
