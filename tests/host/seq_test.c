/* SPDX-License-Identifier: GPL-3.0-only */
/* The sequencer core on the host: the pattern and its playback order. */
#include <stdio.h>
#include <string.h>
#include "seq.h"

static int fails, checks;
#define CHECK(c, ...)                                                                                              \
    do {                                                                                                           \
        checks++;                                                                                                  \
        if (!(c)) {                                                                                                \
            printf("FAIL %s:%d: ", __FILE__, __LINE__);                                                            \
            printf(__VA_ARGS__);                                                                                   \
            printf("\n");                                                                                          \
            fails++;                                                                                               \
        }                                                                                                          \
    } while (0)

static seq_t mk(int len, unsigned skip)
{
    seq_t s;
    memset(&s, 0, sizeof s);
    s.len = (uint8_t)len;
    s.base_len = (uint8_t)len;
    s.skip = (uint16_t)skip;
    s.gate = 0xFFFFu;
    return s;
}

/* walk n calls from 0, compare to the expected order */
static void walk(const seq_t *s, const int *want, int n, const char *what)
{
    int pos = 0, i;
    for (i = 0; i < n; i++) {
        CHECK(pos == want[i], "%s: call %d gave %d, wanted %d", what, i, pos, want[i]);
        pos = seq_next(s, pos);
    }
}

static void test_next_wraps(void)
{
    seq_t s = mk(8, 0);
    CHECK(seq_next(&s, 7) == 0, "7 wraps to 0");
    CHECK(seq_next(&s, 3) == 4, "3 goes to 4");
    CHECK(seq_cycle(&s) == 8, "cycle 8");
}

static void test_next_return_point(void)
{
    static const int w[12] = {0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5};
    seq_t s = mk(6, 0);
    walk(&s, w, 12, "len 6");
}

static void test_next_skips(void)
{
    static const int w[7] = {0, 1, 3, 4, 6, 7, 0};
    seq_t s = mk(8, (1u << 2) | (1u << 5));
    walk(&s, w, 7, "skips");
    CHECK(seq_cycle(&s) == 6, "cycle 6, got %d", seq_cycle(&s));
}

static void test_next_all_skipped(void)
{
    seq_t s = mk(4, 0x000Fu), t = mk(1, 0);
    CHECK(seq_next(&s, 1) == 1, "all skipped: stay put");
    CHECK(seq_cycle(&s) == 0, "all skipped: cycle 0");
    CHECK(seq_next(&t, 0) == 0, "len 1: stays at 0");
}

static void test_next_pos_beyond_len(void)
{
    seq_t s = mk(8, 0);
    s.len = 5;
    CHECK(seq_next(&s, 7) == 0, "pos past len goes to 0");
    s.skip = 1u;
    CHECK(seq_next(&s, 7) == 1, "pos past len, 0 skipped: goes to 1");
    CHECK(seq_cycle(&s) == 4, "cycle ignores skips above len");
}

/* (DUNGEONQUEST T4) the figures: every family, metre and length */
static const int FB[3][2] = {{8, 2}, {6, 2}, {6, 3}};   /* (four-four, three-four, six-eight: eighths a bar, a beat) */
static seq_t fig(uint32_t seed, int fam, int ns, int m, int len)
{
    uint32_t rng = seed;
    seq_t s;
    memset(&s, 0xA5, sizeof s);
    seq_figure(&s, &rng, fam, ns, FB[m][0], FB[m][1], len);
    return s;
}

static void test_fig_shape(void)
{
    static const int lens[5] = {6, 8, 12, 16, 3};
    int f, m, k, i;
    uint32_t seed;
    for (f = 0; f < SEQ_NFIG; f++)
        for (m = 0; m < 3; m++)
            for (k = 0; k < 5; k++)
                for (seed = 1; seed <= 20; seed++) {
                    const int len = lens[k], bar = FB[m][0];
                    seq_t s = fig(seed, f, 7, m, len);
                    CHECK(s.len == len && s.base_len == len, "fam %d len %d: len %d", f, len, s.len);
                    CHECK(s.gate & 1u && s.deg[0] == 0, "fam %d: the root first", f);
                    CHECK(s.oct == 0 && s.skip == 0, "fam %d: no octave, no skip", f);
                    CHECK((s.gate >> len) == 0, "fam %d: no gate past len", f);
                    for (i = 0; i < len; i++) {
                        CHECK(((s.acc >> i) & 1u) == (i % bar == 0), "fam %d m %d: accent at %d", f, m, i);
                        if (i % bar == 0)
                            CHECK((s.gate >> i) & 1u, "fam %d m %d: a bar's first step plays (%d)", f, m, i);
                        if ((s.gate >> i) & 1u)
                            CHECK(s.deg[i] >= 0 && s.deg[i] <= 9, "fam %d: deg %d at %d", f, s.deg[i], i);
                    }
                }
}

static void test_fig_tones(void)                 /* the chord's tones, a step between now and then */
{
    int f, m, i, n = 0, ch = 0;
    uint32_t seed;
    for (f = 0; f < SEQ_NFIG; f++)
        for (m = 0; m < 3; m++)
            for (seed = 1; seed <= 50; seed++) {
                seq_t s = fig(seed, f, 7, m, 16);
                for (i = 0; i < 16; i++)
                    if ((s.gate >> i) & 1u) {
                        const int d = s.deg[i];
                        n++;
                        ch += d == 0 || d == 2 || d == 4 || d == 7 || d == 9;
                        if (f != SEQ_GROUND)
                            CHECK(d != 6 && d != 8, "fam %d: deg %d (a 7th, a 9th)", f, d);
                    }
            }
    CHECK(ch * 10 >= n * 7, "chord tones %d of %d", ch, n);
    for (m = 0; m < 3; m++)                      /* the bass: root and fifth only */
        for (seed = 1; seed <= 50; seed++) {
            seq_t s = fig(seed, SEQ_FIFTHS, 7, m, 12), p = fig(seed, SEQ_PEDAL, 7, m, 12);
            for (i = 0; i < 12; i++) {
                if ((s.gate >> i) & 1u)
                    CHECK(s.deg[i] == 0 || s.deg[i] == 4, "fifths: deg %d", s.deg[i]);
                if ((p.gate >> i) & 1u)
                    CHECK(p.deg[i] == 0, "pedal: deg %d", p.deg[i]);
            }
        }
}

static void test_fig_ground(void)               /* by steps, the same each bar */
{
    int m, i;
    uint32_t seed;
    for (m = 0; m < 3; m++)
        for (seed = 1; seed <= 100; seed++) {
            const int bar = FB[m][0];
            seq_t s = fig(seed, SEQ_GROUND, 7, m, 2 * bar);
            int last = -1;
            for (i = 0; i < bar; i++) {
                CHECK(((s.gate >> i) & 1u) == ((s.gate >> (i + bar)) & 1u) && s.deg[i] == s.deg[i + bar],
                      "ground m %d seed %u: bar 2 differs at %d", m, (unsigned)seed, i);
                if ((s.gate >> i) & 1u) {
                    if (last >= 0)
                        CHECK(s.deg[i] - last <= 1 && last - s.deg[i] <= 1, "ground: a leap %d -> %d", last, s.deg[i]);
                    CHECK(s.deg[i] >= 0 && s.deg[i] <= 5, "ground: deg %d", s.deg[i]);
                    last = s.deg[i];
                }
            }
        }
}

static void test_fig_small_scales(void)
{
    static const int ns[5] = {1, 2, 3, 5, 12};
    int k, f, i;
    for (k = 0; k < 5; k++)
        for (f = 0; f < SEQ_NFIG; f++) {
            seq_t s = fig(3, f, ns[k], 0, 16);
            for (i = 0; i < 16; i++)
                if ((s.gate >> i) & 1u)
                    CHECK(s.deg[i] >= 0 && s.deg[i] <= 2 * ns[k] + 2, "nscale %d fam %d: deg %d", ns[k], f, s.deg[i]);
        }
}

static void test_fig_deterministic(void)
{
    uint32_t r1 = 1234, r2 = 1234;
    seq_t a, b;
    memset(&a, 0, sizeof a);
    memset(&b, 0, sizeof b);
    seq_figure(&a, &r1, SEQ_ARCH, 7, 8, 2, 16);
    seq_figure(&b, &r2, SEQ_ARCH, 7, 8, 2, 16);
    CHECK(memcmp(&a, &b, sizeof a) == 0, "same seed, same figure");
    CHECK(r1 == r2, "same seed, same rng after");
    CHECK(seq_rand(&r1) != 0, "rand never 0");
    {
        uint32_t z = 0;
        CHECK(seq_rand(&z) != 0 && z != 0, "zero seed is seeded");
    }
}

static void test_fvary(void)                     /* a note turned, nothing else; near home */
{
    int f, i, k, turned = 0;
    for (f = 0; f < SEQ_NFIG; f++) {
        uint32_t rng = 77u + (uint32_t)f;
        seq_t s = fig(9, f, 7, 0, 16), o = s, st = s;
        for (i = 0; i < 1000; i++)
            seq_fvary(&st, &rng, 7, 0, 0, 8);
        CHECK(memcmp(&st, &o, sizeof st) == 0, "fam %d: motion 0 evolve 0 changes nothing", f);
        for (i = 0; i < 2000; i++) {
            seq_t was = s;
            seq_fvary(&s, &rng, 7, 100, 100, 8);
            CHECK(s.gate == o.gate && s.acc == o.acc && s.oct == o.oct && s.skip == o.skip && s.len == o.len,
                  "fam %d: only notes move", f);
            CHECK(s.deg[0] == 0 && s.deg[8] == o.deg[8], "fam %d: a bar's first note kept", f);
            for (k = 0; k < 16; k++)
                if ((s.gate >> k) & 1u)
                    CHECK(s.deg[k] >= 0 && s.deg[k] <= 9, "fam %d: deg %d", f, s.deg[k]);
            turned += memcmp(was.deg, s.deg, sizeof s.deg) != 0;
        }
    }
    CHECK(turned >= 2000, "notes turned in %d of %d calls", turned, 2000 * SEQ_NFIG);
}

/* pitch: D minor (Aeolian) at root_note 50 */
static const int aeo[7] = {0, 2, 3, 5, 7, 8, 10};
static const int pent[5] = {0, 2, 4, 7, 9};

static int in_scale(int semis, const int *st, int n)
{
    int k, pc = ((semis % 12) + 12) % 12;
    for (k = 0; k < n; k++)
        if (st[k] == pc)
            return 1;
    return 0;
}

static void test_pitch_root(void)
{
    seq_t s = mk(8, 0);
    s.deg[0] = 0;
    s.deg[1] = 7;
    s.deg[2] = 2;
    s.deg[3] = 14;
    s.oct = 1u << 2;
    CHECK(seq_pitch(&s, 0, aeo, 7, 50, 1, 0) == 50, "deg 0 is the root");
    CHECK(seq_pitch(&s, 1, aeo, 7, 50, 1, 0) == 62, "deg 7 is the octave");
    CHECK(seq_pitch(&s, 2, aeo, 7, 50, 1, 0) == 50 + 3 + 12, "deg 2 + oct bit");
    CHECK(seq_pitch(&s, 3, aeo, 7, 50, 1, 0) == 74, "deg 14: two octaves");
    CHECK(seq_pitch(&s, 0, NULL, 7, 50, 1, 5) == 50, "no scale: root");
    CHECK(seq_pitch(&s, 1, aeo, 0, 50, 0, 5) == 50, "nscale 0: root");
}

static void test_pitch_parallel(void)
{
    uint32_t rng = 8;
    seq_t s;
    int i;
    memset(&s, 0, sizeof s);
    seq_figure(&s, &rng, SEQ_ARCH, 7, 8, 2, 16);
    for (i = 0; i < 16; i++)
        CHECK(seq_pitch(&s, i, aeo, 7, 50, 1, 5) == seq_pitch(&s, i, aeo, 7, 50, 1, 0) + 5, "step %d: +5", i);
}

static void test_pitch_diatonic(void)
{
    int off, n, i;
    uint32_t seed;
    seq_t t = mk(4, 0);
    for (n = 0; n < 2; n++)
        for (off = 0; off < 12; off++)
            for (seed = 1; seed <= 20; seed++) {
                uint32_t rng = seed;
                seq_t s;
                const int *st = n ? pent : aeo;
                int ns = n ? 5 : 7;
                memset(&s, 0, sizeof s);
                seq_figure(&s, &rng, (int)(seed % SEQ_NFIG), ns, 8, 2, 16);
                for (i = 0; i < 16; i++)
                    CHECK(in_scale(seq_pitch(&s, i, st, ns, 50, 0, off) - 50, st, ns),
                          "nscale %d off %d step %d: out of scale", ns, off, i);
            }
    t.deg[0] = 0;
    t.deg[1] = 2;
    CHECK(seq_pitch(&t, 0, aeo, 7, 50, 0, 3) == 53, "off 3 = degree 2: root -> 53");
    CHECK(seq_pitch(&t, 1, aeo, 7, 50, 0, 3) == 57, "off 3, deg 2 -> degree 4 -> 57");
    CHECK(seq_pitch(&t, 0, aeo, 7, 50, 0, 4) == 53, "off 4 not in scale: nearest below, 53");
    CHECK(seq_pitch(&t, 0, pent, 5, 50, 0, 5) == 54, "pentatonic off 5: nearest below is 4, 54");
    CHECK(seq_pitch(&t, 0, aeo, 7, 50, 0, 12 + 7) == 50 + 12 + 7, "off 19: an octave plus the fifth");
    CHECK(seq_pitch(&t, 0, aeo, 7, 50, 0, 0) == 50, "off 0 unchanged");
}

static void test_hist_taps(void)
{
    seq_hist_t h;
    int i, vel = -1;
    seq_hist_clear(&h);
    CHECK(seq_tap(&h, 3, &vel) == -1 && vel == 0, "cleared: none");
    for (i = 0; i < 8; i++)
        seq_hist_push(&h, 60 + i, 100 + i);
    CHECK(seq_tap(&h, 3, &vel) == 65 && vel == 105, "tap 3 is 65, got vel %d", vel);
    CHECK(seq_tap(&h, 4, NULL) == 64, "tap 4 is 64");
    CHECK(seq_tap(&h, 1, NULL) == 67 && seq_tap(&h, 8, NULL) == 60, "tap 1 latest, tap 8 oldest");
    CHECK(seq_tap(&h, 0, &vel) == -1 && vel == 0, "dt 0: none");
    CHECK(seq_tap(&h, 9, &vel) == -1, "dt 9: none");
    seq_hist_push(&h, -1, 0);
    CHECK(seq_tap(&h, 1, NULL) == -1 && seq_tap(&h, 2, NULL) == 67, "a rest is -1, ring wraps");
    seq_hist_clear(&h);
    CHECK(seq_tap(&h, 3, NULL) == -1, "after clear: none");
    for (i = 0; i < 16; i++)                     /* a bar back: the repeats' longest time */
        seq_hist_push(&h, 60 + i, 100);
    CHECK(seq_tap(&h, 16, NULL) == 60 && seq_tap(&h, 12, NULL) == 64, "tap 16 is a bar back (60)");
    CHECK(seq_tap(&h, 17, &vel) == -1 && vel == 0, "dt 17: none");
}

int main(void)
{
    test_next_wraps();
    test_next_return_point();
    test_next_skips();
    test_next_all_skipped();
    test_next_pos_beyond_len();
    test_fig_shape();
    test_fig_tones();
    test_fig_ground();
    test_fig_small_scales();
    test_fig_deterministic();
    test_fvary();
    test_pitch_root();
    test_pitch_parallel();
    test_pitch_diatonic();
    test_hist_taps();
    printf("seq: %d checks, %d failed\n", checks, fails);
    return fails ? 1 : 0;
}
