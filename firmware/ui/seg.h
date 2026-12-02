/*
 * seg.h -- seven-segment digits (Ghost, the Retro redesign; docs/LAYOUTS.md text seg=WxHxT), a static copy
 * in each overlay that draws them (ui/layout.c: Now Playing, the lay overlay; ui/idle.c: the idle clock,
 * viz), so core A carries none of it.
 *
 * s's digits, ':' and '-', each w x h with stroke t (the corners open), their bottom at base: the lit
 * segments in c over all seven in g (g == c: none unlit; a '-' place's unlit one is its middle alone); a
 * colon is two t x t squares at 30 % and 70 % of the height. After a space, the rest in s8 beside the top
 * ("PM"). Returns the width.
 */
#ifndef RECHORD_UI_SEG_H
#define RECHORD_UI_SEG_H

#include "ui/frame.h"

static int seg_draw(int x, int base, int w, int h, int t, const char *s, uint16_t c, uint16_t g)
{
    static const uint8_t k_d[10] = { 0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F };
    int y = base - h, m = (h - t) / 2, x0 = x;

    for (; *s && *s != ' '; s++) {
        unsigned on, all;

        if (*s == ':') {
            ui_fill(x, y + h * 3 / 10, t, t, c);
            ui_fill(x, y + h * 7 / 10 - t, t, t, c);
            x += 2 * t;
            continue;
        }
        if ((uint8_t)*s >= 0x80u) {       /* (UTF-8: U+2212, the minus a time's "-2:31" has, is a '-'; other
                                             letters take no place) */
            if ((uint8_t)s[0] != 0xE2u || (uint8_t)s[1] != 0x88u || (uint8_t)s[2] != 0x92u)
                continue;
            s += 2;
            on = all = 0x40u;
        } else {
            on = *s == '-' ? 0x40u : *s >= '0' && *s <= '9' ? k_d[*s - '0'] : 0u;
            all = on | (g == c ? 0u : *s == '-' ? 0x40u : 0x7Fu);
        }
        for (int k = 0; k < 7; k++) {    /* a top, b c the right, d bottom, e f the left, g middle */
            int hz = k == 0 || k == 3 || k == 6, lo = k == 2 || k == 4;

            if (!((all >> k) & 1u))
                continue;
            ui_fill(x + (hz ? t : k == 1 || k == 2 ? w - t : 0),
                    y + (k == 0 ? 0 : k == 3 ? h - t : k == 6 ? m : lo ? m + t : t),
                    hz ? w - 2 * t : t, hz ? t : lo ? h - m - 2 * t : m - t, (on >> k) & 1u ? c : g);
        }
        x += w + t;
    }
    if (*s == ' ')
        ui_text(&font_s8, x + 2, y + 8, 40, 0, s + 1, c, y, base);
    return x - x0;
}

#endif
