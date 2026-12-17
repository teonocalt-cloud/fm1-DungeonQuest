/* SPDX-License-Identifier: GPL-3.0-only */
/* (DUNGEONQUEST, 2026-12-06) DUNGEONQUEST's own checks, quick (seconds, against amb_test's five minutes): the
 * adventures (the device's ten pieces), the modes appended (harmonic minor, Phrygian dominant) and the walk's Modal
 * character with its colours. Run at every change; the whole suite (tests/run_tests.sh) once an iteration.
 *   dq_test */
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include "amb.h"

extern int en_colour_on;                         /* (host: the output's colour, on or off) */
extern int en_duo_n[2];                          /* (host: the notes the Lead's two voices played) */
extern int en_ld_notes(int *a, int *b);          /* (host: the Lead's note and its shadow's, -1 silent; 1: hushed) */

static int fails;
#define CHECK(c, ...)                                                                                              \
    do {                                                                                                           \
        if (!(c)) {                                                                                                \
            printf("FAIL %s:%d: ", __FILE__, __LINE__);                                                            \
            printf(__VA_ARGS__);                                                                                   \
            printf("\n");                                                                                          \
            fails++;                                                                                               \
        }                                                                                                          \
    } while (0)

/* (iteration 4b) the Lead's notes and the Drone's as they sound: the close's checks read them */
static uint32_t now;                             /* (blocks rendered) */
static int cap, dr_on[128], lp_kept = -1, qthr = 20;
static uint32_t lp_at;
static uint16_t cap_pool;
static int cap_root, off_bad, off_n, off_drone, off_seq, sq_on[128];
static int8_t ph_deg[64][8];                     /* (the phrases' last notes, as degrees mod 7: the estampie's) */
static uint8_t ph_n[64], ph_role[64], ph_sec[64], ph_cnt, ph_cur = 255;
static int pend = -1;                            /* (an off-scale Lead note, its next note to check) */
/* (triple metres) the bar as the notes fall: the Sequences' full accents (120) off a beat; the Lead's notes off the
 * eighths' grid (a trill's left out), its phrases' first notes off a beat */
static int cap_bar = 16, cap_beat = 4, acc_n, acc_bad, lo_n, lo_odd, ps_n, ps_off;
/* (iteration 5) the répons: each of its notes one of the Lead's last notes, an octave down (or as it was, low) */
static int ld_last[8], ld_ln, ec_n, ec_bad;
static uint32_t ec_seen;
static int deg_of(int n)                         /* a note's degree in the scale (a raised 7th as the 7th) */
{
    int st[12], k, ns = en_scale(cap_pool, st), pc = ((n - cap_root) % 12 + 12) % 12;
    if (!(cap_pool >> pc & 1u))
        pc = (pc + 11) % 12;
    for (k = 0; k < ns; k++)
        if (st[k] == pc)
            return k;
    return -1;
}
static int fg_cap, fg_n, fg_odd, fg_sn, fg_soff, fg_bn, fg_sec = -1;
static uint32_t fg_t0;   /* (T4: the figures' notes, off the eighths; in Emerge and
                                                  * the Bridge, off the beats; the Sequence's in the Bridge) */
static int pc_cap, pc_root, pc_hits, pc_emerge, pc_tbad;   /* (drums P2: the drums' strikes, and the others' notes) */
static uint32_t pc_hash;
void en_midi_out(uint32_t st, uint32_t d1, uint32_t d2)
{
    const int ch = (int)(st & 15u), on = (st & 0xF0u) == 0x90u && d2, off = (st & 0xF0u) == 0x80u || ((st & 0xF0u) == 0x90u && !d2);
    if (pc_cap && on && d1 < 128u) {
        if (ch <= 3)
            pc_hash = pc_hash * 31u + (d1 | (uint32_t)ch << 7) + en_bars * 977u;
        else if (ch == 9 || ch == 4) {
            const int pc = (((int)d1 - pc_root) % 12 + 12) % 12;
            pc_hits++;
            pc_emerge += en_section == EN_SEC_EMERGE;
            pc_tbad += ch == 4 && pc != 0 && pc != 7;
        }
    }
    if (fg_cap && on && (ch == 1 || ch == 3)) {
        const int sec = en_section;
        fg_n++;
        fg_odd += (int)(en_bars & 1u);
        if (sec != fg_sec)                       /* (a section's first two bars: the echoes of the last one's) */
            fg_sec = sec, fg_t0 = en_bars;
        if ((sec == EN_SEC_EMERGE || (ch == 1 && sec == EN_SEC_BRIDGE)) && en_bars - fg_t0 >= 2u * (uint32_t)cap_bar) {
            fg_sn++;
            fg_soff += (int)(en_bars % (uint32_t)cap_bar) % cap_beat != 0;
        }
        fg_bn += ch == 1 && sec == EN_SEC_BRIDGE;
    }
    if (!cap || d1 > 127u)
        return;
    if (ch == 0)
        dr_on[d1] += on ? 1 : off && dr_on[d1] ? -1 : 0;
    if (ch == 1 || ch == 3)
        sq_on[d1] += on ? 1 : off && sq_on[d1] ? -1 : 0;
    if ((ch == 1 || ch == 3) && on && d2 == 120u) {
        acc_n++;
        acc_bad += (int)(en_bars % (uint32_t)cap_bar) % cap_beat != 0;
    }
    if (ch == 1 && on && en_seq_echoes != ec_seen) {   /* (a répons note: this one) */
        int k, hit = 0;
        ec_seen = en_seq_echoes;
        for (k = 0; k < 8 && k < ld_ln; k++)
            hit |= (int)d1 == ld_last[k] - 12 || ((int)d1 == ld_last[k] && ld_last[k] < 48);
        ec_n++;
        ec_bad += !hit;
    }
    if (ch == 2 && on)
        ld_last[ld_ln++ % 8] = (int)d1;
    if (ch != 2 || !on)
        return;
    {
        const int pc = (((int)d1 - cap_root) % 12 + 12) % 12;
        if (pend >= 0 && (int)d1 != pend) {      /* (the note after a raised 7th: the finale, a semitone up) */
            off_bad += (int)d1 != pend + 1 && (int)d1 != pend - 2;   /* (or Landini's 6th, then the finale) */
            pend = -1;
        }
        if (!(cap_pool >> pc & 1u)) {            /* off the scale: only a raised 7th, never over its natural note */
            int k;
            off_n++;
            off_bad += pc != 11;
            for (k = ((int)d1 + 11) % 12; k < 128; k += 12) {
                off_drone += dr_on[k] > 0;
                off_seq += sq_on[k] > 0;
            }
            pend = (int)d1;
        }
    }
    if (en_lead_phr != ph_cur) {                 /* (a phrase: its notes from here, a trill's quick notes left out) */
        ph_cur = en_lead_phr;
        ps_n++;
        ps_off += (int)(en_bars % (uint32_t)cap_bar) % cap_beat != 0;
        if (ph_cnt < 64) {
            ph_n[ph_cnt] = 0;
            ph_role[ph_cnt] = en_lead_role;
            ph_sec[ph_cnt] = en_section;
            ph_cnt++;
        }
        lp_kept = -1;
    }
    if (ph_cnt && ph_cnt <= 64) {
        const int i = ph_cnt - 1, d = deg_of((int)d1);
        const int quick = lp_kept >= 0 && now - lp_at < (uint32_t)qthr;   /* (under 3/4 of a sixteenth: a trill's) */
        if (!quick) {
            lo_n++;
            lo_odd += (int)(en_bars & 1u);
            lp_at = now;
            if (lp_kept != d) {
                if (ph_n[i] == 8) {
                    memmove(ph_deg[i], ph_deg[i] + 1, 7);
                    ph_n[i] = 7;
                }
                ph_deg[i][ph_n[i]++] = (int8_t)d;
            }
            lp_kept = d;
        }
    }
}

static int32_t buf[2 * 256];
static float peak, sum2;
static void run(float secs)                      /* secs of sound: its peak and its sum of squares */
{
    int blocks = (int)(secs * 44100.0f / 256.0f), b, j;
    for (b = 0; b < blocks; b++) {
        en_render(buf, 256, 2048);
        now++;
        for (j = 0; j < 512; j++) {
            float x = (float)buf[j] / 8388608.0f;
            if (fabsf(x) > peak)
                peak = fabsf(x);
            sum2 += x * x;
        }
    }
}
static void fresh(void)                          /* a new engine, stopped */
{
    en_play(0);
    run(0.01f);
    en_init();
}
static void piece(int i)                         /* a piece, as the UI changes to one */
{
    int16_t pp[P_NPARAMS];
    uint16_t pl;
    int p;
    en_piece(i, pp, &pl);
    for (p = 0; p < P_NPARAMS; p++)
        en_set(p, pp[p]);
    en_pool(pl);
    en_piece_theme(i);
    en_regrow();
}

int main(void)
{
    en_init();                                   /* (the engine before any render) */
    /* (DUNGEONQUEST, iteration 2, 2026-12-06) the adventures, the device's ten pieces: their names (English, the font's
     * ASCII, short enough for the screen), every recipe in range, no drums yet (Sequence 2 never the kit), Crypts'
     * Drops quieter and sparser after the user's first listening (the harp, its Pluck, left as it was), and each one
     * sounding, without clipping, after 20 s */
    {
        static const char *const ADV[EN_NPIECES] = {"Crypts", "Vespers", "Bivouac", "Tavern", "Necromancer",
                                                    "Winter", "Throne", "Tombs", "Dungeon"};   /* (Ride gone, 2026-12-10) */
        int16_t p[P_NPARAMS];
        uint16_t pl;
        int a, k;
        for (a = 0; a < EN_NPIECES; a++) {
            const char *nm = en_piece_name(a);
            int inr = 1;
            CHECK(!strcmp(nm, ADV[a]) && strlen(nm) <= 11, "test_adventures_names: %d is %s (%s)", a, nm, ADV[a]);
            for (k = 0; nm[k]; k++)
                CHECK(nm[k] >= 32 && nm[k] < 127, "test_adventures_ascii: %s", nm);
            en_piece(a, p, &pl);
            for (k = 0; k < P_NPARAMS; k++) {
                const en_param_t *pi = en_param_info(k);
                inr &= p[k] >= pi->lo && p[k] <= pi->hi;
            }
            CHECK(inr, "test_adventures_range: %s has a value out of its range", nm);
            CHECK(p[P_LEAD] > 0 && p[P_CHORD] > 0, "test_adventures_layers: %s lead %d chord %d", nm, p[P_LEAD],
                  p[P_CHORD]);
        }
        en_piece(0, p, &pl);
        CHECK(p[P_NCHAR] == 6 && p[P_CRACKLE] == 5 && p[P_NGRAIN] == -50, "test_crypts_drops: Atmosphere %d at %d, "
              "density %d (the user: quieter and sparser: 5, -50)", p[P_NCHAR], p[P_CRACKLE], p[P_NGRAIN]);
        CHECK(p[P_SVOICE] == 0 && p[P_SEQ] == 93 && p[P_SEQGRID] == 0 && p[P_DENSITY] == 65 && p[P_DECAY] == 60,
              "test_crypts_harp: Harp (since 2026-12-08), 93 and 65 (2026-12-09, the user: the Sequences carry the rhythm), eighths, 60: %d %d %d %d %d", p[P_SVOICE], p[P_SEQ],
              p[P_SEQGRID], p[P_DENSITY], p[P_DECAY]);
        for (a = 0; a < EN_NPIECES; a++) {
            fresh();
            piece(a);
            en_play(1);
            run(18.0f);
            peak = 0.0f;
            sum2 = 0.0f;
            run(2.0f);
            printf("  %-12s peak %.3f\n", en_piece_name(a), (double)peak);
            CHECK(peak > 0.01f && peak < 1.0f, "test_adventures_sound: %s peak %f", en_piece_name(a), (double)peak);
        }
    }
    /* (DUNGEONQUEST, iteration 3, 2026-12-06) the two modes appended (harmonic minor: the raised 7th; Phrygian
     * dominant: bII and the major 3rd), Modal's colours (each one ascending, every note in the mode, the open fifth
     * with no third), and Modal's walk: over 6 minutes at 160, never a diminished chord, Aeolian's VI and VII
     * oftener than its III and v, Phrygian dominant's bII the commonest move */
    {
        int st[12], iv[4], m, dg, sh, ok = 1;
        CHECK(en_scale(EN_MODE_POOL[MODE_HARM_MIN], st) == 7 && (EN_MODE_POOL[MODE_HARM_MIN] >> 11 & 1u) &&
              (EN_MODE_POOL[MODE_HARM_MIN] >> 3 & 1u) && !(EN_MODE_POOL[MODE_HARM_MIN] >> 10 & 1u),
              "test_modes_harm_min: %03x", EN_MODE_POOL[MODE_HARM_MIN]);
        CHECK(en_scale(EN_MODE_POOL[MODE_PHRY_DOM], st) == 7 && (EN_MODE_POOL[MODE_PHRY_DOM] >> 1 & 1u) &&
              (EN_MODE_POOL[MODE_PHRY_DOM] >> 4 & 1u) && !(EN_MODE_POOL[MODE_PHRY_DOM] >> 3 & 1u),
              "test_modes_phry_dom: %03x", EN_MODE_POOL[MODE_PHRY_DOM]);
        CHECK(strlen(EN_MODE_NAME[MODE_HARM_MIN]) <= 8 && strlen(EN_MODE_NAME[MODE_PHRY_DOM]) <= 8,
              "test_modes_names: %s, %s", EN_MODE_NAME[MODE_HARM_MIN], EN_MODE_NAME[MODE_PHRY_DOM]);
        for (m = 0; m < EN_NMODES; m++) {
            const int ns = en_scale(EN_MODE_POOL[m], st);
            for (dg = 0; dg < ns; dg++)
                for (sh = EN_SH_FIFTH; sh < EN_NSH; sh++) {
                    int k;
                    en_voicing(EN_MODE_POOL[m], dg, sh, iv);
                    ok &= iv[0] == 0 && iv[3] <= 26;
                    for (k = 1; k < 4; k++)
                        ok &= iv[k] > iv[k - 1];
                    for (k = 0; k < 4; k++)
                        ok &= EN_MODE_POOL[m] >> ((st[dg] + iv[k]) % 12) & 1u;
                }
        }
        CHECK(ok, "test_modal_voicings: a colour not ascending, too high, or out of its mode");
        en_voicing(EN_MODE_POOL[MODE_AEOLIAN], 0, EN_SH_FIFTH, iv);
        CHECK(iv[0] == 0 && iv[1] == 7 && iv[2] == 12 && iv[3] == 19, "test_modal_fifth: %d %d %d %d", iv[0], iv[1],
              iv[2], iv[3]);
        en_voicing(EN_MODE_POOL[MODE_AEOLIAN], 0, EN_SH_SUS4, iv);
        CHECK(iv[1] == 7 && iv[2] == 17 && iv[3] == 19, "test_modal_sus4: %d %d %d %d", iv[0], iv[1], iv[2], iv[3]);
    }
    {
        static const int MODES[2] = {MODE_AEOLIAN, MODE_PHRY_DOM};
        int t;
        for (t = 0; t < 2; t++) {
            int roots[12] = {0}, moves[12] = {0}, last = -1, k, ch = 0, dim = 0, st[12];
            fresh();
            en_set(P_ROOT, 9);                   /* (A) */
            en_set(P_PMODE, EN_WALK_MODAL);       /* (first, as a piece sets it before its scale) */
            en_set(P_MODE, MODES[t]);
            en_pool(EN_MODE_POOL[MODES[t]]);     /* (the scale, as a piece gives it: en_piece's pool) */
            en_set(P_TEMPO, 160);
            en_set(P_DRIFT, 0);
            en_regrow();
            en_play(1);
            for (k = 0; k < 720; k++) {          /* (6 minutes: about 120 chords, enough, and quick) */
                run(0.5f);
                if (en_chord_root != last) {
                    const int rel = (en_chord_root - 9 + 12) % 12;
                    roots[rel]++;
                    if (last >= 0 && (last - 9 + 12) % 12 == 0)
                        moves[rel]++;
                    last = en_chord_root;
                    ch++;
                }
            }
            en_scale(EN_MODE_POOL[MODES[t]], st);
            for (k = 0; k < 7; k++) {            /* (a degree whose fifth isn't perfect: never) */
                const int a = st[k], f = (a + 7) % 12;
                if (!(EN_MODE_POOL[MODES[t]] >> f & 1u))
                    dim += roots[a];
            }
            printf("  modal %s: %d changes; roots", EN_MODE_NAME[MODES[t]], ch);
            for (k = 0; k < 12; k++)
                if (roots[k])
                    printf(" +%d:%d", k, roots[k]);
            printf("\n");
            CHECK(ch > 60 && dim == 0, "test_modal_walk %s: %d changes, %d diminished or augmented", EN_MODE_NAME[MODES[t]],
                  ch, dim);
            if (t == 0)
                CHECK(roots[8] + roots[10] > roots[3] + roots[7], "test_modal_aeolian: VI %d + VII %d not over III %d + v %d",
                      roots[8], roots[10], roots[3], roots[7]);
            else
                CHECK(moves[1] >= moves[5] && moves[1] >= moves[8] && moves[1] >= moves[10],
                      "test_modal_phry_dom: from home, bII %d not the commonest (iv %d, bVI %d, bvii %d)", moves[1],
                      moves[5], moves[8], moves[10]);
        }
    }
    /* (DUNGEONQUEST, iteration 4b, 2026-12-06) the close: over 3 minutes of each adventure, a Lead note off the scale
     * only ever a raised 7th, followed by the finale a semitone up, never over its natural note in the Drone (the chord
     * bared under it), none in a Phrygian, harmonic minor or Phrygian dominant; some raised 7ths, some trills (rare),
     * Landini's cadences printed. Estampie (Tavern, Ride): every answer of a section ends as the one before it (the
     * clos), every call as the call before it (the ouvert), the two not ending alike */
    {
        int a, fic_tot = 0, tr_tot = 0;
        uint32_t th0 = en_seq_thinned;
        ec_n = ec_bad = 0, ec_seen = en_seq_echoes;
        for (a = 0; a < EN_NPIECES; a++) {
            int16_t pp[P_NPARAMS];
            uint16_t pl;
            uint32_t f0, l0, t0, b0;
            int k, same[2] = {0, 0}, diff[2] = {0, 0}, prev[2] = {-1, -1}, od = 0;
            fresh();
            piece(a);
            en_piece(a, pp, &pl);
            cap_pool = pl, cap_root = pp[P_ROOT];
            qthr = (int)(0.75f * (pp[P_METER] == 2 ? 10.0f : 15.0f) / (float)pp[P_TEMPO] * 44100.0f / 256.0f);   /* (6/8: the tempo a dotted quarter) */
            memset(dr_on, 0, sizeof dr_on);
            memset(sq_on, 0, sizeof sq_on);
            off_bad = off_n = off_drone = off_seq = 0, pend = -1, ph_cnt = 0, ph_cur = 255;
            cap_bar = pp[P_METER] ? 12 : 16, cap_beat = pp[P_METER] == 2 ? 6 : 4;
            acc_n = acc_bad = lo_n = lo_odd = ps_n = ps_off = 0;
            f0 = en_lead_ficta, l0 = en_lead_landini, t0 = en_lead_trills, b0 = en_lead_bared;
            cap = 1;
            en_play(1);
            run(180.0f);
            cap = 0;
            for (k = 0; k < ph_cnt; k++) {       /* (the estampie's endings: each phrase's last 3 against the last of its
                                                  * role in the same section) */
                const int ro = ph_role[k];
                if ((ro != LR_CALL && ro != LR_ANSWER) || ph_n[k] < 3 || k == ph_cnt - 1)   /* (the last: cut by the end of the run) */
                    continue;
                if (prev[ro] >= 0 && ph_sec[prev[ro]] == ph_sec[k]) {
                    const int j = prev[ro];
                    if (!memcmp(ph_deg[k] + ph_n[k] - 3, ph_deg[j] + ph_n[j] - 3, 3))
                        same[ro]++;
                    else
                        diff[ro]++;
                }
                if (ro == LR_ANSWER && prev[LR_CALL] >= 0 && ph_sec[prev[LR_CALL]] == ph_sec[k])
                    od += ph_deg[k][ph_n[k] - 1] == ph_deg[prev[LR_CALL]][ph_n[prev[LR_CALL]] - 1];
                if (getenv("DQ_DEBUG") && pp[P_FORM] == 1)
                    printf("    phrase %d role %d sec %d: %d %d %d\n", k, ro, ph_sec[k], ph_deg[k][ph_n[k] - 3],
                           ph_deg[k][ph_n[k] - 2], ph_deg[k][ph_n[k] - 1]);
                prev[ro] = k;
            }
            printf("  %-12s raised 7ths %u (bared %u), Landini %u, trills %u; off the scale %d (bad %d, over the natural: "
                   "drone %d, sequences %d); endings alike: calls %d/%d, answers %d/%d\n", en_piece_name(a),
                   en_lead_ficta - f0, en_lead_bared - b0, en_lead_landini - l0, en_lead_trills - t0, off_n, off_bad,
                   off_drone, off_seq, same[0], same[0] + diff[0], same[1], same[1] + diff[1]);
            CHECK(!off_bad && !off_drone, "test_ficta %s: %d off the scale not a raised 7th to the finale, %d over the "
                  "Drone's natural 7th", en_piece_name(a), off_bad, off_drone);
            if (pp[P_MODE] != MODE_DORIAN && pp[P_MODE] != MODE_AEOLIAN && pp[P_MODE] != MODE_MIXOLYDIAN)
                CHECK(en_lead_ficta == f0 && !off_n, "test_ficta_modes %s: %u raised", en_piece_name(a), en_lead_ficta - f0);
            fic_tot += (int)(en_lead_ficta - f0);
            tr_tot += (int)(en_lead_trills - t0);
            if (pp[P_METER]) {                   /* (triple metres, 2026-12-07) */
                printf("  %-12s %s: accents %d (off a beat %d), Lead notes %d (off the eighths %d), phrases %d (starting "
                       "off a beat %d)\n", en_piece_name(a), pp[P_METER] == 2 ? "6/8" : "3/4", acc_n, acc_bad, lo_n, lo_odd,
                       ps_n, ps_off);
                CHECK(acc_n >= 20 && !acc_bad, "test_meter_accents %s: %d of %d off a beat", en_piece_name(a), acc_bad, acc_n);
                CHECK(lo_n >= 30 && lo_odd * 20 <= lo_n && ps_off * 5 <= ps_n, "test_meter_lead %s: %d of %d notes off the "
                      "eighths, %d of %d phrases off a beat", en_piece_name(a), lo_odd, lo_n, ps_off, ps_n);
            }
            if (pp[P_FORM] == 1)
                CHECK(same[0] >= 2 && same[1] >= 2 && !diff[0] && !diff[1] && !od, "test_estampie %s: calls %d alike %d not, "
                      "answers %d alike %d not, %d answers ending as their call", en_piece_name(a), same[0], diff[0],
                      same[1], diff[1], od);
        }
        CHECK(fic_tot >= 6 && tr_tot >= 2, "test_close: %d raised 7ths, %d trills over the ten", fic_tot, tr_tot);
        /* (iteration 5, 2026-12-07) the ostinato under the Lead: some of its notes left out, and the répons: some,
         * each note one of the Lead's last, an octave down */
        printf("  ostinato: %u notes left out under the Lead, %d répons notes (%d not the Lead's)\n",
               en_seq_thinned - th0, ec_n, ec_bad);
        CHECK(en_seq_thinned - th0 >= 20u && ec_n >= 3 && !ec_bad, "test_ostinato: %u left out, %d répons notes, %d "
              "not the Lead's", en_seq_thinned - th0, ec_n, ec_bad);
    }
    /* (iteration 5) Fire: heard, bounded, alone (the other layers at 0), 20 s */
    {
        float r;
        fresh();
        en_set(P_CHORD, 0), en_set(P_SEQ, 0), en_set(P_LEAD, 0), en_set(P_SEQ2, 0);
        en_set(P_CRACKLE, 50);
        en_set(P_NCHAR, EN_NNCHAR - 1);
        en_play(1);
        run(1.0f);
        peak = sum2 = 0.0f;
        run(20.0f);
        r = 10.0f * log10f(sum2 / (20.0f * 44100.0f * 2.0f) + 1e-20f);
        printf("  %s: rms %.1f dB, peak %.3f\n", EN_NCHAR_NAME[EN_NNCHAR - 1], (double)r, (double)peak);
        CHECK(!strcmp(EN_NCHAR_NAME[EN_NNCHAR - 1], "Fire") && r > -45.0f && r < -25.0f && peak < 0.9f && peak == peak,
              "test_fire: rms %.1f dB, peak %.3f", (double)r, (double)peak);
    }
    /* (drums P2, 2026-12-07) the drums' part, 4 minutes each: none in Vespers and Winter; the moderate one (Tavern;
     * Ride too before it went) its pattern, a rare one (Tombs) far fewer; never in Emerge; the timpani on the tonic or
     * the fifth;
     * the rest playing the same notes with the drums or without them (their own dice), and a mute silencing them */
    {
        static const int AD[4] = {1, 3, 5, 7};
        int h[4], i, k;
        uint32_t ref = 0;
        for (i = 0; i < 4; i++) {
            int16_t pp[P_NPARAMS];
            uint16_t pl;
            en_piece(AD[i], pp, &pl);
            fresh();
            piece(AD[i]);
            en_set(P_MIDI, 1);
            pc_root = pp[P_ROOT] % 12;
            pc_hits = pc_emerge = pc_tbad = 0;
            pc_cap = 1;
            en_play(1);
            run(240.0f);
            pc_cap = 0;
            h[i] = pc_hits;
            CHECK(!pc_emerge && !pc_tbad, "test_drums_where: %s, %d strikes in Emerge, %d timpani off the tonic and "
                  "fifth", en_piece_name(AD[i]), pc_emerge, pc_tbad);
        }
        printf("  drums in 4 min: Vespers %d, Tavern %d, Winter %d, Tombs %d\n", h[0], h[1], h[2], h[3]);
        CHECK(!h[0] && !h[2] && h[1] >= 100 && h[3] < h[1] / 4,
              "test_drums_how_much: Vespers %d Winter %d (none), Tavern %d (its pattern), Tombs %d (rare)", h[0], h[2],
              h[1], h[3]);
        fresh();
        for (k = 0; k < 3; k++) {               /* Tavern: with its drums, without, muted; each in a process of its own,
                                                  * from the same state (en_init doesn't clear everything: two runs one
                                                  * after the other differ, drums or none) */
            uint32_t got[2] = {0, 0};
            int fd[2];
            if (pipe(fd))
                break;
            if (fork() == 0) {
                piece(3);
                en_set(P_MIDI, 1);
                if (k == 1)
                    en_set(P_PERC, 0);
                if (k == 2)
                    en_mute(EN_M_DRUMS);
                pc_hash = 0;
                pc_hits = 0;
                pc_cap = 1;
                en_play(1);
                run(120.0f);
                got[0] = pc_hash, got[1] = (uint32_t)pc_hits;
                if (write(fd[1], got, sizeof got) != (ssize_t)sizeof got)
                    _exit(1);
                _exit(0);
            }
            if (read(fd[0], got, sizeof got) != (ssize_t)sizeof got)
                got[0] = ~ref;
            wait(0);
            close(fd[0]), close(fd[1]);
            if (!k)
                ref = got[0];
            CHECK(got[0] == ref && (k ? !got[1] : got[1] > 0), "test_drums_apart: Tavern %s: the others' notes %s, "
                  "%u strikes", k == 1 ? "without drums" : k ? "muted" : "with drums", got[0] == ref ? "the same" :
                  "changed", got[1]);
        }
    }
    /* (DUNGEONQUEST, colour T1) the output's colour, on and off, each in its own process from the same state: the
     * lows (under ~200 Hz) a larger share of the whole, the highs (over ~4 kHz) a smaller one, the peak below the clip */
    {
        static const int AD[3] = {0, 2, 7};      /* (Crypts, Bivouac, Tombs: dark, bright, brightest) */
        int i, k;
        for (i = 0; i < 3; i++) {
            float got[2][3];
            for (k = 0; k < 2; k++) {
                int fd[2];
                if (pipe(fd))
                    break;
                if (fork() == 0) {
                    float r[3] = {0.0f, 0.0f, 0.0f}, lo[3] = {0.0f, 0.0f, 0.0f}, h[3] = {0.0f, 0.0f, 0.0f}, el = 0.0f, eh = 0.0f,
                          et = 0.0f;
                    int q;
                    int b, j;
                    fresh();
                    en_colour_on = k;
                    piece(AD[i]);
                    en_play(1);
                    run(10.0f);
                    peak = 0.0f;
                    for (b = 0; b < (int)(40.0f * 44100.0f / 256.0f); b++) {
                        en_render(buf, 256, 2048);
                        for (j = 0; j < 256; j++) {
                            const float m = 0.5f * (float)(buf[2 * j] + buf[2 * j + 1]) / 8388608.0f;
                            float x = m;
                            for (q = 0; q < 3; q++)      /* (three poles each: ~200 Hz down, ~4 kHz up) */
                                lo[q] += 0.0281f * ((q ? lo[q - 1] : m) - lo[q]);
                            for (q = 0; q < 3; q++) {
                                h[q] += 0.435f * (x - h[q]);
                                x -= h[q];
                            }
                            el += lo[2] * lo[2], eh += x * x, et += m * m;
                            peak = fmaxf(peak, fmaxf(fabsf((float)buf[2 * j]), fabsf((float)buf[2 * j + 1])) / 8388608.0f);
                        }
                    }
                    r[0] = 10.0f * log10f(el / et), r[1] = 10.0f * log10f(eh / et), r[2] = peak;
                    if (write(fd[1], r, sizeof r) != (ssize_t)sizeof r)
                        _exit(1);
                    _exit(0);
                }
                if (read(fd[0], got[k], sizeof got[k]) != (ssize_t)sizeof got[k])
                    got[k][0] = got[k][1] = got[k][2] = 0.0f;
                wait(0);
                close(fd[0]), close(fd[1]);
            }
            printf("  colour %-8s lows %+.1f -> %+.1f dB, highs %+.1f -> %+.1f dB of the whole, peak %.3f\n",
                   en_piece_name(AD[i]), (double)got[0][0], (double)got[1][0], (double)got[0][1], (double)got[1][1],
                   (double)got[1][2]);
            CHECK(got[1][0] - got[0][0] >= 0.5f && got[1][2] < 0.944f &&   /* (lows 0.5 dB, was 0.7: 2026-12-10 Tombs's Lead two
                                                  * octaves down, its lows already full; highs: less where there are some;
                                                  * never more where there were next to none. Instruments T3b: 0.7 and
                                                  * 1.5 dB, were 1.5 and 5: the new Lead voices put their energy at 2 to
                                                  * 4 kHz, which the measure's gentle high-pass counts and the colour's
                                                  * low-pass takes less of, and the flutes an octave lower fill the
                                                  * low-mids; the spectrum against the references is checked by ear and
                                                  * by octave, apart) */
                  (got[0][1] > -40.0f ? got[0][1] - got[1][1] >= 1.5f : got[1][1] <= got[0][1]),
                  "test_colour %s: lows %+.1f dB, highs %+.1f dB, peak %.3f", en_piece_name(AD[i]),
                  (double)(got[1][0] - got[0][0]), (double)(got[1][1] - got[0][1]), (double)got[1][2]);
        }
        en_colour_on = 1;
    }
    /* (DUNGEONQUEST, width T2) as wide as the references (side over middle, over ~125 Hz: theirs -2 .. -6 dB; before, Ride
     * -8.6), never
     * hollow: summed to mono (the FM-1's own speaker), no more than 2 dB lost */
    {
        static const int AD[3] = {0, 3, 8};      /* (Crypts, Tavern, Dungeon: the Organ, the Harmonium, the Horns;
                                                  * Ride, the Strings under the loudest Lead, gone 2026-12-10) */
        int i, b, j;
        for (i = 0; i < 3; i++) {
            float hm = 0.0f, hs = 0.0f, em = 0.0f, es = 0.0f, am = 0.0f, as = 0.0f, sm, mono;
            fresh();
            piece(AD[i]);
            en_play(1);
            run(10.0f);
            for (b = 0; b < (int)(40.0f * 44100.0f / 256.0f); b++) {
                en_render(buf, 256, 2048);
                for (j = 0; j < 256; j++) {
                    const float l = (float)buf[2 * j] / 8388608.0f, r = (float)buf[2 * j + 1] / 8388608.0f,
                                m = 0.5f * (l + r), s = 0.5f * (l - r);
                    hm += 0.0178f * (m - hm), hs += 0.0178f * (s - hs);   /* (a pole at ~125 Hz: what's over it) */
                    em += (m - hm) * (m - hm), es += (s - hs) * (s - hs);
                    am += m * m, as += s * s;
                }
            }
            sm = 10.0f * log10f(es / em), mono = 10.0f * log10f(am / (am + as));
            printf("  width %-8s side/middle %+.1f dB, mono %+.1f dB\n", en_piece_name(AD[i]), (double)sm, (double)mono);
            CHECK(sm >= -7.5f && sm <= -1.5f && mono >= -2.0f, "test_width %s: side/middle %+.1f dB, mono %+.1f dB",
                  en_piece_name(AD[i]), (double)sm, (double)mono);
        }
    }
    /* (DUNGEONQUEST, the Lead's step 3) its second voice on the white keys (Vespers, each mode put on it): the organum a
     * fifth under (a fourth where the fifth is not the scale's, the octave where neither is: most of them fifths), the
     * doubling an octave under, the unison on the note; the dialogue's second voice silent under the keys (theirs the
     * first's); then Tavern's dialogue on its own, 90 s: both voices heard, neither more than four times the other */
    {
        static const int MD[4] = {EN_DUO_ORGANUM, EN_DUO_OCTAVE, EN_DUO_UNISON, EN_DUO_DIALOGUE};
        int k, d, a, b, good, fifths;
        for (k = 0; k < 4; k++) {
            fresh();
            piece(1);
            en_set(P_DUO, MD[k]);
            en_play(1);
            run(0.5f);
            good = fifths = 0;
            for (d = 0; d < 8; d++) {
                en_lead_key(d, 1);
                run(0.05f);
                en_ld_notes(&a, &b);
                fifths += a - b == 7;
                good += MD[k] == EN_DUO_ORGANUM ? a >= 0 && (a - b == 7 || a - b == 5 || a - b == 12)
                      : MD[k] == EN_DUO_OCTAVE  ? a >= 0 && a - b == 12
                      : MD[k] == EN_DUO_UNISON  ? a >= 0 && a == b
                                                : a >= 0 && b < 0;
                en_lead_key(d, 0);
                run(0.05f);
            }
            CHECK(good == 8 && (MD[k] != EN_DUO_ORGANUM || fifths >= 5), "test_duo: mode %d, %d of 8 right, %d fifths",
                  MD[k], good, fifths);
        }
        fresh();
        piece(3);
        en_play(1);
        en_duo_n[0] = en_duo_n[1] = 0;
        run(90.0f);
        printf("  dialogue Tavern  first voice %d notes, second %d\n", en_duo_n[0], en_duo_n[1]);
        CHECK(en_duo_n[0] > 10 && en_duo_n[1] > 10 && en_duo_n[0] < 4 * en_duo_n[1] && en_duo_n[1] < 4 * en_duo_n[0],
              "test_duo_dialogue: Tavern, %d and %d notes", en_duo_n[0], en_duo_n[1]);
    }
    /* (DUNGEONQUEST T4) the figures as they play: every adventure with sequences, 6 minutes (Arc 100: its sections
     * come round): every note on the eighths, in Emerge and (the Sequence) the Bridge on the beats (but the répons, in
     * the Lead's rhythm, and its repeats: 5% at most; a section's first two bars, the last one's echoes, left out);
     * the lengths the recipe's, never moved */
    {
        int a, k;
        for (a = 0; a < EN_NPIECES; a++) {
            int16_t pp[P_NPARAMS];
            uint16_t pl;
            int moved = 0;
            en_piece(a, pp, &pl);
            if (!pp[P_SEQ] && !pp[P_SEQ2])
                continue;
            fresh();
            piece(a);
            en_set(P_ARC, 100);
            cap_bar = pp[P_METER] ? 12 : 16, cap_beat = pp[P_METER] == 2 ? 6 : 4;
            fg_n = fg_odd = fg_sn = fg_soff = fg_bn = 0;
            fg_cap = 1;
            en_play(1);
            for (k = 0; k < 360; k++) {
                run(1.0f);
                moved += (pp[P_SEQ] && en_seq_len[0] != pp[P_SEQLEN]) || (pp[P_SEQ2] && en_seq_len[1] != pp[P_SEQ2LEN]);
            }
            fg_cap = 0;
            printf("  figures %-11s %4d notes, %d off the eighths; Emerge and Bridge %d, %d off the beats (Bridge %d)\n",
                   en_piece_name(a), fg_n, fg_odd, fg_sn, fg_soff, fg_bn);
            CHECK(fg_n > 200 && fg_odd * 50 <= fg_n && fg_sn > 0 && fg_soff * 16 <= fg_sn && !moved     /* (6%, was 5%: 2026-12-10, the Lead's contours, the répons in its rhythm) */,
                  "test_figures %s: %d of %d off the eighths, %d of %d off the beats, length moved %d", en_piece_name(a),
                  fg_odd, fg_n, fg_soff, fg_sn, moved);
        }
        cap_bar = 16, cap_beat = 4;
    }
    /* (DUNGEONQUEST, 2026-12-10) Tape, the cassette's patina: on Crypts at 100 the level within 1.5 dB of 0 and the
     * peaks lower (the saturation); every recipe's own between 10 and 45, its range 0..100; the hiss alone (every
     * layer at 0) about -50 dBFS at 100 while playing, and silent stopped */
    {
        float lv[2], pk[2];
        int k, okr = 1;
        for (k = 0; k < EN_NPIECES; k++) {
            int16_t pp[P_NPARAMS];
            uint16_t pl;
            en_piece(k, pp, &pl);
            okr &= pp[P_TAPE] >= 10 && pp[P_TAPE] <= 45;
        }
        CHECK(okr && en_param_info(P_TAPE)->lo == 0 && en_param_info(P_TAPE)->hi == 100, "test_tape: recipes 10..45");
        for (k = 0; k < 2; k++) {
            fresh();
            piece(0);
            en_set(P_TAPE, k ? 100 : 0);
            en_play(1);
            run(20.0f);
            peak = 0.0f, sum2 = 0.0f;
            run(10.0f);
            pk[k] = peak, lv[k] = 10.0f * log10f(sum2 / (10.0f * 44100.0f * 2.0f) + 1e-12f);
        }
        printf("  tape Crypts: 0 %.1f dB peak %.3f, 100 %.1f dB peak %.3f\n", (double)lv[0], (double)pk[0], (double)lv[1],
               (double)pk[1]);
        CHECK(fabsf(lv[1] - lv[0]) < 1.5f && pk[1] < pk[0], "test_tape: Tape 100 %+.1f dB, peak %.3f over %.3f",
              (double)(lv[1] - lv[0]), (double)pk[1], (double)pk[0]);
        fresh();
        piece(0);
        en_set(P_CHORD, 0), en_set(P_SEQ, 0), en_set(P_SEQ2, 0), en_set(P_LEAD, 0), en_set(P_DRUMS, 0);
        en_set(P_CRACKLE, 0), en_set(P_TAPE, 100);
        en_play(1);
        run(3.0f);
        peak = 0.0f, sum2 = 0.0f;
        run(5.0f);
        lv[0] = 10.0f * log10f(sum2 / (5.0f * 44100.0f * 2.0f) + 1e-12f);
        en_play(0);
        run(3.0f);
        peak = 0.0f;
        run(2.0f);
        printf("  tape hiss: %.1f dBFS playing, peak %.6f stopped\n", (double)lv[0], (double)peak);
        CHECK(lv[0] > -54.0f && lv[0] < -46.0f && peak < 1e-4f, "test_tape: hiss %.1f dBFS, stopped peak %.6f",
              (double)lv[0], (double)peak);
    }
    /* (DUNGEONQUEST, 2026-12-16) the Lead's Drive: 0 in every recipe, its range 0..100; the Lead alone on Crypts (the
     * Horn, held) and Bivouac (the Lute, plucked), at 100 its level within 2.5 dB of 0 and its crest lower (clipped) */
    {
        int k, a, okr = 1;
        for (k = 0; k < EN_NPIECES; k++) {
            int16_t pp[P_NPARAMS];
            uint16_t pl;
            en_piece(k, pp, &pl);
            okr &= pp[P_LDRIVE] == 0;
        }
        CHECK(okr && en_param_info(P_LDRIVE)->lo == 0 && en_param_info(P_LDRIVE)->hi == 100, "test_drive: recipes 0");
        for (a = 0; a < 3; a += 2) {
            float lv[2], cr[2];
            for (k = 0; k < 2; k++) {
                fresh();
                piece(a);
                en_set(P_LDRIVE, k ? 100 : 0);
                en_mute(0xFFu & ~(uint32_t)EN_M_BASS);
                en_play(1);
                run(10.0f);
                peak = 0.0f, sum2 = 0.0f;
                run(40.0f);
                lv[k] = 10.0f * log10f(sum2 / (40.0f * 44100.0f * 2.0f) + 1e-12f);
                cr[k] = 20.0f * log10f(peak + 1e-9f) - lv[k];
            }
            printf("  drive %-8s Lead alone: 0 %.1f dB crest %.1f, 100 %+.1f dB crest %.1f\n", en_piece_name(a), (double)lv[0],
                   (double)cr[0], (double)(lv[1] - lv[0]), (double)cr[1]);
            CHECK(fabsf(lv[1] - lv[0]) < 2.5f && cr[1] < cr[0] - 0.3f, "test_drive %s: %+.1f dB, crest %.1f over %.1f",
                  en_piece_name(a), (double)(lv[1] - lv[0]), (double)cr[1], (double)cr[0]);
        }
    }
    printf(fails ? "dq: %d FAILED\n" : "dq: ok\n", fails);
    return fails != 0;
}
