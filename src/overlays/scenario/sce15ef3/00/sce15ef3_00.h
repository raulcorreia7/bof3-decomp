#ifndef OVERLAY_SCENARIO_SCE15EF3_00_H
#define OVERLAY_SCENARIO_SCE15EF3_00_H

/* The scenario/sce15ef3/00 overlay's local declarations. */

#include "overlays/scenario/scenario.h"

#include "area/effects.h"

#define SPARK_EMITTER_COUNT 8

#define g_ScanBars          ((ScanBar*)(AREA_WORK + 0x18A0))

extern u32      D_801D0C00;
/* D_801D27B0 */
extern s8       g_SceneSparkEmitterOffsets[][2];
/* D_801D27C0 */
/* D_801D27CC */
extern Callback g_SceneScenario15RedGradientRoutines[];
/* D_801D27D8 */
extern Callback g_SceneScenario15PillarRoutines[];
/* D_801D27EC */
extern Callback g_SceneScenario15BeamRoutines[];
/* D_801D2800 */
extern Callback g_SceneScenario15RedFadeRoutines[];

/* D_801D280C */
extern Callback g_SceneScenario15ScanRoutines[];

/* func_801D16DC */
void Scene_Scenario15SparksClear(void);
/* func_801D25EC */
void Scene_ClaimScanBar(void);
u8   Scene_UpdateScanBars(s32 y);
/* func_801D18CC */
s32  Scene_Scenario15SparksStep(void);
s32  Area_StepSparkEmitters(void);
/* func_801D1FF8 */
void Scene_Scenario15BeamDrawRingFan(Vec3S32* pos, s16 x, s16 y, u16 angle, u8 colour, u8 shade);
/* func_801D230C */
void Scene_Scenario15BeamDrawRing(void);
/* func_801D23AC */
void Scene_DrawRedFade(u8 red);

/* func_801D19A0 */
void Scene_Scenario15SparksSeed(void);

/* func_801D1D20 */
void Scene_Scenario15PillarDraw(WorldPos* pos, s32* step, u8 red, u8 green);

#endif
