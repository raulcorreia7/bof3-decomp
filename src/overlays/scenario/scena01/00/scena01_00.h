#ifndef OVERLAY_SCENARIO_SCENA01_00_H
#define OVERLAY_SCENARIO_SCENA01_00_H

/* The scenario/scena01/00 overlay's local declarations. Only this image
 * includes the file. */

#include "overlays/scenario/scenario.h"
#include "sys/exe.h"
#include "area/effects.h"

extern u8 D_80144E90[];
extern u8 D_80145004[];
extern u8 D_80145FA8;
extern u8 D_801460E8;

extern u8 D_80146871;

/* g_SceneModeTasks */
/* D_801FE26C */
extern Callback           g_SceneModeTasks[];
/* D_801FE280 */
extern u8                 g_ScenePartySeedIds[];
/* D_801FE308 */
extern SceneActorCallback g_SceneWoodsActorHandlers[66];

/* D_801FE350 */
extern u8 g_SceneWoodsCellTriggers;
extern s8 (*g_SceneWoodsCellHandlers[])(void);

/* func_801F7AE4 */
void Area_AddSpark(void);

/* func_801FD28C */
void Scene_SeedLeadActor(s32 script_id);

void Scene_ModeRun(void);

#endif
