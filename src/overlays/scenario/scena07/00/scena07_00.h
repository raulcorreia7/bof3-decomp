#ifndef OVERLAY_SCENARIO_SCENA07_00_H
#define OVERLAY_SCENARIO_SCENA07_00_H

/* The scenario/scena07/00 overlay's local declarations. Only this image
 * includes the file. */

#include "overlays/scenario/scenario.h"
#include "area/effects.h"

void            func_801F3C3C(s32 value);
/* func_801F8358 */
void            Scene_RunActorEvent(void);
extern u16      D_800E4C1E;
extern s8       D_80144EC0;
/* D_801FDD3C */
extern Callback g_SceneActorStepHandlers[];
extern Callback D_801FDD48[];
extern Callback D_801FDD50[];
extern Callback D_801FDD70[];
extern Callback D_801FDD8C[];
extern Callback D_801FDDAC[];
extern Callback D_801FDDB4[];
extern Callback D_801FDDC0[];
extern Callback D_801FDDC8[];
extern Callback D_801FDDD0[];
extern void (*D_801FDDF0[])(FallingSpark* spark);

/* One 32-byte row of SceneSphereWork.effects; a row is free while active is 0. */
typedef struct SceneEffectRow {
    u8  active; /* +0x00 */
    u8  unk_1;  /* +0x01 */
    u8  unk_2;  /* +0x02 */
    u8  unk_3;  /* +0x03 */
    s32 x;      /* +0x04 */
    s32 y;      /* +0x08 */
    s32 unk_C;  /* +0x0C */
    s32 unk_10; /* +0x10 */
    s32 unk_14; /* +0x14 */
    s32 unk_18; /* +0x18 */
    s32 unk_1C; /* +0x1C */
} SceneEffectRow;

ASSERT_OFFSET(SceneEffectRow, x, 0x04);
ASSERT_OFFSET(SceneEffectRow, unk_1C, 0x1C);
ASSERT_SIZE(SceneEffectRow, 0x20);

/* The spawn rows func_801FC094 reads. */
typedef struct SceneTimerSpawn {
    u16 x;     /* +0x0 */
    u16 y;     /* +0x2 */
    s16 timer; /* +0x4 */
} SceneTimerSpawn;

ASSERT_OFFSET(SceneTimerSpawn, y, 0x02);
ASSERT_OFFSET(SceneTimerSpawn, timer, 0x04);
ASSERT_SIZE(SceneTimerSpawn, 6);
extern u8              D_801FDD7C[];
extern u8              D_801FDD84[];
extern u8              D_801FDD9C[];
extern u8              D_801FDDA4[];
/* D_801FDE10 */
extern Callback        g_SceneFrameHandlers[];
/* D_801FDE1C */
extern Callback        g_SceneStateHandlers[];
extern SceneTimerSpawn D_801FDE40[12];
extern u8              D_801FDE88[4];
extern u8              D_801FDE8C[];
extern u8              D_801FDF7C[];
/* D_801FDF8C */
extern u8              D_801FDFC4;

/* The record D_801FDFBC points at: a world position the burst draws around and its size. */
typedef struct Scena07Burst {
    VECTOR pos;
    u16    unk_10;
} Scena07Burst;

ASSERT_SIZE(Scena07Burst, 0x14);

/* The burst position record the start step fills. */
#define SCENA07_BURST_RECORD (&SCENE_SPHERE_WORK->burst)

extern Scena07Burst* D_801FDFBC;

/* The burst buffer D_801FDFC0 points at, at D_800E4C24. */
typedef struct Scena07BurstBuffer {
    VECTOR  pos;           /* 0x000 */
    DVECTOR points[8][32]; /* 0x010 */
    u8      shade[8][32];  /* 0x410 */
    u16     angle;         /* 0x510 */
    u8      pad_512[2];
    s32     unk_514; /* 0x514 */
    s32     unk_518; /* 0x518 */
    s32     unk_51C; /* 0x51C */
} Scena07BurstBuffer;

ASSERT_OFFSET(Scena07BurstBuffer, points, 0x10);
ASSERT_OFFSET(Scena07BurstBuffer, shade, 0x410);
ASSERT_OFFSET(Scena07BurstBuffer, angle, 0x510);
ASSERT_OFFSET(Scena07BurstBuffer, unk_514, 0x514);
ASSERT_SIZE(Scena07BurstBuffer, 0x520);

/* The area work memory (AREA_WORK) of this overlay: each table sits where its code puts it; the vertex and quad tables are the burst sphere. */
typedef struct SceneSphereWork {
    FallingSpark       sparks[8];   /* 0x000 */
    Trail              panel_trail; /* 0x0E0 32 points of 0x18 bytes */
    u8                 pad_420[4];
    Scena07BurstBuffer burst_buffer; /* 0x424 */
    u8                 pad_944[4];
    Scena07Burst       burst;         /* 0x948 */
    SceneEffectRow     effects[64];   /* 0x95C */
    SVECTOR            vertices[482]; /* 0x115C pole, 15 rings of 32, pole */
    DVECTOR            screen[482];   /* 0x206C one projected point per vertex */
    u16                quads[512][4]; /* 0x27F4 32 cap + 14 x 32 band + 32 cap quads */
    u8                 shade[482];    /* 0x37F4 one tone per vertex; D_800E81D8 follows after 2 pad bytes */
    u8                 pad_39D6[2];
    s32                normal[3]; /* 0x39D8 the light direction D_800E81D8..D_800E81E0 */
} SceneSphereWork;

ASSERT_OFFSET(SceneSphereWork, panel_trail, 0x0E0);
ASSERT_OFFSET(SceneSphereWork, burst_buffer, 0x424);
ASSERT_OFFSET(SceneSphereWork, burst, 0x948);
ASSERT_OFFSET(SceneSphereWork, effects, 0x95C);
ASSERT_OFFSET(SceneSphereWork, vertices, 0x115C);
ASSERT_OFFSET(SceneSphereWork, screen, 0x206C);
ASSERT_OFFSET(SceneSphereWork, quads, 0x27F4);
ASSERT_OFFSET(SceneSphereWork, shade, 0x37F4);
ASSERT_OFFSET(SceneSphereWork, normal, 0x39D8);

#define SCENE_SPHERE_WORK MEM_PTR(SceneSphereWork, AREA_WORK)

extern s16                 D_800E595C;
extern s16                 D_800E595E;
extern s16                 D_800E5960;
extern s32                 D_800E81D8;
extern s32                 D_800E81DC;
extern s32                 D_800E81E0;
extern Scena07BurstBuffer* D_801FDFC0;
void                       func_801F9330(Scena07BurstBuffer* buffer);

/* The burst rotation step func_801F7960 and func_801F7C9C share. Every change must keep both members matching. */
static inline void Scene_TurnBurst(s32 step) {
    func_801F9330(D_801FDFC0);
    if (SELF(Actor)->vel.x >= 9) {
        D_801FDFC0->angle += step;
    }
    if (--SELF(Actor)->vel.x == 0) {
        func_80196070();
    }
}

/* func_801F81D4 */
void Scene_SparkDraw(FallingSpark* spark);

/* The position setup func_801F7A30 and func_801F7D6C share. Every change must keep both members matching. */
static inline void Scene_PlaceAtLead(void) {
    SELF(Actor)->pos.x.fixed = g_Game.members[0].pos.x.fixed;
    SELF(Actor)->pos.y.fixed = g_Game.members[0].pos.y.fixed;
    {
        Coord sample_x = {SELF(Actor)->pos.x.fixed};
        Coord sample_y = {SELF(Actor)->pos.y.fixed};

        SELF(Actor)->pos.z.fixed = Area_HeightSample(sample_x.fixed, sample_y.fixed) << 16;
    }
}

/* func_801F88B8 */
void Trail_Update(Trail* trail);

void      Trail_Draw(Trail* trail);
extern u8 D_801FDFC8;

/* The panel's trail in the work memory: 32 points of 0x18 bytes. kept: a folded constant, so a symbol cannot replace it without growing every panel step. */
#define SCENA07_TRAIL (&SCENE_SPHERE_WORK->panel_trail)

/* The panel fade step func_801F72E0 and func_801F80F0 share. Every change must keep both members matching. */
#define SCENA07_PANEL_FADE_STEP()    \
    Trail_Update(SCENA07_TRAIL);     \
    Trail_Draw(SCENA07_TRAIL);       \
    D_800E4C1E -= 0xC;               \
    if (--SELF(Actor)->timer == 0) { \
        SELF(Actor)->header.step++;  \
    }

/* The panel brighten step func_801F724C and func_801F805C share. Every change must keep both members matching. */
#define SCENA07_PANEL_BRIGHTEN_STEP() \
    Trail_Update(SCENA07_TRAIL);      \
    Trail_Draw(SCENA07_TRAIL);        \
    D_800E4C1E += 6;                  \
    if (--SELF(Actor)->timer == 0) {  \
        SELF(Actor)->timer = 32;      \
        SELF(Actor)->header.step++;   \
    }

/* D_801FDD14 */

extern u8  D_80144EB8[];
extern u16 D_80146258;
extern void (*D_801FDDF0[])(FallingSpark* spark);
/* D_801FDFA0 */
extern u8       g_ScenePositions;
/* D_801FDFA8 */
extern Callback g_ScenePositionDispatch[];

#endif
