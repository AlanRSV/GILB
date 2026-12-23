/*
 * queue.c -- the play queue (queue.h). The folder listings come from dirlist.c (a browser showing
 * one notices dirlist_gen() move and reads its folder again).
 *
 * Q_MAX tracks at a time: a folder, a tree or a library list longer than that goes on (queue_more,
 * since 2026-12-09) when the last one is reached: the tracks before the one being heard are
 * dropped and the next ones read in their place. Positions are counted from the queue's start
 * (s_base: the dropped ones), so the engine's, the screen's and Up Next's stay what they were.
 *
 * Shuffle (since 2026-12-23, apart from Repeat: g_cfg.shuffle, g_cfg.repeat) never plays a track twice
 * before every track of the folder or list was played once. Up to Q_MAX tracks: s_order, mixed again
 * for each round of Repeat all (at_pos). More: a library list comes mixed as a whole (ui/lib_ui.c
 * row_at, QC_MIX); a folder, a tree, a genre or a year in parts of Q_MAX, each part mixed.
 */
#include <string.h>

#include "queue.h"
#include "config.h"
#include "dirlist.h"
#include "log.h"
#include "player.h"
#include "audio/audio.h"
#include "drivers/clock.h"
#include "services/play_order.h"
#include "services/ovl.h"              /* OVL_TEXT: functions in overlays */

typedef struct {
    fs_ref_t ref;
    uint8_t kind;
} q_ent_t;

static q_ent_t s_q[Q_MAX];
static uint16_t s_order[Q_MAX];              /* play order -> queue entry */
static int s_n, s_stream, s_pos, s_base;
static uint32_t s_rng = 0x9E3779B9u;

/* Where the tracks come from: the folder's (or tree's) listing from page s_cskip, row s_ci (dirlist.h)
 * up to page s_cend, or the library (startup/ap_ovl.c ap_lib_more). s_part: the queue is or was a part
 * of it, so the end of the queue is not the end of the folder or list. */
static uint8_t s_cont, s_part, s_troot, s_depth;     /* s_troot: still in the tree's own folder (by its path) */
static int s_cskip, s_ci, s_cstart, s_cend;

uint32_t queue_rnd(void)
{
    s_rng ^= time_us();
    s_rng ^= s_rng << 13;
    s_rng ^= s_rng >> 17;
    s_rng ^= s_rng << 5;
    return s_rng;
}

/* The play order's [lo, hi) mixed (Fisher-Yates). */
static void mix(int lo, int hi)
{
    for (int i = hi - 1; i > lo; i--) {
        int j = lo + (int)(queue_rnd() % (uint32_t)(i - lo + 1));
        uint16_t t = s_order[i];

        s_order[i] = s_order[j];
        s_order[j] = t;
    }
}

static void add_file(int i)
{
    s_q[s_n].ref = *dirlist_ref(i);
    s_q[s_n].kind = (uint8_t)dirlist_kind_at(i);
    s_order[s_n] = (uint16_t)s_n;
    s_n++;
}

void queue_clear(void)
{
    s_n = s_stream = s_pos = s_base = 0;
    s_cont = s_part = QC_NONE;
}

/* The source's end: 1 to read on from its start. The part before the page the queue began at (shuffle:
 * those are still to be played), or the next round (Repeat all). */
OVL_TEXT(fsw) static int src_again(void)
{
    if (s_cstart && g_cfg.shuffle)
        s_cend = s_cstart;
    else if (g_cfg.repeat == Q_REP_ALL)
        s_cend = 0x7FFFFFFF;
    else
        return 0;
    s_cskip = s_ci = s_cstart = 0;
    return 1;
}

/* Depth first, sorted: a folder's files, then each of its subfolders. Pending
 * folders wait on a stack (pushed in reverse so they come off in order). Kept
 * between calls: queue_more goes on where the walk stopped. */
#define PENDING 128

static struct { fs_ref_t ref; uint8_t depth; } s_stack[PENDING];
static int s_sp;
static fs_ref_t s_cur;

/* Tracks of the folder or tree added until the queue is full or the source ends (in the fsw overlay:
 * ap_ovl.c ap_queue_fill). The entry of start (0 if not among them), or FS_ERR_*. */
OVL_TEXT(fsw) int queue_fill(const char *path, const fs_ref_t *folder, const fs_ref_t *start)
{
    int first = 0, tree = s_cont == QC_TREE, n0 = s_n, more, n;

    if (s_cskip < 0) {                       /* it ended the last time */
        if (!src_again())
            return 0;
        s_troot = 1;
        s_depth = 0;
    }
    while (s_n < Q_MAX) {
        if ((n = dirlist_load(!tree || s_troot ? path : NULL, tree ? &s_cur : folder, s_cskip, &more)) < 0) {
            s_cskip = -1;
            return s_n > n0 ? first : n;
        }
        for (; s_ci < n && s_n < Q_MAX; s_ci++)
            if (!dirlist_is_dir(s_ci)) {
                if (start && !memcmp(dirlist_ref(s_ci), start, sizeof *start))
                    first = s_n;
                add_file(s_ci);
            }
        if (s_ci < n)
            break;                           /* full: on from this row next time */
        if (tree && s_depth < Q_DEPTH)       /* (deeper folders are not taken) */
            for (int i = n - 1; i >= 0 && s_sp < PENDING; i--)
                if (dirlist_is_dir(i)) {
                    s_stack[s_sp].ref = *dirlist_ref(i);
                    s_stack[s_sp++].depth = (uint8_t)(s_depth + 1u);
                }
        s_ci = 0;
        s_cskip += n;
        if (more && s_cskip < s_cend)
            continue;
        s_cskip = 0;
        s_troot = 0;
        if (!tree || !s_sp) {
            s_cskip = -1;                    /* the end */
            break;
        }
        s_cur = s_stack[--s_sp].ref;
        s_depth = s_stack[s_sp].depth;
    }
    return first;
}

int ap_queue_fill(const char *path, const fs_ref_t *folder, const fs_ref_t *start);   /* startup/ap_ovl.c */

static int from_source(int cont, const char *path, const fs_ref_t *folder, const fs_ref_t *start, int skip,
                       int *incomplete)
{
    int first;

    queue_clear();
    s_cont = (uint8_t)cont;
    s_cskip = s_cstart = skip;
    s_cend = 0x7FFFFFFF;
    s_ci = s_sp = s_depth = 0;
    s_troot = 1;
    if ((first = ap_queue_fill(path, folder, start)) < 0)
        return first;
    *incomplete = s_cskip >= 0;
    s_part = skip || *incomplete;
    if (g_cfg.shuffle && !start && s_n)
        first = (int)(queue_rnd() % (uint32_t)s_n);     /* (no track picked: any one first) */
    s_stream = s_pos = first;
    if (g_cfg.shuffle)
        queue_reorder();
    return 0;
}

int queue_from_folder(const char *path, const fs_ref_t *folder, const fs_ref_t *start, int skip, int *incomplete)
{
    return from_source(QC_FOLDER, path, folder, start, skip, incomplete);
}

int queue_from_tree(const char *path, const fs_ref_t *folder, int *incomplete)
{
    (void)folder;                            /* (by its path only) */
    return from_source(QC_TREE, path, NULL, NULL, 0, incomplete);
}

OVL_TEXT(lib) int queue_from_list(int n, int start, int (*get)(int i, fs_ref_t *r, int *kind), int cont)
{
    int first = 0;

    queue_clear();
    for (int i = 0; i < n && s_n < Q_MAX; i++) {
        int kind;

        if (get(i, &s_q[s_n].ref, &kind))
            continue;
        if (i <= start)
            first = s_n;                     /* (the start, or the last track before it) */
        s_q[s_n].kind = (uint8_t)kind;
        s_order[s_n] = (uint16_t)s_n;
        s_n++;
    }
    s_stream = s_pos = first;
    if (g_cfg.shuffle && cont != QC_MIX)
        queue_reorder();
    s_cont = (uint8_t)cont;
    s_part = cont != QC_NONE;
    return s_n ? 0 : FS_ERR_OPEN;
}

/* More of a library list after the queue's last: get(i) for i = from.. until the queue is full or
 * i = to. The next i. */
OVL_TEXT(lib) int queue_add_list(int from, int to, int (*get)(int i, fs_ref_t *r, int *kind))
{
    for (; from < to && s_n < Q_MAX; from++) {
        int kind;

        if (get(from, &s_q[s_n].ref, &kind))
            continue;
        s_q[s_n].kind = (uint8_t)kind;
        s_order[s_n] = (uint16_t)s_n;
        s_n++;
    }
    return from;
}

/* The tracks before the heard one out: the entries put in their play order first. Positions stay. */
static void drop_heard(void)
{
    int k = s_pos;

    for (int i = 0; i < s_n; i++) {
        int j = s_order[i];
        q_ent_t t = s_q[i];

        while (j < i)                        /* (moved already: where to) */
            j = s_order[j];
        s_q[i] = s_q[j];
        s_q[j] = t;
    }
    memmove(s_q, s_q + k, (unsigned)(s_n - k) * sizeof s_q[0]);
    s_n -= k;
    s_base += k;
    s_stream -= k;
    s_pos = 0;
    for (int i = 0; i < s_n; i++)
        s_order[i] = (uint16_t)i;
}

OVL_TEXT(lib) int queue_insert(int next, int n, int (*get)(int i, fs_ref_t *r, int *kind))
{
    int at, m = 0;

    if (!s_n)
        return 0;
    if (s_n + n > Q_MAX && !g_cfg.repeat)
        drop_heard();                        /* the heard ones out, as queue_more */
    at = next ? s_pos + 1 : s_n;             /* (in the play order) */
    if (at < s_stream)
        at = s_stream;                       /* after the one the engine has taken already */
    if (at > s_n)
        at = s_n;
    for (int i = 0; i < n && s_n < Q_MAX; i++) {
        int kind;

        if (get(i, &s_q[s_n].ref, &kind))
            continue;
        s_q[s_n].kind = (uint8_t)kind;
        s_n++;
        m++;
    }
    memmove(s_order + at + m, s_order + at, (unsigned)(s_n - m - at) * sizeof s_order[0]);
    for (int i = 0; i < m; i++)
        s_order[at + i] = (uint16_t)(s_n - m + i);
    if (!next || s_cont >= QC_LIB)
        s_cont = s_part = QC_NONE;           /* (the library's: its list state is the added one now) */
    log_printf("queue: %d %s at %d", m, next ? "next" : "added", s_base + at);
    return m;
}

int ap_lib_more(int anchor);                 /* startup/ap_ovl.c: the library list's next (ui/lib_ui.c) */

/* At the last track: the ones before the heard track out, the next ones in. 1 when some came. */
static int queue_more(void)
{
    int n0;

    if (!s_part || !s_cont)
        return 0;
    drop_heard();
    n0 = s_n;
    if (s_cont >= QC_LIB)
        ap_lib_more(0);
    else
        ap_queue_fill(player_source(), NULL, NULL);
    if (g_cfg.shuffle && s_cont != QC_MIX)
        mix(n0, s_n);
    log_printf("queue: on at %d: %d more", s_base + n0, s_n - n0);
    return s_n > n0;
}

int queue_count(void) { return s_base + s_n; }
int queue_first(void) { return s_base; }
int queue_wraps(void) { return g_cfg.repeat == Q_REP_ALL && !s_part; }

/* The engine's tracks (audio_map): their positions to entries, and back under the new order. */
static int to_entry(int pos) { return (unsigned)(pos -= s_base) < (unsigned)s_n ? s_order[pos] : 0; }
static int to_pos(int e)
{
    int p = s_n;

    while (--p > 0 && s_order[p] != e)
        ;
    return s_base + p;
}

/* Shuffle turned on or off (g_cfg.shuffle): a new order from the heard track on, after it the ones the
 * engine has taken already; off: the folder's or list's own order from there. */
void queue_reorder(void)
{
    int a = s_pos, m = s_stream - a, e;

    if (!s_n)
        return;
    if (m < 1)
        m = 1;                               /* (the heard one alone) */
    if (s_cont == QC_MIX) {                  /* the library reads the list on in its new order */
        drop_heard();
        s_n = s_stream = m;
        ap_lib_more(1);
        return;
    }
    audio_map(to_entry);
    if (g_cfg.shuffle) {
        for (int i = 0; i < m; i++) {
            uint16_t t = s_order[i];

            s_order[i] = s_order[a + i];
            s_order[a + i] = t;
        }
        s_pos = 0;
        s_stream = m;
        mix(m, s_n);
    } else {
        e = s_order[a];
        m = s_order[a + m - 1];
        for (int i = 0; i < s_n; i++)
            s_order[i] = (uint16_t)i;
        s_pos = e;
        s_stream = m + 1;
    }
    audio_map(to_pos);
}

/* The heard position. Repeat all with shuffle: at the last track the ones before it are mixed for the
 * next round (not the one just before, for Previous), and past that round's first track the rest, the
 * last round's end among them. Never those the engine has taken already (up to s_stream, round the end
 * when s_stream <= p). */
static void at_pos(int p)
{
    static uint8_t s_round;
    int last = s_n - 1;

    if (p != s_pos && g_cfg.shuffle && queue_wraps()) {
        if (p == last) {
            mix(s_stream > p ? 0 : s_stream, last > 3 ? last - 1 : last);
            s_round = 1;
        } else if (p && s_round) {
            mix(s_stream > p ? s_stream : s_n, s_n);
            s_round = 0;
        }
    }
    s_pos = p;
}

int queue_take(fs_ref_t *ref, int *kind, int *pos)
{
    int p = s_stream;

    if (!s_n)
        return -1;
    if (g_cfg.repeat == Q_REP_ONE)
        p = s_pos;                              /* the same track again, gapless */
    else if (p >= s_n) {
        if (queue_more())
            p = s_stream;
        else if (g_cfg.repeat != Q_REP_ALL)
            return -1;
        else
            p = 0;
    }
    *ref = s_q[s_order[p]].ref;
    *kind = s_q[s_order[p]].kind;
    *pos = s_base + p;
    s_stream = p + 1;
    return 0;
}

/* (positions from the queue's start: s_base + the entry's) */
void queue_seek(int pos)
{
    if ((unsigned)(pos -= s_base) < (unsigned)s_n) {
        s_stream = pos + 1;
        at_pos(pos);
        s_stream = pos;
    }
}

void queue_heard(int pos)
{
    if ((unsigned)(pos -= s_base) < (unsigned)s_n)
        at_pos(pos);
}

int queue_pos(void) { return s_base + s_pos; }

int queue_next_pos(void)
{
    if (s_pos + 1 < s_n || queue_more())
        return s_base + s_pos + 1;
    return g_cfg.repeat == Q_REP_ALL && s_n ? s_base : -1;
}

int queue_prev_pos(void)
{
    if (s_pos > 0)
        return s_base + s_pos - 1;
    return queue_wraps() && s_n ? s_base + s_n - 1 : -1;
}

const fs_ref_t *queue_ref(int pos)
{
    return (unsigned)(pos -= s_base) < (unsigned)s_n ? &s_q[s_order[pos]].ref : NULL;
}

/* ---- the queue on the disk: QUEUE.BIN ------------------------------------------------------------
 * Saved at power-off, screen off and a USB session, read back by a "Last track" start, so the same
 * queue (a library list, a playlist, shuffle's order) plays on from the same track and time. These
 * functions are in the npx overlay (firmware_ap.ld, by section): startup/ap_ovl.c ap_npx_queue.
 * A saved file reference is checked against its directory entry before it is used again
 * (fs_ref_check): tracks the computer deleted or replaced meanwhile are dropped. */
#include "fs.h"
#include "log.h"
#include "player.h"

#define QF_PATH  "/Internal/GILB/QUEUE.BIN"
#define QF_MAGIC 0x31455551u                 /* "QUE1" */
#define QK_BAD   0x80u                       /* (kind's top bit: a reference that no longer holds) */

static uint8_t s_lost;                       /* qf_check: the heard track was among those dropped */

typedef struct {
    uint32_t magic, n, pos, ms;
    uint8_t mode, tree, ent, rsv;            /* mode: 1 = a shuffled order (2, 3: Repeat, until 2026-12-23) */
    char src[152];
} qf_hdr_t;

int player_src_get(char *out, unsigned long n);       /* player/player_audio.c (this overlay) */
void player_src_set(const char *src, int tree);

/* Where the queue goes on past its last track (queue_more), after the play order; a file without it, or
 * another build's: the queue ends there. */
static const struct { void *p; uint32_t n; } k_go_on[] = {
    { &s_cont, 1 }, { &s_part, 1 }, { &s_troot, 1 }, { &s_depth, 1 }, { &s_base, sizeof s_base },
    { &s_cskip, sizeof s_cskip }, { &s_ci, sizeof s_ci }, { &s_cstart, sizeof s_cstart },
    { &s_cend, sizeof s_cend }, { &s_sp, sizeof s_sp }, { &s_cur, sizeof s_cur },
    { &g_lib_play, sizeof g_lib_play }, { s_stack, sizeof s_stack },
};
#define GO_ON_N   (sizeof k_go_on / sizeof k_go_on[0])
#define GO_ON_VER (0x31304F47u + ((uint32_t)sizeof g_lib_play << 16))

OVL_TEXT(npx) static int go_on_save(fs_file_t *f)
{
    uint32_t v = GO_ON_VER;
    int ok = fs_write(f, &v, sizeof v) == (long)sizeof v;

    for (unsigned i = 0; ok && i < GO_ON_N; i++)
        ok = fs_write(f, k_go_on[i].p, k_go_on[i].n) == (long)k_go_on[i].n;
    return ok;
}

static long read_all(fs_file_t *f, void *buf, unsigned long n);

OVL_TEXT(npx) static void go_on_load(fs_file_t *f)
{
    uint32_t v = 0;
    int ok = read_all(f, &v, sizeof v) == (long)sizeof v && v == GO_ON_VER;

    for (unsigned i = 0; ok && i < GO_ON_N; i++)
        ok = read_all(f, k_go_on[i].p, k_go_on[i].n) == (long)k_go_on[i].n;
    if (!ok || s_cont > QC_MIX || s_base < 0 || s_ci < 0 || (unsigned)s_sp > PENDING)
        s_cont = s_part = QC_NONE, s_base = s_sp = 0;
}

/* The tree's folders still to come are where they were (as qf_check for the tracks). */
OVL_TEXT(npx) static void go_on_check(void)
{
    int bad = 0;

    if (s_cont != QC_TREE)
        return;
    if (!s_troot && s_cskip >= 0)
        bad = fs_ref_check(&s_cur) != 0;
    for (int i = 0; i < s_sp && !bad; i++)
        bad = fs_ref_check(&s_stack[i].ref) != 0;
    if (bad)
        s_cont = s_part = QC_NONE;
}

OVL_TEXT(npx) static int qf_save(void)
{
    qf_hdr_t h;
    fs_file_t *f;
    int ps = player_get_state(), ok;

    if (!s_n)
        return -1;
    memset(&h, 0, sizeof h);
    h.magic = QF_MAGIC;
    h.n = (uint32_t)s_n;
    h.pos = (uint32_t)s_pos;
    h.ms = ps == PLAYER_PLAYING || ps == PLAYER_PAUSED ? (uint32_t)player_get_position_ms() : 0u;
    h.mode = g_cfg.shuffle;
    h.tree = (uint8_t)player_src_get(h.src, sizeof h.src);
    h.ent = (uint8_t)sizeof s_q[0];
    if (!(f = fs_open_write(QF_PATH)))
        return -2;
    ok = fs_write(f, &h, sizeof h) == (long)sizeof h &&
         fs_write(f, s_q, (unsigned long)s_n * sizeof s_q[0]) == (long)((unsigned long)s_n * sizeof s_q[0]) &&
         fs_write(f, s_order, (unsigned long)s_n * sizeof s_order[0]) == (long)((unsigned long)s_n * sizeof s_order[0]) &&
         go_on_save(f);
    fs_close(f);
    return ok ? 0 : -3;
}

OVL_TEXT(npx) static long read_all(fs_file_t *f, void *buf, unsigned long n)
{
    unsigned long got = 0;
    long r;

    while (got < n && (r = fs_read(f, (uint8_t *)buf + got, n - got)) > 0)
        got += (unsigned long)r;
    return (long)got;
}

/* Drops the tracks whose file is no longer what the reference says; the heard position moves to the
 * next track kept. Returns the number dropped. */
OVL_TEXT(npx) static int qf_check(void)
{
    int bad = 0, np = 0, newpos = -1, w = 0;

    go_on_check();
    for (int i = 0; i < s_n; i++)
        if (fs_ref_check(&s_q[i].ref) != 0) {
            s_q[i].kind |= QK_BAD;
            bad++;
        }
    s_lost = s_n && (s_q[s_order[s_pos]].kind & QK_BAD);
    if (!bad)
        return 0;
    for (int p = 0; p < s_n; p++) {          /* the order over the kept entries, renumbered */
        int e = s_order[p], before = 0;

        if (s_q[e].kind & QK_BAD)
            continue;
        if (p >= s_pos && newpos < 0)
            newpos = np;
        for (int i = 0; i < e; i++)
            before += !(s_q[i].kind & QK_BAD);
        s_order[np++] = (uint16_t)before;
    }
    for (int i = 0; i < s_n; i++)
        if (!(s_q[i].kind & QK_BAD))
            s_q[w++] = s_q[i];
    s_n = w;
    s_pos = s_stream = newpos >= 0 ? newpos : 0;
    return bad;
}

OVL_TEXT(npx) static long qf_load(void)
{
    qf_hdr_t h;
    fs_file_t *f = fs_open_read(QF_PATH);
    uint32_t t0 = time_ms();
    long ms;
    int ok, bad;

    if (!f)
        return -1;
    ok = read_all(f, &h, sizeof h) == (long)sizeof h && h.magic == QF_MAGIC && h.n && h.n <= Q_MAX &&
         h.ent == sizeof s_q[0] && h.pos < h.n;
    if (ok) {
        queue_clear();
        ok = read_all(f, s_q, h.n * sizeof s_q[0]) == (long)(h.n * sizeof s_q[0]) &&
             read_all(f, s_order, h.n * sizeof s_order[0]) == (long)(h.n * sizeof s_order[0]);
        for (uint32_t i = 0; ok && i < h.n; i++)
            ok = s_order[i] < h.n && !(s_q[i].kind & QK_BAD);
        if (ok)
            go_on_load(f);
    }
    fs_close(f);
    if (!ok) {
        queue_clear();
        log_printf("queue: %s not usable", QF_PATH);
        return -2;
    }
    s_n = (int)h.n;
    s_pos = s_stream = (int)h.pos;
    bad = qf_check();
    if (!s_n)
        return -3;
    ms = s_lost ? 0 : (long)h.ms;
    h.src[sizeof h.src - 1] = 0;
    player_src_set(h.src, h.tree);
    if (g_cfg.shuffle != (h.mode == 1))
        queue_reorder();                     /* (changed on the computer since) */
    log_printf("queue: %d tracks restored (%d gone), track %d at %ld ms, %u ms", s_n, bad, s_pos + 1, ms,
               (unsigned)(time_ms() - t0));
    return ms;
}

/* The npx overlay's entry (np_extra.h): 0 save, 1 load (the time to resume at, or < 0), 2 check the
 * queue in memory (after the computer wrote to the disk). */
OVL_TEXT(npx) long npx_queue(int op)
{
    if (op == 0) {
        int r = qf_save();

        if (r != -1)
            log_printf("queue: saved %d tracks, track %d (%d)", s_n, s_pos + 1, r);
        return r;
    }
    if (op == 1)
        return qf_load();
    {
        int bad = qf_check();

        if (bad)
            log_printf("queue: %d tracks gone after the USB session, %d left", bad, s_n);
        return bad;
    }
}
