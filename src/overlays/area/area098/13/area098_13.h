#ifndef OVERLAY_WORLD02_AREA098_13_H
#define OVERLAY_WORLD02_AREA098_13_H

/* The world02/area098/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

/* The work-window byte offset and row stride this overlay scans. */
#define SCRATCH_ROW_OFFSET    0x00
#define SCRATCH_ROW_STRIDE    0x1C

/* The work-window byte offset, row stride and row count this overlay clears. */
#define SCRATCH_COLUMN_OFFSET 0
#define SCRATCH_COLUMN_STRIDE 0x18
#define SCRATCH_COLUMN_COUNT  8

#include "area/effects.h"

#define AREA_SPIN_RADIUS     16
#define AREA_SPIN_PITCH      (RANDOM_MASK(0x7FF) - 0x400)
#define AREA_SPIN_SCALE_MASK 0x2
#define AREA_SPIN_SCALE_BASE 3
#define AREA_SPIN_FADE       0x20

/* D_801F5F68 */
extern Callback g_AreaDeisDissolveHandlers[];
/* D_801F5F7C */
extern Callback g_AreaDeisRayHandlers[];
/* D_801F5F88 */
extern Callback g_AreaDeisBurstHandlers[];
/* D_801F5FAC */
extern Callback g_AreaDeisMoteHandlers[];
extern void (*D_801F5FBC[])(void* slot);

/* One of the slots at AREA_WORK, 0x38 bytes each: a streak drawn between two points. */
typedef struct AreaStreakSlot {
    u8     active;     /* 0x00 - 0 marks a free slot */
    u8     type;       /* 0x01 */
    u8     life;       /* 0x02 */
    u8     head_shade; /* 0x03 - shade at the first point */
    u8     tail_shade; /* 0x04 - shade at the second point */
    u8     unk_05[3];
    VECTOR head;   /* 0x08 */
    VECTOR tail;   /* 0x18 */
    s32    vel[3]; /* 0x28 */
    s32    unk_34;
} AreaStreakSlot;

ASSERT_SIZE(AreaStreakSlot, 0x38);

extern u8 D_801F6510;
extern u8 D_801F6514;

/* The trail points at AREA_WORK + 0x2000. */
#define AREA_TRAIL_DOTS MEM_PTR(TrailDot, AREA_WORK + 0x2000u)

extern u16 D_801F651C;

/* The per-image spawn step Area_UpdateSpawn runs between the slot claim and the slot pass. */
#define AREA_SPAWN_TICK             Area_DeisBurstDrawShards

#define AREA_SPAWN_SLOT_LIFE        0x10
#define AREA_SPAWN_SLOT_RADIUS      0x100
#define AREA_SPAWN_SLOT_CORE_SHADE  0x40
#define AREA_SPAWN_SLOT_RADIUS_STEP 0x10
/* func_801F40D0 */
void      Area_DeisSpawnRay(s32 unused);
/* func_801F4220 */
void      Area_DeisDrawRay(AreaStreakSlot* slot);
/* func_801F42E8 */
u8        Area_DeisDrawRays(void);
/* func_801F4490 */
void      Area_DeisDrawRing(WorldPos* pos, s32 orange_radius, s32 black_radius);
/* func_801F4D44 */
void      Area_DeisClearMotes(void);
/* func_801F5050 */
void      Area_DeisDrawWall(u8 level);
extern u8 D_8014554C[];

/* func_801F40A4 */
void        Area_DeisClearRays(void);
void        GFX_DrawColorFan(s32* pos, s16 origin, s32 flags);
/* func_801F48E8 */
void        Area_DrawYellowLine(s32* from, s32* to, u8 intensity);
void        func_801F4BC0(FallingSpark* slot);
/* func_801F4DBC */
void        Area_DeisInitMote(FallingSpark* slot);
/* func_801F4E7C */
s32         Area_DeisStepMotes(void);
/* func_801F4FEC */
void        Area_DeisMoteFall(FallingSpark* slot);
void        func_801F5580(s32 spin);
/* func_801F5940 */
extern void Area_DeisBurstDrawShards(void);

/* One row of the screen-capture table: the region the trail dots copy from. */
typedef struct CaptureRect {
    u16 x; /* 0x0 */
    u16 y; /* 0x2 */
    s16 w; /* 0x4 */
    s16 h; /* 0x6 */
} CaptureRect;

ASSERT_SIZE(CaptureRect, 8);

extern CaptureRect D_801F5F58[];
extern u8          D_801F6520;

#endif
