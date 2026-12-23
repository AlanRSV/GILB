/*
 * play_order.h -- the order a list longer than the play queue is played in (ui/lib_ui.c gives it to the
 * queue Q_MAX rows at a time): its own order, or shuffled over the whole list without a table of it.
 */
#ifndef RECHORD_PLAY_ORDER_H
#define RECHORD_PLAY_ORDER_H

#include <stdint.h>

typedef struct { uint32_t total, i0, off, key; } play_order_t;   /* total: the list's rows (>= 1) */

/* The row to play i-th: in the list's order from row off on and round again (key 0), or mixed: each run
 * of `total` from i0 on is every row once, in an order of its own. (A bijection of the numbers below the
 * next power of two, taken again while it gives one past the list.) */
static inline uint32_t order_row(const play_order_t *o, uint32_t i)
{
    uint32_t j = i - o->i0, key, m = 1, h = 1;

    if (o->key) {
        key = o->key + j / o->total * 0x9E3779B9u;
        j %= o->total;
        while (m < o->total - 1u) {
            m = m << 1 | 1u;
            h++;
        }
        do {
            for (int k = 0; k < 4; k++) {
                j = (j + (key >> 8 * k)) * 0x2C1B3C6Du & m;
                j ^= j >> h / 2u;
            }
        } while (j >= o->total);
    }
    return (j + o->off) % o->total;
}

/* Row r is the i-th; the others follow in the list's order (key 0) or mixed by the key. */
static inline void order_anchor(play_order_t *o, uint32_t i, uint32_t r, uint32_t key)
{
    o->i0 = i;
    o->off = 0;
    o->key = key;
    o->off = r + o->total - order_row(o, i);
}

/* The end of the round the i-th belongs to: the first i after it. */
static inline uint32_t order_end(const play_order_t *o, uint32_t i)
{
    uint32_t x = o->key ? 0u : o->off % o->total;

    return o->i0 + ((i - o->i0 + x) / o->total + 1u) * o->total - x;
}

/* The library list playing (ui/lib_ui.c's; QUEUE.BIN keeps it, so its round goes on after a power-off). */
typedef struct {
    uint8_t vol, sec, from_list, genre;
    uint32_t first;                  /* rows [first, first + o.total) of sec, or a playlist's entries */
    play_order_t o;                  /* the i-th to play: row first + order_row(&P.o, i) */
    uint32_t n, start;               /* get_row, get_entry: i below n given to the queue; the first heard */
    uint32_t ga, gn, gk, gj, gfirst, gcount;  /* genre: albums [ga, ga + gn) of sec (GENALB, YEARALB) */
    char file[32];                   /* the playlist's (lib_list_t file) */
} lib_play_t;
extern lib_play_t g_lib_play;

#endif
