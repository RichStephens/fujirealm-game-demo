#ifndef TILES_H
#define TILES_H

#include "rt_state.h"
#include "gime.h"

#define TILE_ROW_BYTES ((unsigned)TILE_H * BYTES_PER_ROW)

/* Items, creatures, other players, the local player and shots in view. */
#define MAX_SPRITES 32

struct sprite {
    unsigned char x;
    unsigned char y;
    unsigned char img; /* art image number (art.h) */
};

/* Creature animation phase (0 or 1), set by the game loop. */
extern unsigned char sprite_anim;

/* This frame's sprites, in drawing order, and the previous frame's. */
extern struct sprite spr_next[MAX_SPRITES];
extern unsigned char spr_next_n;
extern struct sprite spr_prev[MAX_SPRITES];
extern unsigned char spr_prev_n;

/* Moves spr_next to spr_prev and rebuilds it with what is in the view whose
 * top-left is world (vx, vy); (px, py) and facing are the local player's.
 * Returns 1 if it changed. */
unsigned char sprites_update(const struct rt_state *st, unsigned vx,
                             unsigned vy, unsigned char px, unsigned char py,
                             unsigned char facing);

/* A local player gliding between tiles (Atari pm_update_glide) is not in
 * spr_next: GLIDE_GHOST entries get the cells it overlaps repainted, then the
 * renderer draws glide_img, a part per cell. glide_part(k), k 0..3, returns 0
 * for an empty part, else sets its cell (gp_x, gp_y), offset in the image
 * (gp_src), place in the cell (gp_dx bytes, gp_dy lines) and size (gp_w
 * bytes, gp_h lines). */
#define GLIDE_GHOST 0x70 /* low 4 bits: frame count */
extern unsigned char glide_on;
extern unsigned char glide_img;
extern unsigned char gp_x, gp_y, gp_src, gp_dx, gp_dy, gp_w, gp_h;
unsigned char glide_part(unsigned char k);

/* Advances the glide and adds the player to spr_next, or its ghosts while it
 * glides. seen: the world state has arrived. */
void glide_player(unsigned char seen, unsigned char px, unsigned char py,
                  unsigned char img);

/* The redraw renderer's glide drawing: the view's top-left cell and the
 * draw buffer's first block. */
void glide_draw_buffer(unsigned vx, unsigned vy, unsigned char base);

/* Adds a sprite to spr_next if it is in the view sprites_update was given. */
void add_sprite(unsigned char x, unsigned char y, unsigned char img);

/* Cells a renderer must repaint. The caller zeroes dirty_n. */
#define MAX_DIRTY 24
extern unsigned char dirty_x[MAX_DIRTY];
extern unsigned char dirty_y[MAX_DIRTY];
extern unsigned char dirty_n;

/* Adds cell (x, y) once. Returns 0 when the list is full. */
unsigned char dirty_add(unsigned char x, unsigned char y);

/* Adds the cells where the sprites in was differ from spr_next. Returns 0
 * when the list is full. */
unsigned char dirty_sprites(const struct sprite *was, unsigned char nwas);

/* The glide is in player.c, the rest above in sprites.c, the rest below in
 * redraw.c (game only). */

/* Copies a 16x16 art image (8-byte rows) to dst, rows stride bytes apart.
 * Inside the GFX bracket. */
void copy_tile(unsigned char *dst, const unsigned char *src, unsigned stride);

/* As copy_tile, but color 0 pixels leave dst as it was. */
void draw_sprite(unsigned char *dst, const unsigned char *src, unsigned stride);

/* draw_sprite of w bytes by h lines, src pointing into the image. */
void draw_sprite_part(unsigned char *dst, const unsigned char *src,
                      unsigned stride, unsigned char w, unsigned char h);

/* draw_sprite of sprite image img from the art mapped at window address art,
 * in the other-player colors when img has ART_RECOLOR. Skips GLIDE_GHOST. */
void put_sprite(unsigned char *dst, const unsigned char *art, unsigned char img,
                unsigned stride);

/* Draws the live playfield: a PLAYFIELD_COLS x PLAYFIELD_ROWS viewport whose
 * top-left is (cam_x, cam_y) inside the terrain cache (origin_x/origin_y
 * are the cache's world origin) from the art block, with spr_next. While the
 * view stays put, only cells whose sprites or terrain (st's changed cells)
 * changed are redrawn; full != 0 redraws everything. */
void draw_world(const unsigned char *terrain, unsigned origin_x,
                unsigned origin_y, unsigned char cam_x, unsigned char cam_y,
                const struct rt_state *st, unsigned char full);

#endif
