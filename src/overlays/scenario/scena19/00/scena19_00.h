#ifndef OVERLAY_SCENARIO_SCENA19_00_H
#define OVERLAY_SCENARIO_SCENA19_00_H

/* The scenario/scena19/00 overlay's local declarations. Only this image
 * includes the file. */

#include "overlays/scenario/scenario.h"

extern Callback D_801F6DD0[];

/* D_801F6DE0 */

void Scene_ModeEnterArea(void);
void Scene_ModeRun(void);
void Scene_SelectFrameHandler1(void);

void Scene_DispatchActor(Actor* entity);
s32  Scene_Scenario19TestStepTrigger(void);
s32  Scene_Scenario19TestArriveTrigger(void);
void func_801F6CA4(void);
void Scene_ModeIdle_801F6D50(void);
void Scene_SetPartyRyuYoungTeepoRei(void);
void Scene_ModeIdle_801F6DB4(void);

extern u8 D_801F6C04[];

#endif
