/*
 * test_eq_file.c -- the Headphone EQ end to end on a PC: AutoEq ParametricEQ text through core A's
 * reader (ui/eq_page.c, included) into core B's design (coreb/eq_design.c), the designed sections'
 * response against double-precision RBJ peaking filters from the same text, at 44.1, 48, 96 and 192 kHz.
 *
 *   cc -O2 -Ifirmware -Ifirmware/ui -Ifirmware/drivers -Ifirmware/services ... (Makefile host-tests)
 *
 * Checks: every ON PK filter read (shelves counted and left out, past ten dropped), the clamps, the
 * curve within 0.05 dB of RBJ from 20 Hz to 20 kHz (below 0.45 x rate), and the preamp at most -0.9 dB
 * over the peak the design looks for.
 */
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ui/eq_page.c"
#include "coreb/eq_design.c"

/* ---- what eq_page.c calls, on a PC: the file from host_text, the sections into host_file ---- */
config_t g_cfg;
char g_lay_names[LAY_FILES + 1][LAY_NAME];
uint8_t g_lay_cnt, g_lay_pick;
static const char *host_text;
static size_t host_pos;
static eq_file_t host_file;
eq_file_t *audio_eq_file(void) { return &host_file; }
void audio_eq(void) { }
fs_file_t *fs_open_read(const char *path) { host_pos = 0; return host_text ? (fs_file_t *)1 : 0; }
static int s_seen_mid;                  /* core B's view while the file is read: nothing (n 0) */
long fs_read(fs_file_t *f, void *buf, unsigned long cap)
{
    size_t n = strlen(host_text + host_pos);

    if (host_file.n)
        s_seen_mid++;

    n = n < cap ? n : cap;
    memcpy(buf, host_text + host_pos, n);
    host_pos += n;
    return (long)n;
}
int fs_close(fs_file_t *f) { return 0; }
void log_printf(const char *fmt, ...) { va_list a; va_start(a, fmt); vprintf(fmt, a); va_end(a); putchar('\n'); }

static int s_fail;
#define CHECK(c, ...) do { if (!(c)) { printf("FAIL: " __VA_ARGS__); printf("\n"); s_fail++; } } while (0)

/* ---- RBJ in double ---- */
static double rbj_db(double f, double rate, double fc, double db, double q)
{
    double A = pow(10, db / 40), w0 = 2 * M_PI * fc / rate, al = sin(w0) / (2 * q), w = 2 * M_PI * f / rate;
    double b0 = 1 + al * A, b1 = -2 * cos(w0), b2 = 1 - al * A, a0 = 1 + al / A, a1 = -2 * cos(w0), a2 = 1 - al / A;
    double cr = cos(w), ci = -sin(w), c2r = cos(2 * w), c2i = -sin(2 * w);
    double nr = b0 + b1 * cr + b2 * c2r, ni = b1 * ci + b2 * c2i, dr = a0 + a1 * cr + a2 * c2r, di = a1 * ci + a2 * c2i;

    return 10 * log10((nr * nr + ni * ni) / (dr * dr + di * di));
}

/* the bank's sections (eq.h: b0 = 1 + d, b1 = a1, b2 = a2 - d; Q3.29) */
static double bank_db(const eq_bank_t *b, double f, double rate)
{
    double w = 2 * M_PI * f / rate, s = 0;

    for (int i = 0; i < b->n; i++) {
        double d = b->c[i].d / 536870912.0, a1 = b->c[i].a1 / 536870912.0, a2 = b->c[i].a2 / 536870912.0;
        double b0 = 1 + d, b1 = a1, b2 = a2 - d;
        double cr = cos(w), ci = -sin(w), c2r = cos(2 * w), c2i = -sin(2 * w);
        double nr = b0 + b1 * cr + b2 * c2r, ni = b1 * ci + b2 * c2i, dr = 1 + a1 * cr + a2 * c2r, di = a1 * ci + a2 * c2i;

        s += 10 * log10((nr * nr + ni * ni) / (dr * dr + di * di));
    }
    return s;
}

typedef struct { double fc, db, q; } want_t;

static void run(const char *name, const char *text, int n_want, int shelves, int dropped, const want_t *w)
{
    static const unsigned rates[] = { 44100, 48000, 96000, 192000 };

    host_text = text;
    snprintf(g_cfg.eq_file, sizeof g_cfg.eq_file, "%s", name);
    eq_file(EQ_HP_READ);
    CHECK((int)host_file.n == n_want, "%s: %u filters, want %d", name, (unsigned)host_file.n, n_want);
    CHECK(H.shelf == shelves, "%s: %d shelves, want %d", name, H.shelf, shelves);
    CHECK(H.drop == dropped, "%s: %d dropped, want %d", name, H.drop, dropped);
    eq_file_src = &host_file;
    for (unsigned r = 0; r < sizeof rates / sizeof rates[0]; r++) {
        eq_bank_t b;
        double worst = 0, wf = 0, peak = -99;
        int n = eq_design(&b, EQ_FILE, (const int8_t *)"\0\0\0\0\0\0\0\0\0\0", rates[r]);

        for (double f = 20; f <= 20000 && f < 0.45 * rates[r]; f *= 1.01) {
            double ref = 0, got = bank_db(&b, f, rates[r]), e;

            for (int i = 0; i < n_want; i++)
                if (w[i].fc < 0.45 * rates[r] && w[i].db)
                    ref += rbj_db(f, rates[r], w[i].fc, w[i].db, w[i].q);
            e = fabs(got - ref);
            if (e > worst)
                worst = e, wf = f;
            if (got > peak)
                peak = got;
        }
        {
            double pre = 20 * log10(b.pre / 1073741824.0);

            printf("%-14s %6u Hz: %d sections, worst %.4f dB at %.0f Hz, peak %+.2f dB, preamp %+.2f dB\n",
                   name, rates[r], n, worst, wf, peak, pre);
            CHECK(worst <= 0.05, "%s at %u Hz: %.4f dB off RBJ at %.0f Hz", name, rates[r], worst, wf);
            CHECK(peak + pre <= -0.9 + 0.05, "%s at %u Hz: peak %+.2f with preamp %+.2f", name, rates[r], peak, pre);
        }
    }
}

int main(void)
{
    /* AutoEq's own HD 650 ParametricEQ shape (two shelves: left out in stage 1) */
    static const char hd650[] =
        "# Sennheiser HD 650 (oratory1990), AutoEq: github.com/jaakkopasanen/AutoEq\r\n"
        "Preamp: -6.1 dB\r\n"
        "Filter 1: ON LSC Fc 105 Hz Gain 5.5 dB Q 0.70\r\n"
        "Filter 2: ON PK Fc 194 Hz Gain -2.6 dB Q 0.52\r\n"
        "Filter 3: ON PK Fc 2088 Hz Gain 3.2 dB Q 2.11\r\n"
        "Filter 4: ON PK Fc 4462 Hz Gain -3.6 dB Q 3.15\r\n"
        "Filter 5: ON PK Fc 7059 Hz Gain -1.9 dB Q 2.42\r\n"
        "Filter 6: ON PK Fc 10235 Hz Gain 2.3 dB Q 1.40\r\n"
        "Filter 7: ON HSC Fc 10000 Hz Gain 1.4 dB Q 0.70\r\n"
        "Filter 8: OFF PK Fc 30 Hz Gain 5.0 dB Q 1.00\r\n";
    static const want_t w_hd650[] = { { 194, -2.6, 0.52 }, { 2088, 3.2, 2.11 }, { 4462, -3.6, 3.15 },
                                      { 7059, -1.9, 2.42 }, { 10235, 2.3, 1.40 } };
    /* what Echo Library writes: PK only, ten, the shelves converted */
    static const char iem[] =
        "# Moondrop Aria (crinacle), AutoEq: github.com/jaakkopasanen/AutoEq\n"
        "Preamp: -7.2 dB\n"
        "Filter 1: ON PK Fc 22 Hz Gain 6.9 dB Q 0.55\n"
        "Filter 2: ON PK Fc 120 Hz Gain -3.1 dB Q 0.71\n"
        "Filter 3: ON PK Fc 450 Hz Gain 1.4 dB Q 1.30\n"
        "Filter 4: ON PK Fc 1250 Hz Gain -2.2 dB Q 2.00\n"
        "Filter 5: ON PK Fc 2800 Hz Gain 4.1 dB Q 1.80\n"
        "Filter 6: ON PK Fc 5600 Hz Gain -6.3 dB Q 4.50\n"
        "Filter 7: ON PK Fc 8000 Hz Gain 3.3 dB Q 3.00\n"
        "Filter 8: ON PK Fc 11000 Hz Gain -1.5 dB Q 1.00\n"
        "Filter 9: ON PK Fc 15000 Hz Gain 2.0 dB Q 0.80\n"
        "Filter 10: ON PK Fc 19000 Hz Gain -4.0 dB Q 0.60\n"
        "Filter 11: ON PK Fc 60 Hz Gain 1.0 dB Q 1.00\n";
    static const want_t w_iem[] = { { 22, 6.9, 0.55 }, { 120, -3.1, 0.71 }, { 450, 1.4, 1.30 }, { 1250, -2.2, 2.00 },
                                    { 2800, 4.1, 1.80 }, { 5600, -6.3, 4.50 }, { 8000, 3.3, 3.00 },
                                    { 11000, -1.5, 1.00 }, { 15000, 2.0, 0.80 }, { 19000, -4.0, 0.60 } };
    /* clamps: +15 dB -> +12, Q 12 -> 10, Q 0.05 -> 0.13, 10 Hz -> 20 Hz; extremes at low Fc and high Q */
    static const char wild[] =
        "Filter 1: ON PK Fc 10 Hz Gain 15 dB Q 0.05\n"
        "Filter 2: ON PEQ Fc 20 Hz Gain -12.04 dB Q 6\n"
        "Filter 3: ON PK Fc 3000 Hz Gain -14 dB Q 12\n";
    static const want_t w_wild[] = { { 20, 12, 0.13 }, { 20, -12.0, 6 }, { 3000, -12, 10 } };

    run("HD 650", hd650, 5, 2, 0, w_hd650);
    run("Aria", iem, 10, 0, 1, w_iem);
    run("clamps", wild, 3, 0, 0, w_wild);
    CHECK(H.clamped == 5, "clamps: %d values clamped, want 5", H.clamped);
    host_text = 0;
    snprintf(g_cfg.eq_file, sizeof g_cfg.eq_file, "missing");
    eq_file(EQ_HP_READ);
    CHECK(host_file.n == 0, "a missing file: %u filters", (unsigned)host_file.n);
    CHECK(!s_seen_mid, "a half-read file was in the shared block %d times", s_seen_mid);
    printf("%s\n", s_fail ? "test_eq_file: FAILED" : "test_eq_file: all passed");
    return s_fail != 0;
}
