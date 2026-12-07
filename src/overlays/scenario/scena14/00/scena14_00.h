#ifndef OVERLAY_SCENARIO_SCENA14_00_H
#define OVERLAY_SCENARIO_SCENA14_00_H

/* The scenario/scena14/00 overlay's local declarations. */

#include "overlays/scenario/scenario.h"
#include "engine/game/00/game_00.h"

extern u8 D_80144908[];

extern u8 D_80144F5F;

/* kept: written as g_ScenarioState.flags_01, Scene_BeginManmoFight changes size and the image symbols move. */
extern u8 D_80146871;
extern u8 D_80148660;

/* D_801FC418 */
extern Callback g_SceneFrameHandlers[];

/* D_801FC44C */
extern s8  g_SceneShakeOffsets[];
/* D_801FC450 */
extern u8  g_EdenIntroOrder[];
/* D_801FC454 */
extern u8  g_EdenReplyOrder[];
/* D_801FC458 */
extern u16 g_EdenIntroMessages[];
/* D_801FC460 */
extern u16 g_EdenReplyMessages[];
/* D_801FC4C0 */
extern u8  g_SceneActorSlot;

void func_801F4400(void);
void func_801F4508(void);
void func_801F4584(void);
void func_801F4674(void);
void func_801F4764(void);
/* func_801F7960 */
void Scene_GrayscalePalettes(void);
/* D_801FC468 */

bool Scene_SpawnActor(u8 type, s16 angle_x, s16 angle_y, s16 angle_z, u8 layer, s32 vx);
/* func_801F8800 */
void Scene_ShakeCameraY(u8 amount);

void Scene_ModeEnterArea(void);
void Scene_ModeRun(void);
/* func_801F7014 */
void Scene_ModeStart(void);
void Scene_CaerXhanLiftRun(void);
void Scene_ModeIdle(void);
void Scene_ModeIdle_801FB374(void);
void Scene_OasisRun(void);
/* func_801F9320 */
void Scene_RunMyriaStation(void);
/* func_801F9834 */
void Scene_RunEdenFlashback(void);
/* func_801FA9C8 */
void Scene_RunTeepoFight(void);

#endif
