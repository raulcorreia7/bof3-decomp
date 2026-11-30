#ifndef OVERLAY_SCENARIO_SCENA08_00_H
#define OVERLAY_SCENARIO_SCENA08_00_H

/* The scenario/scena08/00 overlay's local declarations. Only this image
 * includes the file. */

#include "overlays/scenario/scenario.h"
#include "engine/game/00/game_00.h"
#include "area/effects.h"
#include "overlays/area/shared/AreaSprite.h"
#define SCRATCH_ROW_STRIDE 0x28
#define SCRATCH_ROW_OFFSET 0x00

extern u16      D_800E4C1E;
extern s16      D_801448EE;
extern u8       D_80144EC8[];
extern u8       D_80145FD0;
extern u16      D_80146258;
extern u8       D_80148660;
extern u32      D_801F6C00;
/* D_801FE894 */
/* D_801FE8A0 */
extern Callback g_SceneActorModeRoutines[];
/* D_801FE8D0 */
extern Callback g_SceneActorMode2Routines[];
/* D_801FE8D8 */
extern Callback g_SceneActorStepRoutines[];
extern Callback D_801FE8E4[];

/* A billboard row of the sprite work table: the world point it stands on, its shade and its size word. */
typedef struct Scena08Billboard {
    u8     unk_00[3];    /* +0x00 */
    u8     shade;        /* +0x03 */
    VECTOR pos;          /* +0x04 */
    u8     unk_14[0x10]; /* +0x14 */
    u32    size;         /* +0x24 */
} Scena08Billboard;

ASSERT_OFFSET(Scena08Billboard, size, 0x24);
ASSERT_SIZE(Scena08Billboard, 0x28);

/* The SCENA08_SPARK_COUNT falling sparks at AREA_WORK; FallingSpark is in scenario.h. */
#define SCENA08_SPARK_COUNT 8U

/* The panel trail work record: the same 32-point record scena07 keeps at AREA_WORK + 0xE0. */
#define SCENA08_TRAIL       MEM_PTR(Trail, AREA_WORK + 0xE0)

extern void (*D_801FE8FC[])(FallingSpark* spark);

/* func_801F7DE8 */
void          Scene_BillboardsClear(void);
/* func_801F7E14 */
s32           Scene_BillboardsRun(void);
/* func_801F8AE8 */
void          Scene_SparkPoolClear(void);
/* func_801F8BF8 */
u8            Scene_SparksRun(void);
/* func_801F8B14 */
FallingSpark* Scene_SparkFindFree(void);
void          Scene_InitSpark(FallingSpark* spark);
void          func_801F81F4(u16 value);
void          func_801F823C(s16 x, s16 y, s16 half_height, s16 half_width);

void func_801F9688(void);

/* D_801FE908 */
extern Callback g_SceneActorMode3Routines[];
/* D_801FE910 */
extern Callback g_SceneActorMode4Routines[];

/* D_801FE938 */
extern Callback g_SceneActorMode5Routines[];
/* D_801FE964 */
extern Callback g_SceneFrameRoutines[];
/* D_801FE970 */
extern Callback g_SceneStateRoutines[];
extern u8       D_801FE9A0[];
/* D_801FE9C0 */
extern u16      D_801FE9EC[];
extern u8       D_801FEA6C;
extern u8       D_801FEA70;
extern s32      D_801FEA74;
extern s32      D_801FEA78;
/* The party battle order the transition restores when it ends. */
extern u8       D_801FEA7C[2];

/* func_801FE800 */
void Party_JoinRyuNinaReiAdult(void);

/* func_801F8964 */
void Scene_SparkDraw(FallingSpark* spark);
/* func_801F8D98 */
void Trail_Update(Trail* trail);

void Trail_Draw(Trail* trail);
/* func_801FA32C */
void Party_RebuildAllStats(void);
void func_801FE12C(void);

void func_801FA19C(WorldPos* pos, s32* vx);

void func_801F9F8C(WorldPos* pos, s32 unused, s16 jitter, s32 layer);

void func_801F85F0(s16 x, s16 y, s16 radius);
void func_801F8108(s32 x, s32 y);

/* The two screen-effect steps of 348.c. */
#define SCENA08_SCREEN_EFFECT_STEP(work, step)                                                  \
    func_801F85F0((s16)SELF(Actor)->screen_x, SELF(Actor)->screen_y, (s16)SELF(Actor)->unk_32); \
    (work) = g_Self;                                                                            \
    (work)->unk_32 += (step);                                                                   \
    if (--(work)->frame_cells == 0) {                                                           \
        func_80196070();                                                                        \
    }

/* The two sparkle steps of 348.c: stir the seed, advance the frame counters and move to the next mode after `reset` frames. They differ only in `reset`. */
#define SCENA08_SPARKLE_STEP(count, timer, reset)            \
    func_801F8534();                                         \
    SELF(Actor)->script_pc += RANDOM_MASK(BYTE_MASK);        \
    if ((SELF(Actor)->frame_cells & 3) == 0) {               \
        SELF(Actor)->unk_2C += 1;                            \
    }                                                        \
    (count)                  = SELF(Actor)->unk_32 + 1;      \
    (timer)                  = SELF(Actor)->frame_cells - 1; \
    SELF(Actor)->frame_cells = (timer);                      \
    SELF(Actor)->unk_32      = (count);                      \
    if ((timer) == 0) {                                      \
        SELF(Actor)->frame_cells = (reset);                  \
        SELF(Actor)->header.mode += 1;                       \
    }

/* The two sparkle starts of 348.c: seed the frame counters, stir the seed 0x40 times and play `cue`. They differ only in `cue`. */
#define SCENA08_SPARKLE_START(i, cue)                     \
    SELF(Actor)->frame_cells = 0x20;                      \
    SELF(Actor)->unk_32      = 0;                         \
    SELF(Actor)->script_pc   = 0;                         \
    for ((i) = 0; (i) < 0x40; (i)++) {                    \
        SELF(Actor)->script_pc += RANDOM_MASK(BYTE_MASK); \
        func_801F81F4(SELF(Actor)->script_pc);            \
    }                                                     \
    SELF(Actor)->unk_2C = 0;                              \
    SND_SEPlay(cue);                                      \
    SELF(Actor)->header.mode += 1;

extern u8 D_80181B17;
extern u8 D_80181B18;

#endif
