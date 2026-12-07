#ifndef OVERLAY_STATE_SCENE_H
#define OVERLAY_STATE_SCENE_H

#include "types.h"
#include "sys/actor.h"

/* func_8019AB5C */
void Scene_StepToggleLock(void);
/* func_801A7704 */
void Scene_Start(u8 scenario_index);
/* func_801A7804 */
void Scene_LoadOverlay(void);
/* func_801A78F8 */
void Scene_RequestChapterAdvance(void);
/* func_801A7C2C */
void Scene_ResetEventState(void);
/* func_801A7CAC */
void Scene_UpdateEvent(void);
/* func_801A7CE8 */
void Scene_StepIdle(void);
/* func_801A7E54 */
void Scene_RunMineEntry(void);
void Scene_RunInn(void);
/* func_801A83DC */
void Scene_RunGeneFound(void);
/* func_801A86D4 */
void Scene_DispatchObject(Actor* record);
/* Scene_SetupParty */
/* func_801BE1B0 */
s32  Scene_SetupParty(u32 scene);
/* Scene_RunScenario */
/* func_801C1DF0 */
void Scene_RunScenario(s32 handler_index);

/* step values of g_SceneStepHandlers: one per handler. */
typedef enum SceneStep {
    SCENE_STEP_RESET_EVENT_STATE = 0,
    SCENE_STEP_UPDATE_EVENT      = 1,
} SceneStep;

/* Steps of Scene_RunInn (g_SaveData.scene_event.step): rest-only (0..3), save-only (5..7),
 * post-event dialogue (10..11), and rest-then-save (20..23). */
typedef enum SceneInnStep {
    SCENE_INN_REST_FADE_OUT      = 0,
    SCENE_INN_REST_SLEEP         = 1,
    SCENE_INN_REST_WAKE          = 2,
    SCENE_INN_REST_FADE_IN       = 3,
    SCENE_INN_SAVE_WAIT_MESSAGE  = 5,
    SCENE_INN_SAVE_OPEN          = 6,
    SCENE_INN_SAVE_WAIT_CLOSE    = 7,
    SCENE_INN_SHOW_MESSAGE       = 10,
    SCENE_INN_DONE               = 11,
    SCENE_INN_REST_SAVE_FADE_OUT = 20,
    SCENE_INN_REST_SAVE_SLEEP    = 21,
    SCENE_INN_REST_SAVE_WAKE     = 22,
    SCENE_INN_REST_SAVE_FADE_IN  = 23,
} SceneInnStep;

#endif
