#ifndef OVERLAY_SCENARIO_SCENA09_00_H
#define OVERLAY_SCENARIO_SCENA09_00_H

/* The scenario/scena09/00 overlay's local declarations. */

#include "overlays/scenario/scenario.h"
#include "area/effects.h"

extern u8 D_80144908[];
extern u8 D_80145F09;
extern u8 D_801460FB;
extern u8 D_8014623B;
/* D_801FE384 */

/* D_801FE38C */
extern TriangleOffset g_SceneSparkOffsets[];
/* D_801FE430 */
extern u8             g_SceneShakeOffsets[4];

#define SCENE_SPARK_COUNT 32

/* One pool of sparks; the work memory at AREA_WORK + 0x800 holds two, picked by the actor's vars[3]. */
typedef SparkParticle SceneSparkPool[SCENE_SPARK_COUNT];

#define SCENE_SPARK_POOLS MEM_PTR(SceneSparkPool, AREA_WORK + 0x800)

/* D_801FE434 */

/* D_801FE474 */
extern u8 g_SceneTriggerCells;
/* D_801FE4BC */
extern s8 (*g_SceneTriggerHandlers[])(void);
/* D_801FE554 */
extern u8 g_SceneCameraActorSlot;

void Scene_ModeEnterArea(void);
void Scene_ModeRun(void);
/* func_801F790C */
void Scene_ModeStart(void);

#endif
