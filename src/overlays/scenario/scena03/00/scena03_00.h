#ifndef OVERLAY_SCENARIO_SCENA03_00_H
#define OVERLAY_SCENARIO_SCENA03_00_H

/* The scenario/scena03/00 overlay's local declarations. */
#include "overlays/scenario/scenario.h"
#include "engine/game/00/game_00.h"

/* The line record func_801F88FC draws at +0x0C of the task row. */
typedef struct Scena03Line {
    s16   radius;      /* +0x00 */
    s16   yaw;         /* +0x02 */
    s16   pitch;       /* +0x04 */
    s16   start_scale; /* +0x06 */
    s16   end_scale;   /* +0x08 */
    RGBU8 color;       /* +0x0A */
} Scena03Line;

ASSERT_OFFSET(Scena03Line, start_scale, 0x06);
ASSERT_OFFSET(Scena03Line, color, 0x0A);
ASSERT_SIZE(Scena03Line, 0x0E);

/* The head of the task row this scene reads as its line record. */
typedef struct Scena03Work {
    u8          pad_00[0x0C];
    Scena03Line line; /* +0x0C */
} Scena03Work;

ASSERT_OFFSET(Scena03Work, line, 0x0C);
ASSERT_SIZE(Scena03Work, 0x1A);

typedef struct Scena03Quad {
    Vec3S32 pos;        /* +0x00 centre */
    VECTOR  corner[4];  /* +0x0C the centre plus a rotated offset, placed by func_801F7FFC */
    s16     angle;      /* +0x4C offset direction */
    s16     rotation_y; /* +0x4E */
    s16     rotation_z; /* +0x50 */
    s16     length;     /* +0x52 offset length */
} Scena03Quad;

ASSERT_OFFSET(Scena03Quad, pos, 0x00);
ASSERT_OFFSET(Scena03Quad, corner, 0x0C);
ASSERT_OFFSET(Scena03Quad, angle, 0x4C);
ASSERT_OFFSET(Scena03Quad, length, 0x52);
ASSERT_SIZE(Scena03Quad, 0x54);

extern s8       D_80144EA0;
extern u8       D_801468E4[];
extern s16      D_801492DA;
/* D_801FCF24 */
extern u8       D_801FCF30[];
extern s16      D_801FCF40;
extern s16      D_801FCF42;
/* D_801FCF50 */
extern Callback g_SceneActorModeRoutines[];
extern u8       D_801FCF5C[];
extern Callback D_801FCF70[];
extern Callback D_801FCF88[];
extern Callback D_801FCF94[];
extern Callback D_801FCFA0[];
extern Callback D_801FCFAC[];
/* D_801FCFD4 */
extern Callback g_SceneFrameRoutines[];
/* D_801FCFE0 */
extern Callback g_SceneStateRoutines[];

/* D_801FD00C */

/* Sets one scene flag bit, then runs Scene_BeginStep6WhenFourFlagsSet. */
static inline void Scene_SetFlagThenContinue(void* flags, u8 bit) {
    SYS_SetFlag(flags, bit);
    Scene_BeginStep6WhenFourFlagsSet();
}

extern u8 D_80144EA2;
extern u8 D_80144F5B;
extern u8 D_80144F5C;
extern u8 D_80144F5F;

s32 func_8019601C();

extern u16      D_8014600E;
extern u16      D_80146258;
extern s8       D_801FD004[4];
extern s8       D_801FD008[2];
extern u8       D_801FD030;
/* D_801FD038 */
extern Callback g_SceneScenario3TestCellTriggerRoutines[];

/* The camera nudges of 270.c: step the scroll words by the table entry picked with the low bits of the facing counter. They differ only in table and mask. */
#define SCENA03_NUDGE_SCROLL(table, mask)                     \
    do {                                                      \
        u16* scroll;                                          \
        u16  dir;                                             \
                                                              \
        dir    = g_ScenarioState.timer_06 & (mask);           \
        scroll = (u16*)&g_Game.members[0].pos.z.part.integer; \
        *scroll += (table)[dir] * 16;                         \
        D_8014600E += (table)[dir] * 16;                      \
    } while (0)

void func_801F7FFC(Scena03Quad* quad);

/* The area probes Scene_Scenario3TestStepTrigger dispatches to: each tests the entry coordinates against the cells of its area. */

#endif
