#ifndef OVERLAY_SCENARIO_SCENA09_00_H
#define OVERLAY_SCENARIO_SCENA09_00_H

/* The scenario/scena09/00 overlay's local declarations. */

#include "overlays/scenario/scenario.h"
#include "area/effects.h"

extern u8  D_80144908[];
extern u8  D_80145F09;
extern u8  D_801460FB;
extern u8  D_8014623B;
extern u16 D_80146258;
extern u16 D_8014625A;
/* D_801FE384 */

extern TriangleOffset D_801FE38C[];
/* D_801FE3E0 */
extern Callback       g_SceneFrameHandlers[];
/* D_801FE3EC */
extern Callback       g_SceneStateHandlers[];
extern u8             D_801FE430[4];

#define SCENE_SPARK_COUNT 32

/* One pool of sparks; the work memory at AREA_WORK + 0x800 holds two, picked by the actor's work[3]. */
typedef SparkParticle SceneSparkPool[SCENE_SPARK_COUNT];

#define SCENE_SPARK_POOLS MEM_PTR(SceneSparkPool, AREA_WORK + 0x800)

s32 func_801F75BC(void);

/* D_801FE434 */

extern u8 D_801FE474;
extern s8 (*D_801FE4BC[])(void);
extern u8 D_801FE554;

#endif
