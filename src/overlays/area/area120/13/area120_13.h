#ifndef OVERLAY_WORLD03_AREA120_13_H
#define OVERLAY_WORLD03_AREA120_13_H

/* The world03/area120/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "sys/actor.h"
#include "overlays/area/worlds/world03.h"

extern u8 D_801F43B8[];

/* The image descriptor at the head of D_801F43B8: the rectangular area the
 * overlay stores, its x/y signed and its size unsigned. */
typedef union AreaScreenRect {
    RECT rect;

    struct {
        s16 x;
        s16 y;
        u16 w;
        u16 h;
    } box;
} AreaScreenRect;

ASSERT_SIZE(AreaScreenRect, 0x8);

#define AREA120_IMAGE_RECT ((AreaScreenRect*)D_801F43B8)

/* func_801F35B8 */
void Area_GaistInitSparks(void);
/* func_801F36B0 */
u8   Area_GaistRunSparks(void);

extern u8 D_801F43E4;

extern u16 D_801F4FD4;

/* The work window's effects: a byte table of 0x1C-byte records. */
#define AREA_EFFECT_COUNT  0x100
#define AREA_EFFECT_STRIDE 0x1C

/* One field effect record the steps animate: its active, timer and
 * state bytes, then the 16.16 position the steps move. */
typedef struct AreaEffect {
    u8  active;    /* 0x00 nonzero while the record is in use */
    u8  timer;     /* 0x01 counts down to the next state */
    u8  state;     /* 0x02 step index */
    u8  side;      /* 0x03 selects the direction */
    s32 speed;     /* 0x04 16.16 speed */
    u16 angle;     /* 0x08 direction, 0x1000 per turn */
    u16 unk_0A;    /* 0x0A */
    s32 x;         /* 0x0C 16.16 x */
    s32 z;         /* 0x10 16.16 z */
    s32 y;         /* 0x14 16.16 y */
    u8  unk_18[4]; /* 0x18 */
} AreaEffect;

ASSERT_OFFSET(AreaEffect, active, 0x00);
ASSERT_OFFSET(AreaEffect, timer, 0x01);
ASSERT_OFFSET(AreaEffect, state, 0x02);
ASSERT_OFFSET(AreaEffect, side, 0x03);
ASSERT_OFFSET(AreaEffect, speed, 0x04);
ASSERT_OFFSET(AreaEffect, angle, 0x08);
ASSERT_OFFSET(AreaEffect, x, 0x0C);
ASSERT_OFFSET(AreaEffect, z, 0x10);
ASSERT_OFFSET(AreaEffect, y, 0x14);
ASSERT_SIZE(AreaEffect, AREA_EFFECT_STRIDE);

/* One rising tile in the area work window: a screen position, a growth step clipped by
 * the height table, and an RGB555 colour the state nibble brightens. */
typedef struct AreaRiseTile {
    u8  flags; /* 0x00 bit 0 active, bits 4-7 state */
    u8  timer; /* 0x01 counts down to the next state */
    u16 color; /* 0x02 RGB555 */
    u16 x;     /* 0x04 */
    u16 y;     /* 0x06 */
    u16 step;  /* 0x08 grows by 2 each frame */
    s16 limit; /* 0x0A index into D_801F4F34 */
} AreaRiseTile;

ASSERT_OFFSET(AreaRiseTile, timer, 0x01);
ASSERT_OFFSET(AreaRiseTile, color, 0x02);
ASSERT_OFFSET(AreaRiseTile, x, 0x04);
ASSERT_OFFSET(AreaRiseTile, y, 0x06);
ASSERT_OFFSET(AreaRiseTile, step, 0x08);
ASSERT_OFFSET(AreaRiseTile, limit, 0x0A);
ASSERT_SIZE(AreaRiseTile, 0x0C);

/* The height limit of each rising tile, by the row's limit index. */
extern s16 D_801F4F34[];

/* Queues the effect's sprite at its 16.16 position. */
/* func_801F3468 */
void Area_GaistDrawSpark(AreaEffect* effect);

/* g_GameEntryState and the byte after it, read as one word. */
extern u32 g_GameEntryStateWord;
extern u8  D_801EB748[];
extern u8  D_801F4404[];
extern u8  D_801F4405[];

/* func_801F3630 */
void Area_GaistAddSpark(void);

/* func_801F3F5C */
void Area_GaistDrawPulse(s32 part, s32 span, s32 phase_step, s32 offset);

#endif
