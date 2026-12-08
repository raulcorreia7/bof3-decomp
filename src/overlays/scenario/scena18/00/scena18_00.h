#ifndef OVERLAY_SCENARIO_SCENA18_00_H
#define OVERLAY_SCENARIO_SCENA18_00_H

/* The scenario/scena18/00 overlay's local declarations. Only this image
 * includes the file. */

#include "overlays/scenario/scenario.h"

extern Callback D_801F6D6C[];

/* D_801F6D7C */

void Scene_ModeEnterArea(void);
void Scene_ModeRun(void);
void Scene_SelectFrameHandler1(void);

void Scene_DispatchActor(Actor* entity);
s32  Scene_Scenario18TestStepTrigger(void);
s32  Scene_Scenario18TestArriveTrigger(void);
void Scene_ModeIdle(void);
void Scene_ModeIdle_801F6CEC(void);
void Scene_SetPartyRyuYoungTeepoRei(void);
void Scene_ModeIdle_801F6D50(void);

extern u8 D_801F6C04[];

#endif
