#ifndef OVERLAY_SCENARIO_SCENA08_00_H
#define OVERLAY_SCENARIO_SCENA08_00_H

/* The scenario/scena08/00 overlay's local declarations. Only this image
 * includes the file. */

#include "overlays/scenario/scenario.h"
#include "engine/game/00/game_00.h"
#include "area/effects.h"
#include "shared/AreaSprite.h"

#define SCRATCH_ROW_STRIDE 0x28
#define SCRATCH_ROW_OFFSET 0x00

extern u16      D_800E4C1E;
extern u8       D_80144EC8[];
extern u8       D_80145FD0;
extern u8       D_80148660;
/* D_801FE894 */
/* D_801FE8D0 */
extern Callback g_SceneBillboardModes[];
/* D_801FE8E4 */
extern Callback g_SceneSweepTrailSteps[];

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

#define SCENE_BILLBOARDS    AREA_WORK_AS(Scena08Billboard)

/* The SCENA08_SPARK_COUNT falling sparks at AREA_WORK; FallingSpark is in scenario.h. */
#define SCENA08_SPARK_COUNT 8U

/* The panel trail work record: the same 32-point record scena07 keeps after its sparks. */
#define SCENA08_TRAIL       MEM_PTR(Trail, AREA_WORK + SCENA08_SPARK_COUNT * sizeof(FallingSpark))

extern void (*g_SceneAdultSparkSteps[])(FallingSpark* spark);

/* D_801FE908 */
extern Callback g_SceneVignetteModes[];
/* D_801FE910 */
extern Callback g_SceneShadowLeapModes[];

/* D_801FE938 */
extern Callback g_SceneSlashLineModes[];
/* D_801FE9A0 */
extern u8       g_SceneReunionRecords[];
/* D_801FE9C0 */
/* D_801FE9EC */
extern u16      g_SceneRippleWaves[];
/* D_801FEA6C */
extern u8       g_SceneActiveCamSlot;
/* D_801FEA70 */
extern u8       g_SceneSavedFacing;
/* D_801FEA74 */
extern s32      g_SceneSavedPosX;
/* D_801FEA78 */
extern s32      g_SceneSavedPosY;
/* The party battle order the transition restores when it ends. */
/* D_801FEA7C */
extern u8       g_SceneReunionOrder[2];

/* func_801F8D98 */
void Trail_Update(Trail* trail);

void Trail_Draw(Trail* trail);
/* func_801FE12C */
void Scene_ReplacePassportWithOldPassport(void);

/* The two screen-effect steps of 348.c. */
#define SCENA08_SCREEN_EFFECT_STEP(work, step)                                                           \
    Scene_DrawRippleDisc((s16)SELF(Actor)->screen_x, SELF(Actor)->screen_y, (s16)SELF(Actor)->sort_key); \
    (work) = g_Self;                                                                                     \
    (work)->sort_key += (step);                                                                          \
    if (--(work)->frame_cells == 0) {                                                                    \
        Actor_Clear();                                                                                   \
    }

/* The two sparkle steps of 348.c: stir the seed, advance the frame counters and move to the next mode after `reset` frames. They differ only in `reset`. */
#define SCENA08_SPARKLE_STEP(count, timer, reset)            \
    Scene_StepRippleOrb();                                   \
    SELF(Actor)->script_pc += RANDOM_MASK(BYTE_MASK);        \
    if ((SELF(Actor)->frame_cells & 3) == 0) {               \
        SELF(Actor)->script_section += 1;                    \
    }                                                        \
    (count)                  = SELF(Actor)->sort_key + 1;    \
    (timer)                  = SELF(Actor)->frame_cells - 1; \
    SELF(Actor)->frame_cells = (timer);                      \
    SELF(Actor)->sort_key    = (count);                      \
    if ((timer) == 0) {                                      \
        SELF(Actor)->frame_cells = (reset);                  \
        SELF(Actor)->header.mode += 1;                       \
    }

/* The two sparkle starts of 348.c: seed the frame counters, stir the seed 0x40 times and play `cue`. They differ only in `cue`. */
#define SCENA08_SPARKLE_START(i, cue)                     \
    SELF(Actor)->frame_cells = 0x20;                      \
    SELF(Actor)->sort_key    = 0;                         \
    SELF(Actor)->script_pc   = 0;                         \
    for ((i) = 0; (i) < 0x40; (i)++) {                    \
        SELF(Actor)->script_pc += RANDOM_MASK(BYTE_MASK); \
        Scene_PushRippleWave(SELF(Actor)->script_pc);     \
    }                                                     \
    SELF(Actor)->script_section = 0;                      \
    SND_SEPlay(cue);                                      \
    SELF(Actor)->header.mode += 1;

extern u8 D_80181B17;
extern u8 D_80181B18;

void Scene_ModeEnterArea(void);
void Scene_ModeRun(void);
void Scene_ModeStart(void);

#endif
