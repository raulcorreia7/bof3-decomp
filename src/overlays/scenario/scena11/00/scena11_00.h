#ifndef OVERLAY_SCENARIO_SCENA11_00_H
#define OVERLAY_SCENARIO_SCENA11_00_H

/* The scenario/scena11/00 overlay's local declarations. */

#include "overlays/scenario/scenario.h"
#include <strings.h>

extern u8       D_80145F09;
extern u8       D_80145FA8;
extern s16      D_801492DA;
/* D_801FAEC0 */
extern Callback g_SceneEntityTypeHandlers[];
/* D_801FAF24 */

/* D_801FAECC */
extern u8  g_SceneTreeDropModes[];
extern u16 g_AreaCameraOffsetZHalf;

extern Vec3S32 D_801481E8;
extern Vec3S32 D_801481F8;

void Scene_CafeRun(void);
void Scene_IngredientHuntRun(void);
void Scene_ModeEnterArea(void);
void Scene_ModeIdle(void);
void Scene_ModeIdle_801F917C(void);
void Scene_ModeRun(void);
void Scene_ModeStart(void);
void Scene_RunParchShisu(void);
void Scene_ShisuIngredientsRun(void);
void Scene_RunBoatVoyage(void);
void Scene_RunBoatArrival(void);
/* func_801F9184 */
void Scene_RunMarinerVoyage(void);
/* func_801FA3A4 */
void Scene_RunVoyageEnd(void);

s32  Scene_CheckNever(void);
s8   Scene_Scenario11TestArriveTrigger(s32 y);
s8   Scene_Scenario11TestCellTrigger(void);
void Scene_DispatchActor(Actor* entity);
#endif
