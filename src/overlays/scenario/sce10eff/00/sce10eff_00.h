#ifndef OVERLAY_SCENARIO_SCE10EFF_00_H
#define OVERLAY_SCENARIO_SCE10EFF_00_H

#include "common/geometry.h"
#include "overlays/scenario/scenario.h"
#include "menu/gameui.h"

/* rsin/rcos take 4096 (ONE) units per turn. */
#define SCE10EFF_ORBIT_STEPS          128
#define SCE10EFF_ORBIT_STEP_SHIFT     5
#define SCN_EFFECT_STATE_STEP_COUNT   15
#define SCE10EFF_ORBIT_ANGLE(counter) (((counter) & (SCE10EFF_ORBIT_STEPS - 1)) << SCE10EFF_ORBIT_STEP_SHIFT)

/* Project the orbit step into the scratchpad pair and advance the position. Kept: as an inline the frame shrinks 4 bytes (ra at 16(sp), retail 20(sp)); the do/while form moves bytes. */
#define SCENE_PROJECT_ORBIT_STEP(depth)                                              \
    SELF(SceneBandEffect)->ticker++;                                                 \
                                                                                     \
    work                        = g_Self;                                            \
    counter                     = work->orbit_counter + 1;                           \
    work->orbit_counter         = counter;                                           \
    angle                       = SCE10EFF_ORBIT_ANGLE(counter);                     \
    angle_cell                  = &g_ScratchPad.cells.words[1];                      \
    *angle_cell                 = angle;                                             \
    g_ScratchPad.cells.words[0] = (depth);                                           \
                                                                                     \
    velocity     = rcos(angle) * g_ScratchPad.cells.words[0];                        \
    work         = g_Self;                                                           \
    work->proj.x = g_SceneBandParent->proj.x + velocity;                                    \
                                                                                     \
    velocity                      = rsin(*angle_cell) * g_ScratchPad.cells.words[0]; \
    SELF(SceneBandEffect)->proj.y = g_SceneBandParent->proj.y + velocity;                   \
                                                                                     \
    if (TIMER_EXPIRED(SELF(SceneBandEffect)->timer)) {                               \
        SELF(SceneBandEffect)->step_index++;                                         \
    }

/* Projected scenario bands. */
typedef struct SceneBandEffect {
    u8             pad_00[0x01];
    /* 0x01 */ u8  unk_01;     /* bumped once per record batch */
    /* 0x02 */ u8  state;      /* indexes the g_SceneBandEffectStates state table */
    /* 0x03 */ u8  step_index; /* indexes the g_SceneBandPart0Steps sub-table; bumped once per step */
    /* 0x04 */ u8  orbit_seed; /* seeds the orbit counter */
    u8             pad_05[0x03];
    /* 0x08 */ u8  flags;
    /* 0x09 */ u8  timer;         /* counts down from 60 */
    /* 0x0A */ u8  band;          /* a band counter, grown by 2 */
    /* 0x0B */ u8  ticker;        /* a random nibble that is bumped */
    /* 0x0C */ s32 orbit_counter; /* the orbit counter */
    u8             pad_10[0x1E];
    Vec2U16        origin;
    u8             pad_32[0x02];
    Offset2        proj;
    u8             pad_3c[0x02];
    /* 0x3E */ s16 proj_z; /* the projected z; the GTE vertex takes it halved */
} SceneBandEffect;

ASSERT_OFFSET(SceneBandEffect, state, 0x02);
ASSERT_OFFSET(SceneBandEffect, step_index, 0x03);
ASSERT_OFFSET(SceneBandEffect, orbit_counter, 0x0C);
ASSERT_OFFSET(SceneBandEffect, origin, 0x2E);
ASSERT_OFFSET(SceneBandEffect, proj, 0x34);
ASSERT_OFFSET(SceneBandEffect, proj_z, 0x3E);
ASSERT_SIZE(SceneBandEffect, 0x40);

/* Data, in address order. */
extern s32              D_1F800004;
extern s32              D_1F800008;
extern s32              D_1F80000C;
/* D_801D2708 */
extern Callback         g_SceneBandEffectStates[SCN_EFFECT_STATE_STEP_COUNT];
/* D_801D2714 */
extern Callback         g_SceneBandPart0Steps[];
/* D_801D2724 */
extern Callback         g_SceneBandPart1Steps[];
/* D_801D2734 */
extern Callback         g_SceneBandPart2Steps[];
/* D_801D2744 */
extern SceneBandEffect* g_SceneBandParent;

void Scene_UpdateEffect(void);
void Scene_EffectBegin(void);
void Scene_EffectEnd(void);
void Scene_UpdateEffectState(void);
void Scene_EffectSetMatrix(void);
/* func_801D0FAC */
void Scene_BandPart0Run(void);
/* func_801D1034 */
void Scene_BandPart0Place(void);
/* func_801D10C8 */
void Scene_BandPart0Grow(void);
/* func_801D1138 */
void Scene_BandPart0Wait(void);
/* func_801D11A0 */
void Scene_BandPart0Fade(void);
/* func_801D1218 */
void Scene_BandPart1Run(void);
/* func_801D12A8 */
void Scene_BandPart1Place(void);
/* func_801D13C0 */
void Scene_BandPart1Grow(void);
/* func_801D1430 */
void Scene_BandPart1Orbit(void);
/* func_801D1544 */
void Scene_BandPart1OrbitFade(void);
void Scene_DrawBands(s16 band_height, s16 radius, s16 jitter_mask);
/* func_801D1D58 */
void Scene_BandPart2Run(void);
/* func_801D1DE0 */
void Scene_BandPart2Place(void);
/* func_801D1EFC */
void Scene_BandPart2Grow(void);
/* func_801D1F50 */
void Scene_BandPart2Orbit(void);
/* func_801D2064 */
void Scene_BandPart2OrbitFade(void);
/* func_801D218C */
void Scene_DrawBandLines(void);
/* func_801D240C */
void Scene_DrawBandGlow(void);
/* func_801D2658 */
void Scene_BandProjectOrigin(void);

/* Step the scenario band by two and reset the timer at its limit. */
static inline void Scene_AdvanceBand(u32 band_limit) {
    /* A store through the pointer may alias the cell, so each step reloads it. */
    SceneBandEffect* work;

    SELF(SceneBandEffect)->ticker++;
    work = SELF(SceneBandEffect);
    if (work->band < band_limit) {
        work->band += 2;
    } else {
        work->timer = 60;
        work        = SELF(SceneBandEffect);
        work->step_index++;
    }
}

#endif
