/*
 * queue.h -- what plays next: up to Q_MAX tracks as file refs (fs.h), from one
 * folder (sorted, starting at the chosen file) or from a folder and everything
 * under it (each folder's files, then its subfolders, depth first, sorted).
 * Shuffle (g_cfg.shuffle) and Repeat (g_cfg.repeat: off, all, one track) are apart: any two together.
 *
 * Two positions: the track being heard (the UI's), and the next one to hand to
 * the audio engine, which runs a few tracks ahead for gapless playback.
 */
#ifndef RECHORD_QUEUE_H
#define RECHORD_QUEUE_H

#include <stdint.h>

#include "fs.h"

#define Q_MAX 400
#define Q_DEPTH 8                            /* folder levels below the root of a tree */

enum { Q_REP_OFF = 0, Q_REP_ALL, Q_REP_ONE };   /* g_cfg.repeat */
/* The source of a queue: none more, a folder, a tree, a library list (LIB: goes on in the order given,
 * MIX: the library gives it in g_cfg.shuffle's order). */
enum { QC_NONE, QC_FOLDER, QC_TREE, QC_LIB, QC_MIX };

/* 0, or FS_ERR_*. *incomplete: the folder held more than the queue takes. skip: the listing page to
 * start at (dirlist.h: the one holding start), so a track past the first Q_MAX can start the queue. */
int queue_from_folder(const char *path, const fs_ref_t *folder, const fs_ref_t *start, int skip, int *incomplete);
int queue_from_tree(const char *path, const fs_ref_t *folder, int *incomplete);
/* n tracks from get(i) (the library's lists), from i = start on: 0, or FS_ERR_*. A track get()
 * cannot give (-1) is left out. cont: QC_NONE, or QC_LIB / QC_MIX: the list goes on past Q_MAX (ap_lib_more,
 * ui/lib_ui.c). */
int queue_from_list(int n, int start, int (*get)(int i, fs_ref_t *r, int *kind), int cont);
/* The library's: get(from..to-1) appended while there is room; returns the next i. */
int queue_add_list(int from, int to, int (*get)(int i, fs_ref_t *r, int *kind));
/* Play next (next = 1: after the track heard, or after the one the engine has read ahead) or add to
 * the end (next = 0): get(0..n-1) while there is room (in order, the heard tracks make room). The
 * number added. The queue's going on past Q_MAX ends, but for a folder's or tree's after a play next. */
int queue_insert(int next, int n, int (*get)(int i, fs_ref_t *r, int *kind));
void queue_clear(void);

/* Positions count from the queue's start: past Q_MAX tracks the first ones are dropped (queue.c),
 * so the ones held are [queue_first(), queue_count()). */
int queue_count(void);
int queue_first(void);
uint32_t queue_rnd(void);
int queue_wraps(void);                       /* Repeat all goes back to queue_first() (the whole list is held) */
void queue_reorder(void);                    /* g_cfg.shuffle changed: a new order, the current track first */

/* The next track for the audio engine: 0, or -1 at the end of the queue. *pos is
 * its place in play order (what queue_heard/next/prev take). */
int queue_take(fs_ref_t *ref, int *kind, int *pos);
/* Restart the hand-out at play-order position pos. */
void queue_seek(int pos);
/* The audio engine says which position is being heard now. */
void queue_heard(int pos);
int queue_pos(void);
/* Positions for the next / previous track buttons (repeat-all wraps); -1 = none. */
int queue_next_pos(void);
int queue_prev_pos(void);
/* Track at a play-order position. */
const fs_ref_t *queue_ref(int pos);

#endif
