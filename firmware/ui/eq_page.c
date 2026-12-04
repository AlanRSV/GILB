/*
 * eq_page.c -- Settings > Playback > EQ > Custom (ui/screens.c pg_eq): ten bands, a bar each; VOL+/VOL-
 * the band's gain (-12..+12 dB, and the EQ to Custom), PLAY the next band, PLAY held the band to 0 dB.
 * Each change goes to core B at once (audio_eq: crossfaded) and is saved 5 s later.
 *
 * In the usbout overlay (firmware_ap.ld, startup/ap_ovl.c ap_eq): core A's resident
 * code is full, and USB-C earphones keep that overlay in the window while they are on, so the editor
 * never evicts them (any other overlay would, every main-loop pass).
 *
 * Also here: the Headphone EQ's files (eq_file below), GILB/EQ/<name>.txt in AutoEq's ParametricEQ format.
 */
#include <stdio.h>
#include <string.h>
#include <strings.h>

#include "nav.h"
#include "ui.h"
#include "audio/audio.h"
#include "services/config.h"
#include "services/fs.h"
#include "services/log.h"
#include "ui/layout.h"

static uint8_t s_band;
static void eq_file(int op);       /* the Headphone EQ's files (below) */

static const char *const k_hz[10] = { "31", "62", "125", "250", "500", "1k", "2k", "4k", "8k", "16k" };

static const char *eq_words(const lay_el_t *e, char *b, int cap)
{
    if (e->field != LF_BAND)
        return "";
    snprintf(b, (unsigned)cap, "%s Hz   %s%d dB", k_hz[s_band], g_cfg.eq_gain[s_band] > 0 ? "+" : "", g_cfg.eq_gain[s_band]);
    return b;
}

/* The ten bands in the layout's bar of kind=eq: a band's centre every w / 10 px, 0 dB at its middle row.
 * A line: a track and the gain's fill (12 dB: half its height); steps: an LCD's segments up or down,
 * 6 of 2 dB (the unlit ones in track=). The band edited bright (steps: its label inverted). */
static void bands(const lay_el_t *e)
{
    const theme_t *t = T;
    int p = e->w / 10, zl = e->y + e->h / 2, st = e->flags & LG_STEPS;
    uint16_t lit = lay_color(e->color, st ? t->text : t->bar_fill), off = lay_color(e->color2, st ? t->text_off : t->bar_track);
    const font_t *f = lay_font(e->font, 0, "");

    for (int k = 0; k < 10; k++) {
        int c = e->x + p * k + (p - 9) / 2, g = g_cfg.eq_gain[k], on = k == s_band;

        g = g < -12 ? -12 : g > 12 ? 12 : g;           /* (a hand-edited GILB.CFG) */
        if (st) {
            for (int s = 1; s <= 6; s++) {             /* segment s: 2s - 1 dB and up */
                ui_fill(c - 7, zl - 1 - 6 * s, 15, 4, g >= 2 * s - 1 ? lit : off);
                ui_fill(c - 7, zl + 2 + 6 * (s - 1), 15, 4, -g >= 2 * s - 1 ? lit : off);
            }
        } else {
            int h = (g < 0 ? -g : g) * (e->h / 2) / 12;

            ui_fill(c - 1, e->y, 3, e->h, on ? t->text_dim : off);
            ui_fill(c - 5, g > 0 ? zl - h : zl, 11, h ? h : 1, on ? t->text : lit);
        }
        if (e->a >= 170)
            continue;
        if (st && on)
            ui_fill(c - 13, e->a - 11, 27, 14, t->sel_bg);
        ui_text(f, st ? c - 13 : c - 10, e->a, st ? 27 : 21, 1, k_hz[k],
                on ? (st ? t->sel_text : t->text) : st ? lit : t->text_dim, e->a - 11, e->a + 2);
    }
}

/* From the layout's [eq] (docs/LAYOUTS.md), parsed before this overlay took the window
 * (startup/ap_ovl.c ap_eq). */
static void draw(void)
{
    lay_ctx_t x = { eq_words, 0, 0, 0, NO_ICON, 0, T->text, 0 };
    int n;
    const lay_el_t *els = lay_screen_els(LS_EQ, &n);

    ui_fill(0, BODY_Y, DISPLAY_W, DISPLAY_H - BODY_Y, T->background);
    lay_screen_draw(LS_EQ, &x, 0);
    for (int i = 0; i < n; i++)
        if (els[i].kind == LK_BAR && els[i].field == LF_EQ)
            bands(&els[i]);
}

/* the page's act (a = A_*), and its draw (a = -1): one entry (startup/ap_ovl.c ap_eq) */
void eq_page(int a, int i)
{
    int8_t *g = &g_cfg.eq_gain[s_band];

    if (a < -1) {
        eq_file(a);
        return;
    }
    if (a < 0) {
        draw();
        return;
    }
    if (a == A_DONE) {
        s_band = (uint8_t)((s_band + 1u) % 10u);
    } else if (a == A_VOL_UP || a == A_VOL_DN || a == A_DEFAULT) {
        int v = *g < -12 ? -12 : *g > 12 ? 12 : *g;

        *g = (int8_t)(a == A_DEFAULT ? 0 : a == A_VOL_UP ? (v < 12 ? v + 1 : 12) : (v > -12 ? v - 1 : -12));
        g_cfg.eq = 7;                              /* (Custom: what is edited is what is heard) */
        audio_eq();
        config_save_later();
    } else {
        if (a == A_CANCEL)
            nav_pop();
        return;
    }
    ui_invalidate(0, BODY_Y, DISPLAY_W - 1, DISPLAY_H - 1);
}


/* ---- Headphone (EQ_FILE): GILB/EQ/<name>.txt ---------------------------------------------------------
 * AutoEq's ParametricEQ format (Echo Library writes it, the same file works in Equalizer APO):
 *     # Sennheiser HD 650 (oratory1990), AutoEq: github.com/jaakkopasanen/AutoEq
 *     Preamp: -6.1 dB
 *     Filter 1: ON PK Fc 22 Hz Gain 6.9 dB Q 0.55
 * '#' lines and Preamp (core B designs its own, coreb/eq_design.c) are skipped. ON PK (or PEQ) filters
 * only, at most EQ_BANDS (the rest logged and dropped); a shelf (LSC, HSC) is refused until core B has
 * them (Echo Library converts shelves into peaking filters). Clamped: gain -12..12 dB (Q3.29's range),
 * Fc 20..20000 Hz, Q 0.13..10 (1/2Q in Q30 fits 32 bits down to Q 0.125). Each filter as core B's
 * section takes it: centre in quarter Hz, 1/2Q, A = 10^(dB/40) and 1/A, Q30 (audio.h audio_eq_file). */

#define HP_DIR  "/Internal/GILB/EQ"
enum { EQ_HP_LIST = -2, EQ_HP_READ = -3, EQ_HP_PICK = -4 };   /* eq_page()'s a (startup/ap_ovl.c ap_eq) */

/* A = 10^(dB/40), Q30: whole dB -12..12 (coreb/eq_design.c k_A), times tenths 0..9 */
static const uint32_t k_db[25] = {
    538145694, 570032831, 603809400, 639587356, 677485290, 717628817, 760150998, 805192776, 852903448,
    903441154, 956973408, 1013677647, 1073741824, 1137365027, 1204758142, 1276144550, 1351760868,
    1431857735, 1516700640, 1606570803, 1701766107, 1802602089, 1909412977, 2022552809, 2142396597,
};
static const uint32_t k_tenth[10] = {
    1073741824, 1079940603, 1086175168, 1092445726, 1098752484, 1105095651, 1111475438, 1117892056,
    1124345717, 1130836636,
};

#define NOT_NUM  (-0x7FFFFFFFL)

/* "-6.15" -> -615: the value x 100, rounded (three decimals read); NOT_NUM when it isn't a number */
static long num100(const char *p)
{
    long v = 0;
    int neg = *p == '-', frac = -1, any = 0;

    if (*p == '-' || *p == '+')
        p++;
    for (; (*p >= '0' && *p <= '9') || (*p == '.' && frac < 0); p++) {
        if (*p == '.') {
            frac = 0;
            continue;
        }
        any = 1;
        if (frac >= 3 || v > 100000000L)
            continue;
        v = v * 10 + (*p - '0');
        if (frac >= 0)
            frac++;
    }
    if (!any)
        return NOT_NUM;
    for (frac = frac < 0 ? 0 : frac; frac < 3; frac++)
        v *= 10;
    v = (v + 5) / 10;
    return neg ? -v : v;
}

static long clamp(long v, long lo, long hi, int *c)
{
    if (v < lo || v > hi)
        (*c)++;
    return v < lo ? lo : v > hi ? hi : v;
}

/* (n: the sections read so far; the shared block's n stays 0 until the whole file is in, since core B
 * may design from it at any EQ change, and a half-read file must not pass as the new one) */
static struct { eq_file_t *f; unsigned n; int shelf, drop, clamped; } H;

/* One line of the file: an ON PK filter into H.f (or counted as a shelf, or dropped) */
static void hp_line(char *s)
{
    char *t[14];
    int n = 0;
    long fc = NOT_NUM, g = NOT_NUM, q = NOT_NUM;

    while (n < 14) {
        while (*s == ' ' || *s == '\t')
            *s++ = 0;
        if (!*s)
            break;
        t[n++] = s;
        while (*s && *s != ' ' && *s != '\t')
            s++;
    }
    if (n < 4 || strcasecmp(t[0], "Filter") || strcasecmp(t[2], "ON"))
        return;                                   /* (a comment, Preamp, an OFF filter) */
    if (strcasecmp(t[3], "PK") && strcasecmp(t[3], "PEQ")) {
        H.shelf++;
        return;
    }
    for (int i = 4; i + 1 < n; i++) {
        long v = num100(t[i + 1]);

        if (!strcasecmp(t[i], "Fc"))
            fc = v;
        else if (!strcasecmp(t[i], "Gain"))
            g = v;
        else if (!strcasecmp(t[i], "Q"))
            q = v;
    }
    if (fc == NOT_NUM || g == NOT_NUM || q == NOT_NUM)
        return;
    if (H.n >= EQ_BANDS) {
        H.drop++;
        return;
    }
    {
        eq_sec_t *o = &H.f->s[H.n++];
        long g10 = clamp((g + (g < 0 ? -5 : 5)) / 10, -120, 120, &H.clamped);   /* tenths of a dB */
        long i = g10 >= 0 ? g10 / 10 : -((-g10 + 9) / 10), k = g10 - 10 * i;

        fc = clamp(fc, 2000, 2000000, &H.clamped);
        q = clamp(q, 13, 1000, &H.clamped);
        o->hz4 = (uint32_t)((fc * 4 + 50) / 100);
        o->kq = (uint32_t)((((uint64_t)100 << 29) + (uint64_t)q / 2) / (uint64_t)q);
        o->A = (uint32_t)(((uint64_t)k_db[i + 12] * k_tenth[k] + (1u << 29)) >> 30);
        o->iA = (uint32_t)((((uint64_t)1 << 60) + o->A / 2) / o->A);
    }
}

/* the file's name (no .txt) into names[], sorted; at most S_MAX */
static struct { char (*names)[24]; int n, max; } L;

static int hp_found(void *u, const char *name, const fs_ref_t *ref)
{
    size_t len = strlen(name);
    int at;

    (void)u, (void)ref;
    if (fs_scan_stat()->is_dir || len < 5 || len - 4 >= 24 || name[0] == '.' || L.n >= L.max ||
        (strcasecmp(name + len - 4, ".txt")))
        return 0;
    for (at = L.n; at > 0 && strcasecmp(L.names[at - 1], name) > 0; at--)
        memcpy(L.names[at], L.names[at - 1], 24);
    memcpy(L.names[at], name, len - 4);
    L.names[at][len - 4] = 0;
    L.n++;
    return 0;
}

/* EQ_HP_LIST: GILB/EQ/'s files into the picker's list (ui/screens.c g_lay_names, g_lay_cnt), the
 * cursor on g_cfg.eq_file (g_lay_pick). EQ_HP_READ: g_cfg.eq_file read into the shared block and core
 * B told (audio_eq): no such file is flat. EQ_HP_PICK: the list's pick read, and said in a toast. */
extern char g_lay_names[LAY_FILES + 1][LAY_NAME];
extern uint8_t g_lay_cnt, g_lay_pick;

static void eq_file(int op)
{
    char path[48], ln[100], ch[64];
    fs_file_t *h;
    long got, all = 0;
    int k = 0;

    if (op == EQ_HP_LIST) {
        L.names = g_lay_names, L.n = 0, L.max = LAY_FILES + 1;
        g_lay_pick = 0;
        (void)fs_scan(HP_DIR, hp_found, 0);
        for (int i = 0; i < L.n; i++)
            if (!strcasecmp(g_lay_names[i], g_cfg.eq_file))
                g_lay_pick = (uint8_t)i;
        g_lay_cnt = (uint8_t)L.n;
        if (!L.n)
            nav_toast(ICON_EQ, TOAST_WARN, "No files in GILB/EQ: add them with Echo Library");
        return;
    }
    if (op == EQ_HP_PICK)
        memcpy(g_cfg.eq_file, g_lay_names[g_lay_pick % (LAY_FILES + 1)], LAY_NAME);
    H.f = audio_eq_file();
    H.f->n = H.n = 0;
    H.shelf = H.drop = H.clamped = 0;
    snprintf(path, sizeof path, HP_DIR "/%s.txt", g_cfg.eq_file);
    h = g_cfg.eq_file[0] ? fs_open_read(path) : 0;
    if (h) {
        while (all < 4096 && (got = fs_read(h, ch, sizeof ch)) > 0)   /* (1 KB files: 4 KB read at most) */
            for (long i = 0; i < got; i++, all++)
                if (ch[i] == '\n' || ch[i] == '\r') {
                    ln[k] = 0;
                    if (k)
                        hp_line(ln);
                    k = 0;
                } else if (k < (int)sizeof ln - 1) {
                    ln[k++] = ch[i];
                }
        ln[k] = 0;
        if (k)
            hp_line(ln);
        fs_close(h);
    }
    H.f->n = H.n;                                  /* the whole file, then a new seq: core B's change */
    H.f->seq++;
    log_printf("eq: Headphone '%s': %s%u filters, %d shelves refused, %d dropped (over %d), %d values clamped",
               g_cfg.eq_file, h ? "" : "no such file, ", (unsigned)H.f->n, H.shelf, H.drop, EQ_BANDS, H.clamped);
    audio_eq();
    if (op != EQ_HP_PICK)
        return;
    if (H.shelf)
        nav_toast(ICON_WARN, TOAST_WARN, "%d shelves skipped: use Echo Library", H.shelf);
    else
        nav_toast(ICON_EQ, TOAST_TEXT, "%s: %u filters", g_cfg.eq_file, (unsigned)H.f->n);
}
