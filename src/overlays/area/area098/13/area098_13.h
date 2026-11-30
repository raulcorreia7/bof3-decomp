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

/* One 0x38-byte slot of Area098Work.rays: a streak drawn between two points. */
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

/* The dissolve effect's tables: the captured image (at most 64 x 64 pixels) and the dot of each lit pixel. */
typedef struct AreaDeisDissolveWork {
    u16      pixels[64 * 64]; /* 0x0000 */
    TrailDot dots[64 * 64];   /* 0x2000 at most one dot per pixel */
} AreaDeisDissolveWork;

ASSERT_OFFSET(AreaDeisDissolveWork, dots, 0x2000);

/* The burst effect's tables: the glow discs the shared spawn-slot code claims and updates, then 16 spin triangles of 0x2C. */
typedef struct AreaDeisBurstWork {
    AreaSpawnSlot spawn_slots[AREA_SPAWN_SLOT_COUNT]; /* 0x000 8 slots of 0x18, ends at 0xC0 */
    SpinEffect    spins[16];                          /* 0x0C0 */
} AreaDeisBurstWork;

ASSERT_OFFSET(AreaDeisBurstWork, spins, 0xC0);

/* The area work memory (AREA_WORK) of this overlay. The four Deis effects (dissolve, ray, burst, mote) are separate tasks that run
 * one at a time, each clearing its own table from offset 0 when it starts, so they share the bytes. */
typedef union Area098Work {
    AreaDeisDissolveWork dissolve;
    AreaStreakSlot       rays[24]; /* 0x000 24 slots of 0x38 */
    AreaDeisBurstWork    burst;
    FallingSpark         motes[16]; /* 0x000 16 motes of 0x1C */
} Area098Work;

#define AREA098_WORK    MEM_PTR(Area098Work, AREA_WORK)

/* The trail points of the dissolve effect. */
#define AREA_TRAIL_DOTS (AREA098_WORK->dissolve.dots)

extern u16 D_801F651C;

/* The per-image spawn step Area_UpdateSpawn runs between the slot claim and the slot pass. */
#define AREA_SPAWN_TICK             Area_DeisBurstDrawShards

#define AREA_SPAWN_SLOT_LIFE        0x10
#define AREA_SPAWN_SLOT_RADIUS      0x100
#define AREA_SPAWN_SLOT_CORE_SHADE  0x40
#define AREA_SPAWN_SLOT_RADIUS_STEP 0x10
/* func_801F4D44 */
void      Area_DeisClearMotes(void);
/* func_801F5050 */
void      Area_DeisDrawWall(u8 level);
extern u8 D_8014554C[];

void        GFX_DrawColorFan(s32* pos, s16 origin, s32 flags);
/* func_801F48E8 */
void        Area_DrawYellowLine(s32* from, s32* to, u8 intensity);
void        func_801F4BC0(FallingSpark* slot);
/* func_801F4DBC */
void        Area_DeisInitMote(FallingSpark* slot);
/* func_801F4E7C */
s32         Area_DeisStepMotes(void);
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
