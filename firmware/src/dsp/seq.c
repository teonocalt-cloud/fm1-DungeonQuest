/* SPDX-License-Identifier: GPL-3.0-only */
/* The sequencer's pattern order (seq.h). Included by amb.c, so one compilation unit; also builds alone. */
#include "seq.h"
#include <stdint.h>
#if defined(__has_include) && __has_include(<string.h>)
#include <string.h>
#else                                            /* (the device: freestanding, firmware/src/libc.c's own) */
void *memset(void *d, int c, unsigned n);
#endif

/* the next playing position after pos: on to the return point and round, past the skipped steps.
 * a pos past the return point (it was just shortened) goes back to the top; all skipped: stay put */
int seq_next(const seq_t *s, int pos)
{
    int len = s->len, from = pos, i;
    if (len < 1)
        return 0;
    if (from >= len || from < 0)
        from = len - 1;
    for (i = 1; i <= len; i++) {
        int p = (from + i) % len;
        if (!((s->skip >> p) & 1u))
            return p;
    }
    return pos;
}

/* positions in one pass */
int seq_cycle(const seq_t *s)
{
    int n = 0, i;
    for (i = 0; i < s->len && i < SEQ_MAX; i++)
        n += !((s->skip >> i) & 1u);
    return n;
}

/* xorshift32; a zero state is seeded first so it never sticks */
uint32_t seq_rand(uint32_t *rng)
{
    uint32_t x = *rng;
    if (x == 0)
        x = 0x9E3779B9u;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *rng = x;
    return x;
}

/* (DUNGEONQUEST T4, 2026-12-09) the figures, in the Berlin patterns' place (root-fifth-octave drawn at random over the
 * grid, octave jumps, lengths across the bar: Rubycon's): medieval ones, on the eighths, a bar (or two) long, the bar's
 * first step accented. Each a row of the scale's degrees over the chord's root (seq_pitch moves it with the chord):
 * r the root, s the 2nd, t the 3rd, q the 4th, f the 5th, n the 6th, o the octave, x the 10th; '-' a rest.
 *   ARCH    the harp's slow arpeggio, rising and falling over the chord's tones, a step between now and then
 *   DRONE   the drone danced: the root and the fifth struck in a dance's cell, a neighbour at the bar's end
 *   GROUND  a short ostinato (a ground): a few notes by steps, the same each bar, in a rhythm of the metre
 *   FIFTHS  the bass in fifths, on the beats
 *   PEDAL   the root held, struck at the bar
 *   LOWARP  a low arpeggio in quarters
 * Four-four: 8 eighths a bar; three-four and six-eight 6 (beat: 2 eighths, or 3 in six-eight) */
static const char *const FG44[SEQ_NFIG][4] = {
    {"rfoxoftf", "rtfofts-", "rfotfo-f", "rf-ofxo-"},
    {"r-rfr-rf", "r-rfr-fn", "r-f-r-fn", 0},
    {"x-xxx-x-", "x-x-x-xx", "xxx-x-x-", 0},
    {"r---f---", "r-f-r-f-", "r---r-f-", 0},
    {"r-------", "r---r---", 0, 0},
    {"r-f-o-f-", "r-t-f-o-", 0, 0}};
static const char *const FG34[SEQ_NFIG][4] = {   /* (three-four: three beats of 2) */
    {"rfoxof", "rtfoft", "rfotfs", "rf-of-"},
    {"r-f-f-", "r-r-fn", 0, 0},
    {"x-xxx-", "x-x-xx", 0, 0},
    {"r-f-f-", "r---f-", 0, 0},
    {"r-----", "r---r-", 0, 0},
    {"r-f-o-", "r-t-f-", 0, 0}};
static const char *const FG68[SEQ_NFIG][4] = {   /* (six-eight: two beats of 3, long-short) */
    {"rfoxof", "rtfoft", "rfotfs", "rf-of-"},
    {"r-rf-f", "r-ff-n", "r-ro-f", 0},
    {"x-xx-x", "xx-x-x", 0, 0},
    {"r--f--", "r-rf-f", 0, 0},
    {"r-----", "r--r--", 0, 0},
    {"r-fo-f", "r-tf-o", 0, 0}};

static void fig_tones(int nscale, int *t)        /* the degrees of r s t q f n o x */
{
    const int fi = nscale < 3 ? nscale : (nscale * 7 + 6) / 12, th = nscale >= 6 ? 2 : nscale >= 3 ? 1 : 0;
    t[0] = 0;
    t[1] = th > 1 ? 1 : th;
    t[2] = th;
    t[3] = fi > 1 ? fi - 1 : fi;
    t[4] = fi;
    t[5] = fi + 1 < nscale ? fi + 1 : fi;
    t[6] = nscale;
    t[7] = nscale + th;
}
static int fig_deg(char c, const int *t)         /* a row's letter, its degree; -1: a rest */
{
    switch (c) {
    case 'r': return t[0];
    case 's': return t[1];
    case 't': return t[2];
    case 'q': return t[3];
    case 'f': return t[4];
    case 'n': return t[5];
    case 'o': return t[6];
    case 'x': return t[7];
    default: return -1;
    }
}
static const char *fig_row(int fam, int bar, int beat, uint32_t *rng, const char *not)   /* a bar's row, drawn */
{
    const char *const *r = bar == 8 ? FG44[fam] : beat == 3 ? FG68[fam] : FG34[fam];
    int n = 0, k;
    while (n < 4 && r[n])
        n++;
    k = (int)(seq_rand(rng) % (uint32_t)n);
    if (n > 1 && r[k] == not)                    /* (a second bar: another row) */
        k = (k + 1) % n;
    return r[k];
}

void seq_figure(seq_t *s, uint32_t *rng, int fam, int nscale, int bar, int beat, int len)
{
    int t[8], i, d = 0, top;
    const char *row = 0, *first = 0;
    int8_t gd[12];                               /* (the ground's notes, by its row's place) */
    if (nscale < 1)
        nscale = 1;
    if (nscale > 12)
        nscale = 12;
    if (fam < 0 || fam >= SEQ_NFIG)
        fam = SEQ_ARCH;
    if (bar != 6)
        bar = 8;
    if (len < 1)
        len = 1;
    if (len > SEQ_MAX)
        len = SEQ_MAX;
    memset(s, 0, sizeof *s);
    s->len = s->base_len = (uint8_t)len;
    fig_tones(nscale, t);
    top = t[5];
    for (i = 0; i < len; i++) {
        const int p = i % bar;
        if (!p) {                                /* a bar: its row (the ground's: the first bar's, every bar) */
            if (fam == SEQ_GROUND && first)
                row = first;
            else {
                row = fig_row(fam, bar, beat, rng, first);
                if (!first)
                    first = row;
            }
            if (fam == SEQ_GROUND && row == first && i == 0) {   /* the ground's notes: from the root, by steps */
                int k;
                d = 0;
                for (k = 0; k < bar; k++) {
                    if (row[k] != 'x')
                        continue;
                    if (k) {
                        const uint32_t u = seq_rand(rng) % 6u;
                        d += u < 3u ? 1 : u < 5u ? -1 : 0;
                        if (d < 0)
                            d = 1;
                        if (d > top)
                            d = top - 1;
                    }
                    gd[k] = (int8_t)d;
                }
            }
            s->acc |= (uint16_t)(1u << i);
        }
        if (row[p] == '-')
            continue;
        s->gate |= (uint16_t)(1u << i);
        s->deg[i] = (int8_t)(fam == SEQ_GROUND ? gd[p] : fig_deg(row[p], t));
    }
    s->deg[0] = 0;                               /* (the root first, always) */
    s->gate |= 1u;
}

/* the figure played on (at most once per 4 bars): now and then (Motion) one note other than a bar's first turned to
 * its neighbour, a chord tone's to the step above or below, a step's back to the nearest chord tone (so it wanders
 * and comes home, never far); rarely (Evolve) a second one. Never a step's place, a rest, a length or an octave */
static int fig_chordy(int d, const int *t) { return d == t[0] || d == t[2] || d == t[4] || d == t[6] || d == t[7]; }
static void fig_turn(seq_t *s, uint32_t *rng, int nscale, int bar)
{
    int cand[SEQ_MAX], n = 0, i, t[8], d;
    fig_tones(nscale, t);
    for (i = 1; i < s->len && i < SEQ_MAX; i++)
        if ((s->gate >> i & 1u) && i % bar)
            cand[n++] = i;
    if (!n)
        return;
    i = cand[seq_rand(rng) % (uint32_t)n];
    d = s->deg[i];
    if (fig_chordy(d, t))
        d += (seq_rand(rng) & 1u) && d > 0 ? -1 : 1;
    else
        d += fig_chordy(d - 1, t) ? -1 : 1;
    if (d < 0)
        d = 0;
    if (d > t[7])
        d = t[7];
    s->deg[i] = (int8_t)d;
}
void seq_fvary(seq_t *s, uint32_t *rng, int nscale, int motion, int evolve, int bar)
{
    if (nscale < 1)
        nscale = 1;
    if (bar != 6)
        bar = 8;
    if (motion > 0 && seq_rand(rng) % 200u < (uint32_t)motion)
        fig_turn(s, rng, nscale, bar);
    if (evolve > 0 && seq_rand(rng) % 800u < (uint32_t)evolve)
        fig_turn(s, rng, nscale, bar);
}

/* the note of scale degree d (0 up, past nscale climbs the octaves) */
static int seq_degnote(const int *steps, int nscale, int d, int root_note)
{
    if (d < 0)
        d = 0;
    return root_note + 12 * (d / nscale) + steps[d % nscale];
}

int seq_pitch(const seq_t *s, int i, const int *steps, int nscale, int root_note, int parallel, int chord_off)
{
    int d = s->deg[i], up = ((s->oct >> i) & 1u) ? 12 : 0, k, j;
    if (!steps || nscale < 1)
        return root_note;
    if (parallel)
        return seq_degnote(steps, nscale, d, root_note) + up + chord_off;
    /* the chord root's scale degree: the scale step at or just below its pitch class */
    for (k = 0, j = 0; j < nscale; j++)
        if (steps[j] <= chord_off % 12)
            k = j;
    return seq_degnote(steps, nscale, d + k, root_note) + up + 12 * (chord_off / 12);
}

void seq_hist_clear(seq_hist_t *h)
{
    int i;
    for (i = 0; i < SEQ_HIST; i++) {
        h->note[i] = -1;
        h->vel[i] = 0;
    }
    h->pos = 0;
}

void seq_hist_push(seq_hist_t *h, int note, int vel)
{
    h->note[h->pos] = (int16_t)note;
    h->vel[h->pos] = (uint8_t)vel;
    h->pos = (uint8_t)((h->pos + 1u) % SEQ_HIST);
}

int seq_tap(const seq_hist_t *h, int dt, int *vel)
{
    int idx;
    if (dt < 1 || dt > SEQ_HIST) {
        if (vel)
            *vel = 0;
        return -1;
    }
    idx = (h->pos - dt + SEQ_HIST) % SEQ_HIST;
    if (vel)
        *vel = h->note[idx] < 0 ? 0 : h->vel[idx];
    return h->note[idx];
}
