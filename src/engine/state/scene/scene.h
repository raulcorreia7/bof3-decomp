#ifndef OVERLAY_STATE_SCENE_H
#define OVERLAY_STATE_SCENE_H

#include "types.h"
#include "sys/actor.h"

void Scene_Start(u8 scenario_index);
void Scene_LoadOverlay(void);
void Scene_RequestChapterAdvance(void);
void Scene_ResetEventState(void);
void Scene_UpdateEvent(void);
void Scene_DispatchObject(Actor* record);
/* Scene_SetupParty */
s32  Scene_SetupParty(u32 scene);
/* Scene_RunScenario */
void Scene_RunScenario(s32 step_index);

#endif

/* Declarations of the executable and game/00 sources: an overlay that calls these without a prototype compiles the call differently, so they are visible only after ENGINE_LOCAL_DECLS. */
#if defined(ENGINE_LOCAL_DECLS) && !defined(OVERLAY_STATE_SCENE_H_LOCAL)
#define OVERLAY_STATE_SCENE_H_LOCAL

void Scene_StepToggleLock(void);
void Scene_StepIdle(void);
void Scene_RunMineEntry(void);
void Scene_RunInn(void);
void Scene_RunGeneFound(void);

#endif
