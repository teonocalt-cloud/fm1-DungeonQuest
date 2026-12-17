# DUNGEONQUEST licensing

DUNGEONQUEST is free software under the GNU General Public License, version 3 only
(`GPL-3.0-only`, full text in `LICENSE`). It is a fork of [NACHTFAHRT](https://github.com/FartyPants/fm1-nachtfahrt),
itself a fork of [DUB-1](https://github.com/sbegueria/fm1-dub), a fork of [AMB-1](https://github.com/charlesvestal/fm1-amb)
by Charles Vestal (GPL-3.0-only), which is built on Felucca's platform layer (through X0X and FoMni), and keeps their
licence. If you distribute DUNGEONQUEST, or firmware derived from it, you must give your recipients its complete
corresponding source under the same licence. The choirs' wavetables are CC BY 4.0 (below).

## Where the code comes from

| What | Origin | Licence |
| --- | --- | --- |
| Platform: `firmware/hal/`, `firmware/loader/`, `firmware/src/{libc,lcd,gfx,usb,storage,ota,midi_uart}.c`, `tools/` (build, package, install, rescue), `web/fm1*.js` | [Felucca](https://github.com/hugelton/Felucca), Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments, as changed for [X0X](https://github.com/charlesvestal/fm1-x0x) and FoMni, then AMB-1, DUB-1 and NACHTFAHRT | GPL-3.0-only |
| `firmware/hal/fm1_flash_wait.h`, `tests/flash_wait_test.c` (an erase or page program never returns to the firmware while the flash is busy) and `tests/ota_hs_test.c`; the same change in `firmware/hal/fm1_flash.h`, and the update handshake's short identity for M-UPGRADE 3.11 in `firmware/src/ota.c`, `tools/fm1_install.py`, `web/fm1ota.js` | [felucca-bsp](https://github.com/hugelton/felucca-bsp) (commits 2d37ec8, 41a6e86): Julius Vitkauskas, Charles Vestal, Leo Kuroshita; the identity scheme is PERF-1's; as ported to HYP-1 ([RustyPawz/fm1-HYP1](https://github.com/RustyPawz/fm1-HYP1) d9c8e32) | MPL-2.0 (the three files keep their notices), used here under GPL-3.0-only as MPL-2.0 section 3.3 allows |
| M-VAVE's V15 and V16 through the update entry (`OTA_STOCK`, SHA-256, `ota_chip_key` in `firmware/src/ota.c`), the V16 pins in the installers and `tools/fm1_rescue.py`, `tests/rescue_test.py` | [fm1-gm](https://github.com/jartificer/fm1-gm) PR #76, a port of Felucca #622 | GPL-3.0-only |
| `firmware/src/app/{panel,plat_fm1,main_fm1}.c`, `host/amb_host.c`, `web/emu/`, `tools/{make_pages,manual_html}.py`, `tools/publish_pages.sh` | adapted from X0X (itself from Felucca's `panel.c`, `main.c`, `audio.c`) | GPL-3.0-only |
| The audio rendered one half ahead (`ahead`, `want_half` in `firmware/src/app/main_fm1.c`) | [AISLING](https://github.com/stephencummins/fm1-aisling) (commit 9170b18), Copyright (C) 2026 Stephen Cummins | GPL-3.0-only |
| Dattorro's plate reverb in `firmware/src/dsp/amb.c` | from [FoMni](https://github.com/charlesvestal/fm1-fomni) | GPL-3.0-only |
| Shimmer's octave shifter (a rotating delay) in `firmware/src/dsp/amb.c` | after OCT UP and its SHIMMER in [Felucca](https://github.com/hugelton/Felucca)'s `perform.c` (Leo Kuroshita, Hügelton Instruments; also in [Skiff](https://github.com/illuminus5/skiff)), written again in floating point | GPL-3.0-only |
| The singers of the Drone's Monks and TapeChoir and of the Lead's Voice in `firmware/src/dsp/amb.c` (`sg_set`, `sg_read`, `choir`; was a formant choir after Felucca's VOICE), `tools/gen_choir.py` | after the choirs (VOICE's TYPE: GREGORIAN, NUNS, CATHEDRAL; `choir_block` in `firmware/src/formant.c`) of [GR!MM](https://github.com/teonocalt-cloud/grimm) (commit e80eab1), written again in floating point and integers; `tools/gen_choir.py` is GR!MM's, its output path changed. Their wavetables, `firmware/src/dsp/choir_tab.h`, are GR!MM's, copied whole: made from VocalSet, CC BY 4.0 ([below](#the-choir-wavetables-vocalset)) | GPL-3.0-only (the code); CC BY 4.0 (the tables) |
| The Atmospheres' pink and brown noise (Wind, Surf), Wind's band whose level follows its wandering, and Rain's drops in `firmware/src/dsp/amb.c` (`render_atmos`, `rain_drop`) | after NOISE, `eng_noise.c` in [Skiff](https://github.com/illuminus5/skiff) (Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments): its COLR tilt (pink: Paul Kellet's three-pole "economy" filter, the same constants; brown: a leaky pole), DRFT and DUST, written again in floating point | GPL-3.0-only |
| The plucked strings (Karplus-Strong) of the Sequences' and the Lead's voices in `firmware/src/dsp/amb.c` (`lp_fill`, `rg_strike`, `rg_run`; was Pluck's `ks_strike`, `render_ks`) | after `third_party/synth/pluck.c` in M-VAVE's [fm1_open](https://github.com/m-vave/fm1_open) (Copyright (c) 2020 Electrosmith, Corp, Emilie Gillet; 2026 M-VAVE: an FM1 adaptation of [DaisySP](https://github.com/daisyaudio/DaisySP)'s String), written again in this engine's style; its notice and the MIT permission text are kept in the code, and below | MIT (the adapted code, in this GPL-3.0-only work) |
| Stereo Rain, the Atmosphere of a recording of rain: the SEA5 decoder in `firmware/src/dsp/amb.c` (`rl_group`), the loop `firmware/src/dsp/rainloop.c`, made by `tools/make_rainloop.c` | SEA, [Daninet/sea-codec](https://github.com/Daninet/sea-codec) (Copyright (c) 2025 Dani Biro), as in M-VAVE's [fm1_open](https://github.com/m-vave/fm1_open) (its decoder and quantiser table, modifications Copyright (c) 2026 M-VAVE), written again in this engine's integer arithmetic; the loop is the author's own recording | MIT (the SEA code and table, in this GPL-3.0-only work); the recording: the author's |
| Water, the Atmosphere of the water at Umeda (`firmware/src/dsp/amb.c`: `WL_BQ`, `wl_tick`; the fit: `tools/water_fit.py`) | filters fitted to the spectrum of the author's own recording; no sample is stored | GPL-3.0-only |
| The idea of a browser emulator for FM-1 firmware (`web/emu/`) | [Groove OS](https://www.groove-os.com/) by Peter Gombos, whose site runs its firmware in the browser; no code from it | credit only |
| Everything else in `firmware/src/{app,dsp}`, `tests/` | AMB-1, as changed for DUB-1, NACHTFAHRT and then DUNGEONQUEST | GPL-3.0-only |

## The choir wavetables (VocalSet)

Credit: choir recordings: VocalSet (Wilkins et al., 2018), CC BY 4.0 (<https://creativecommons.org/licenses/by/4.0/>).

| What | Licence | Where |
| --- | --- | --- |
| The singers' wavetables (`firmware/src/dsp/choir_tab.h`, copied from GR!MM's `firmware/gen/grimm_choir.h`, made by `tools/gen_choir.py`; in the firmware and the browser emulator) are made from [VocalSet: A Singing Voice Dataset](https://doi.org/10.5281/zenodo.1442513) by Julia Wilkins, Prem Seetharaman, Alison Wahl and Bryan Pardo (Northwestern University, 2018), <https://doi.org/10.5281/zenodo.1442513>. The recordings are licensed under the Creative Commons Attribution 4.0 International licence (<https://creativecommons.org/licenses/by/4.0/>). **Changes made (by GR!MM):** of the straight long tones of singers m6, m3 and m4 (men) and f7, f9 and f4 (women), the two lower notes on each vowel (men C3 and C4, women C4 and C5), their steady middle measured into the strengths of the first 64 harmonics, given one phase pattern a singer, levelled, and drawn as single cycles at four band-limited sizes, 8 bits a sample; E, I and U made clearer (`tools/gen_choir.py` says how, and fetches the recordings). No recording is included whole. The recordings and the wavetables made from them are provided as is, without warranties (the licence's Section 5). The singers are anonymous in VocalSet; no endorsement by the authors, their university or the singers is implied | CC BY 4.0 | `LICENSES/CC-BY-4.0.txt` |

## Third-party material

| What | Licence | Where |
| --- | --- | --- |
| Alegreya SC (The Alegreya Project Authors), the UI face: labels and values (DUNGEONQUEST) | SIL OFL 1.1 | `assets/fonts/AlegreyaSC-*.ttf`, `assets/fonts/OFL-alegreyasc.txt` |
| Pirata One (Rodrigo Fuenzalida, Nicolas Massi), the titles and the chord (DUNGEONQUEST) | SIL OFL 1.1 | `assets/fonts/PirataOne-Regular.ttf`, `assets/fonts/OFL-pirataone.txt` |
| UnifrakturMaguntia (j. 'mach' wust), the launch screen's name (DUNGEONQUEST) | SIL OFL 1.1 | `assets/fonts/UnifrakturMaguntia-Book.ttf`, `assets/fonts/OFL-unifrakturmaguntia.txt` |
| The launch screen's sword (Polo, the author's own pixel art, 2026-12-16) | GPL-3.0 (with the firmware) | `assets/img/sword_original.png`, `assets/img/sword.png`, `firmware/src/app/sword.h` (`tools/gen_sword.py`) |
| The main screen's crowned skull (Polo, the author's own pixel art, 2026-12-16) | GPL-3.0 (with the firmware) | `assets/img/skull.png`, `firmware/src/app/skull.h` (`tools/gen_skull.py`) |
| Cinzel (The Cinzel Project Authors), downloaded for the mockups, not in the firmware | SIL OFL 1.1 | `assets/fonts/Cinzel[wght].ttf`, `assets/fonts/OFL-cinzel.txt` |
| Barlow Semi Condensed (The Barlow Project Authors), an alternative font set (NACHTFAHRT's face) | SIL OFL 1.1 | `assets/fonts/BarlowSemiCondensed-*.ttf`, `assets/fonts/Barlow-OFL.txt` |
| Terminus (Dimitar Toshkov Zhekov), an alternative font set | SIL OFL 1.1 | `assets/fonts/ter-u*.bdf`, `assets/fonts/Terminus-LICENSE.txt` |
| JieLi AC79 SDK: `uboot.boot`, `cfg_tool.bin`, `eq_cfg_hw.bin` are read from your SDK checkout at build time and placed in the package; no SDK files are in this tree | Apache-2.0 | <https://gitee.com/Jieli-Tech/fw-AC79_AIoT_SDK> |

## MIT notice (Pluck)

```text
pluck.c: Copyright (c) 2020 Electrosmith, Corp, Emilie Gillet; 2026 M-VAVE.

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## Trademarks

"Felucca" and "Hügelton Instruments" are names of Hügelton Instruments.
"M-VAVE" and "FM-1" are trademarks of their respective owners. NACHTFAHRT is independent firmware; it is
not affiliated with, endorsed by or supported by any of them.

## Radio

NACHTFAHRT, like DUB-1 and AMB-1, never enables the Bluetooth / Wi-Fi radio of the hardware.
