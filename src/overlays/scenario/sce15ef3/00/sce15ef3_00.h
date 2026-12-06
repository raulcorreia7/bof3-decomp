#ifndef OVERLAY_SCENARIO_SCE15EF3_00_H
#define OVERLAY_SCENARIO_SCE15EF3_00_H

/* The scenario/sce15ef3/00 overlay's local declarations. */

#include "overlays/scenario/scenario.h"

#include "area/effects.h"

#define SPARK_EMITTER_COUNT 8

/* The scan bars follow the sprite sparks and the emitters. */
#define g_ScanBars          MEM_PTR(ScanBar, AREA_WORK + SPRITE_SPARK_COUNT * sizeof(SpriteSpark) + SPARK_EMITTER_COUNT * sizeof(SparkEmitter))

/* D_801D27B0 */
extern s8       g_SceneSparkEmitterOffsets[][2];
/* D_801D27C0 */
/* D_801D27CC */
extern Callback g_SceneScenario15RedGradientModeHandlers[];
/* D_801D27D8 */
extern Callback g_SceneScenario15PillarModeHandlers[];
/* D_801D27EC */
extern Callback g_SceneScenario15BeamModeHandlers[];
/* D_801D2800 */
extern Callback g_SceneScenario15RedFadeModeHandlers[];

/* D_801D280C */
extern Callback g_SceneScenario15ScanModeHandlers[];

s32 Area_StepSparkEmitters(void);

void Scene_ClearActor_801D1048(void);
void Scene_ClearActor_801D16BC(void);
void Scene_EndScan(void);
void Scene_Scenario15BeamClose(void);
void Scene_Scenario15BeamDrop(void);
void Scene_Scenario15BeamOpen(void);
void Scene_Scenario15BeamShrink(void);
void Scene_Scenario15BeamStart(void);
void Scene_Scenario15PillarRise(void);
void Scene_Scenario15PillarStart(void);
void Scene_Scenario15RedFadeIn(void);
void Scene_Scenario15RedFadeOut(void);
void Scene_Scenario15RedFadeStart(void);
void Scene_Scenario15RedGradientFadeIn(void);
void Scene_Scenario15RedGradientFadeOut(void);
void Scene_Scenario15RedGradientStart(void);
void Scene_Scenario15ScanSpawn(void);
void Scene_StepAdvanceActorMode(void);
void func_801D1028(void);

#endif
