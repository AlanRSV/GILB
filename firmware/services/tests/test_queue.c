/*
 * test_queue.c -- the play queue (queue.c) and the long lists' order (play_order.h): with Shuffle no track
 * plays twice before every one was played, whatever the length, the source and how far the engine reads
 * ahead; Shuffle and Repeat turned on and off while a track plays keep that track.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "queue.h"
#include "config.h"
#include "dirlist.h"
#include "play_order.h"

config_t g_cfg;
static int s_bad, s_checks;
#define CHECK(c, ...) do { s_checks++; if (!(c)) { if (s_bad++ < 20) { printf("line %d: ", __LINE__); \
        printf(__VA_ARGS__); printf("\n"); } } } while (0)

/* ---- mocks: a folder of G.n files, or a tree of them (a folder of 7 files, 3 subfolders of the rest) */
static struct { int n, page, tree; } G;
static struct { fs_ref_t ref; int dir; } s_dl[DL_MAX];
static int s_dn;
uint8_t g_dl_gen;
uint32_t time_us(void) { static uint32_t t = 7; return t += 1237; }
uint32_t time_ms(void) { return time_us() / 1000u; }
void log_printf(const char *f, ...) { (void)f; }
const char *player_source(void) { return "/x"; }
static void ent(int id, int dir)
{
    memset(&s_dl[s_dn], 0, sizeof s_dl[0]);
    s_dl[s_dn].ref.clus = (uint32_t)id;
    s_dl[s_dn++].dir = dir;
}
int dirlist_load(const char *path, const fs_ref_t *dir, int skip, int *more)
{
    int lo = 0, hi = G.n, nd = 0, all, k = G.tree ? 7 : 0;

    if (G.tree && path)
        hi = k, nd = 3;                      /* the root: 7 files, then folders 1..3 */
    else if (G.tree) {
        int d = (int)dir->clus - 100000, w = (G.n - k + 2) / 3;

        lo = k + (d - 1) * w;
        hi = d == 3 ? G.n : lo + w;
    }
    all = hi - lo + nd;
    s_dn = 0;
    for (int i = skip; i < all && s_dn < G.page; i++)
        i < nd ? ent(100001 + i, 1) : ent(lo + i - nd, 0);
    *more = skip + s_dn < all;
    return s_dn;
}
const fs_ref_t *dirlist_ref(int i) { return &s_dl[i].ref; }
int dirlist_is_dir(int i) { return s_dl[i].dir; }
int dirlist_kind_at(int i) { (void)i; return DL_FLAC; }
int dirlist_kind(const char *n) { (void)n; return DL_FLAC; }
int queue_fill(const char *path, const fs_ref_t *folder, const fs_ref_t *start);
int ap_queue_fill(const char *p, const fs_ref_t *f, const fs_ref_t *s) { return queue_fill(p, f, s); }
static uint8_t s_file[32768];                /* QUEUE.BIN */
static unsigned long s_flen, s_fpos;
long fs_read(fs_file_t *f, void *b, unsigned long n)
{
    (void)f;
    if (n > s_flen - s_fpos)
        n = s_flen - s_fpos;
    memcpy(b, s_file + s_fpos, n);
    s_fpos += n;
    return (long)n;
}
long fs_write(fs_file_t *f, const void *b, unsigned long n)
{
    (void)f;
    if (s_flen + n > sizeof s_file)
        return -1;
    memcpy(s_file + s_flen, b, n);
    s_flen += n;
    return (long)n;
}
fs_file_t *fs_open_read(const char *p) { (void)p; s_fpos = 0; return (fs_file_t *)s_file; }
fs_file_t *fs_open_write(const char *p) { (void)p; s_flen = 0; return (fs_file_t *)s_file; }
int fs_close(fs_file_t *f) { (void)f; return 0; }
long npx_queue(int op);
int fs_ref_check(const fs_ref_t *r) { (void)r; return 0; }
int player_get_state(void) { return 0; }
long player_get_position_ms(void) { return 0; }
int player_src_get(char *o, unsigned long n) { (void)o; (void)n; return 0; }
void player_src_set(const char *s, int t) { (void)s; (void)t; }

/* the library's list: ui/lib_ui.c play_at and lib_ui_more */
lib_play_t g_lib_play;
#define s_o  g_lib_play.o
#define s_ln g_lib_play.n
static int get(int i, fs_ref_t *r, int *kind)
{
    memset(r, 0, sizeof *r);
    r->clus = order_row(&s_o, (uint32_t)i);
    *kind = DL_FLAC;
    return 0;
}
int ap_lib_more(int anchor)
{
    uint32_t to;

    if (anchor) {
        uint32_t i = (uint32_t)queue_count() - 1u;

        order_anchor(&s_o, i, order_row(&s_o, i), g_cfg.shuffle ? queue_rnd() | 1u : 0u);
        s_ln = i + 1u;
    }
    to = order_end(&s_o, (uint32_t)s_ln - 1u);
    if (to > (uint32_t)s_ln + Q_MAX || g_cfg.repeat == Q_REP_ALL)
        to = (uint32_t)s_ln + Q_MAX;
    s_ln = (uint32_t)queue_add_list((int)s_ln, (int)to, get);
    return 1;
}
static void lib_play(int n, int at)
{
    memset(&s_o, 0, sizeof s_o);
    s_o.total = (uint32_t)n;
    s_ln = n < Q_MAX ? n : Q_MAX;
    if (n > Q_MAX && g_cfg.shuffle) {
        order_anchor(&s_o, 0, (uint32_t)at, queue_rnd() | 1u);
        at = 0;
    } else if (n > Q_MAX) {
        s_o.off = at > 50 ? (uint32_t)at - 50u : 0u;
        if (s_o.off + Q_MAX > s_o.total)
            s_o.off = s_o.total - Q_MAX;
        at -= (int)s_o.off;
    }
    queue_from_list((int)s_ln, at, get, n > Q_MAX ? QC_MIX : QC_NONE);
}

/* ---- the engine: tracks handed out up to `ahead` before they are heard ---- */
static struct { int pos, id; } s_eng[4];
static int s_en, s_ahead;
void audio_map(int (*f)(int)) { for (int i = 0; i < 4; i++) s_eng[i].pos = f(s_eng[i].pos); }
static int take(void)
{
    fs_ref_t r;
    int kind, pos;

    if (queue_take(&r, &kind, &pos))
        return 0;
    s_eng[s_en].pos = pos;
    s_eng[s_en++].id = (int)r.clus;
    return 1;
}
static int play(int pos)                     /* audio_play: the id heard, -1 none */
{
    s_en = 0;
    queue_seek(pos);
    if (!take())
        return -1;
    queue_heard(s_eng[0].pos);
    while (s_en <= s_ahead && take()) ;
    return s_eng[0].id;
}
static int end_of_track(void)
{
    if (s_en < 2 && !take())
        return -1;
    memmove(s_eng, s_eng + 1, sizeof s_eng[0] * 3);
    s_en--;
    queue_heard(s_eng[0].pos);
    while (s_en <= s_ahead && take()) ;
    return s_eng[0].id;
}
static int skip(void) { int p = queue_next_pos(); return p < 0 ? -1 : play(p); }

static void start(int src, int n, int at)
{
    fs_ref_t r;
    int inc = 0, skip = at / G.page * G.page;

    memset(&r, 0, sizeof r);
    r.clus = (uint32_t)at;
    G.n = n;
    G.tree = src == 1;
    if (src == 0)
        CHECK(queue_from_folder("/x", NULL, &r, skip, &inc) == 0, "folder");
    else if (src == 1)
        CHECK(queue_from_tree("/x", NULL, &inc) == 0, "tree");
    else
        lib_play(n, at);
}

/* n songs from the one heard now (first) on: each of 0..n-1 once */
static char s_seen[5000];
static void round_ok(const char *what, int n, int first, int by_skip)
{
    int id = first, dup = 0;

    memset(s_seen, 0, sizeof s_seen);
    for (int i = 0; i < n; i++) {
        if (i)
            id = by_skip && i % 3 == 0 ? skip() : end_of_track();
        if (id < 0 || id >= n) {
            CHECK(0, "%s: n %d ahead %d: ended after %d", what, n, s_ahead, i);
            return;
        }
        dup += s_seen[id];
        s_seen[id] = 1;
        CHECK(queue_ref(queue_pos()) && (int)queue_ref(queue_pos())->clus == id, "%s: n %d the place is another song", what, n);
    }
    CHECK(!dup, "%s: n %d ahead %d skip %d: %d played twice", what, n, s_ahead, by_skip, dup);
}

int main(void)
{
    static const int sizes[] = { 1, 2, 3, 5, 12, 399, 400, 401, 799, 1000, 2500 };
    static const char *const src[] = { "folder", "tree", "library" };

    for (int page = 150; page <= DL_MAX; page += 250)
    for (int s = 0; s < 3; s++)
    for (unsigned k = 0; k < sizeof sizes / sizeof sizes[0]; k++)
    for (s_ahead = 0; s_ahead < 4; s_ahead++) {
        int n = sizes[k], at = n * 2 / 3, id, was;

        G.page = page;
        if (s == 1 && n < 12)
            continue;
        /* shuffle, no repeat: every song once, then the end */
        g_cfg.shuffle = 1;
        g_cfg.repeat = Q_REP_OFF;
        for (int by = 0; by < 2; by++) {
            start(s, n, at);
            id = play(queue_pos());
            CHECK(s == 1 || id == at, "%s: n %d: the picked song first", src[s], n);
            round_ok(src[s], n, id, by);
            CHECK(end_of_track() < 0, "%s: n %d: goes on after the last", src[s], n);
        }
        /* shuffle, repeat all: round after round, each song once in each */
        g_cfg.repeat = Q_REP_ALL;
        start(s, n, at);
        id = play(queue_pos());
        for (int r = 0; r < 4; r++) {
            round_ok(src[s], n, id, r & 1);
            was = id;
            id = end_of_track();
            CHECK(id >= 0, "%s: n %d: no next round", src[s], n);
            (void)was;
        }
        /* in order, repeat all: round and round */
        g_cfg.shuffle = 0;
        start(s, n, at);
        id = play(queue_pos());
        CHECK(id == (s == 1 ? 0 : at), "%s: n %d in order: starts at %d", src[s], n, id);
        for (int i = 0; i < 2 * n; i++) {
            was = id;
            id = end_of_track();
            if (id != (was + 1) % n) {
                CHECK(0, "%s: n %d in order: %d after %d", src[s], n, id, was);
                break;
            }
        }
        /* shuffle on while a song plays (its place kept), all the others once; then off: on in order */
        g_cfg.repeat = Q_REP_OFF;
        for (int rep = 0; rep < 2 && s_ahead == 0; rep++) {
            g_cfg.repeat = rep ? Q_REP_ALL : Q_REP_OFF;
            g_cfg.shuffle = 0;
            start(s, n, 0);
            id = play(queue_pos());
            for (int i = 0; i < n / 2; i++)
                id = end_of_track();
            g_cfg.shuffle = 1;
            queue_reorder();
            CHECK((int)queue_ref(queue_pos())->clus == id && s_eng[0].pos == queue_pos(), "%s: n %d: shuffle on moved the song", src[s], n);
            if (n <= Q_MAX || s == 2)
                round_ok("shuffle on", n, id, rep);
            for (int i = 0; i < n / 3; i++)
                end_of_track();
            id = s_eng[0].id;
            g_cfg.shuffle = 0;
            queue_reorder();
            CHECK((int)queue_ref(queue_pos())->clus == id, "%s: n %d: shuffle off moved the song", src[s], n);
            if (n <= Q_MAX || s == 2)
                for (int i = 0; i < 5; i++) {
                    was = id;
                    id = end_of_track();
                    CHECK(rep ? id == (was + 1) % n : was == n - 1 ? id < 0 : id == was + 1, "%s: n %d: shuffle off: %d after %d", src[s], n, id, was);
                    if (id < 0)
                        break;
                }
        }
        /* repeat one, with shuffle */
        g_cfg.shuffle = 1;
        g_cfg.repeat = Q_REP_ONE;
        start(s, n, at);
        id = play(queue_pos());
        for (int i = 0; i < 5; i++)
            CHECK(end_of_track() == id, "%s: n %d: repeat one", src[s], n);
        if (n > 1)
            CHECK(skip() != id, "%s: n %d: Next with repeat one", src[s], n);
    }

    /* rounds of a short list: no song twice in a row across the edge; the first and the last differ */
    {
        int back = 0, same = 0, id, firsts[12] = { 0 }, was, distinct = 0;

        g_cfg.shuffle = 1;
        g_cfg.repeat = Q_REP_ALL;
        G.page = DL_MAX;
        s_ahead = 1;
        start(0, 12, 3);
        id = play(queue_pos());
        for (int r = 0; r < 400; r++) {
            int f = id;

            firsts[f]++;
            for (int i = 1; i < 12; i++)
                was = id, id = end_of_track(), back += was == id;
            was = id;
            id = end_of_track();
            back += was == id;
            same += f == id;
        }
        for (int i = 0; i < 12; i++)
            distinct += firsts[i] > 10;
        CHECK(!back, "%d songs twice in a row", back);
        CHECK(distinct == 12 && same < 80, "the rounds start alike (%d of 12, %d the same)", distinct, same);
        /* Previous at a round's last and first goes back to the song heard before */
        for (int r = 0; r < 30; r++) {
            int p;

            was = id;
            id = skip();
            p = queue_prev_pos();
            CHECK(p >= 0 && (int)queue_ref(p)->clus == was, "Previous: another song (step %d)", r);
        }
    }

    /* a power-off (QUEUE.BIN) in the middle of a round: the rest of it, each song once */
    for (int s = 0; s < 3; s++)
    for (int stop = 5; stop < 1000; stop += 331) {
        static char seen[1000];
        int id, dup = 0;

        G.page = DL_MAX;
        g_cfg.shuffle = 1;
        g_cfg.repeat = Q_REP_ALL;
        s_ahead = 1;
        start(s, 1000, 700);
        memset(seen, 0, sizeof seen);
        id = play(queue_pos());
        for (int i = 0; i < 1000; i++) {
            if (i)
                id = end_of_track();
            if (i == stop) {
                CHECK(npx_queue(0) == 0, "save");
                start(2, 3, 0);              /* (all of it forgotten) */
                memset(&g_lib_play, 0, sizeof g_lib_play);
                G.n = 1000;
                G.tree = s == 1;
                CHECK(npx_queue(1) >= 0 && play(queue_pos()) == id, "%s: restored at another song", src[s]);
            }
            if (id < 0 || id > 999) {
                CHECK(0, "%s: ended at %d after a power-off at %d", src[s], i, stop);
                break;
            }
            dup += seen[id];
            seen[id] = 1;
        }
        CHECK(!dup, "%s: %d twice after a power-off at %d", src[s], dup, stop);
    }

    /* the long lists' order: every row once; not the list's order in disguise */
    for (uint32_t n = 401; n < 6000; n += 233) {
        play_order_t o = { n, 0, 0, 0 };
        uint32_t near = 0, steps[8] = { 0 };

        order_anchor(&o, 17, n / 2, queue_rnd() | 1u);
        CHECK(order_row(&o, 17) == n / 2, "anchor");
        for (int r = 0; r < 2; r++) {
            memset(s_seen, 0, sizeof s_seen);
            static uint8_t seen[6000];
            uint32_t dup = 0, prev = order_row(&o, 17 + (uint32_t)r * n);

            memset(seen, 0, sizeof seen);
            for (uint32_t i = 0; i < n; i++) {
                uint32_t x = order_row(&o, 17 + (uint32_t)r * n + i), d = (x + n - prev) % n;

                dup += seen[x]++;
                near += i && (d < 5 || d > n - 5);
                steps[d * 8 / n]++;
                prev = x;
            }
            CHECK(!dup, "order of %u: %u twice", (unsigned)n, (unsigned)dup);
        }
        CHECK(near < 2 * n / 20, "order of %u: %u neighbours", (unsigned)n, (unsigned)near);
        for (int i = 0; i < 8; i++)
            CHECK(steps[i] > n / 12 && steps[i] < n / 2, "order of %u: steps lean (%d: %u)", (unsigned)n, i, (unsigned)steps[i]);
    }

    /* Play next while shuffled: next, and nothing lost */
    {
        int id;

        g_cfg.shuffle = 1;
        g_cfg.repeat = Q_REP_OFF;
        s_ahead = 0;
        start(0, 50, 10);
        play(queue_pos());
        for (int i = 0; i < 5; i++)
            end_of_track();
        memset(&s_o, 0, sizeof s_o);
        s_o.total = 1;
        s_o.off = 0;
        CHECK(queue_insert(1, 1, get) == 1, "insert");
        id = end_of_track();
        CHECK(id == 0, "Play next plays %d", id);
        for (int i = 0; i < 44; i++)
            id = end_of_track();
        CHECK(id >= 0 && end_of_track() < 0, "after Play next: the rest, then the end");
    }
    printf("queue: %d checks, %d failed\n", s_checks, s_bad);
    return s_bad != 0;
}
