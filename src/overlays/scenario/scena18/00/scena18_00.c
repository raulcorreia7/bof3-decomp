/* scena18: one source file; the bytes show no boundary inside this image. */
#include "scena18_00.h"

MATCH static void func_801F6C0C(void) {
    /* Retail takes the handler index from the entry $v0; the uninitialised local reads it. */
    u32 index;

    SYS_DISPATCH_INDEX(D_801F6D6C, index);
}

/* func_801F6C40 */
MATCH void Scene_SelectFrameHandler1(void) {
    D_80146872 = 1;
}

/* func_801F6C54 */
MATCH void Scene_ModeEnterArea(void) {
    D_80146872 = 2;
}

/* func_801F6C68 */
MATCH void Scene_ModeRun(void) {
    SYS_DISPATCH_BYTE(g_SceneStateHandlers, g_ScenarioState.state_04);
}

/* func_801F6CA4 */
MATCH static void Scene_ModeIdle(void) {
}

#include "overlays/scenario/shared/Scene_DispatchActor.h"

/* func_801F6CEC */
MATCH static void Scene_ModeIdle_801F6CEC(void) {
}

/* func_801F6CF4 */
MATCH static s32 Scene_Scenario18TestArriveTrigger(void) {
    return 0;
}

/* func_801F6CFC */
MATCH static s32 Scene_Scenario18TestStepTrigger(void) {
    return 0;
}

#include "overlays/scenario/shared/Scene_SetPartyRyuYoungTeepoRei.h"

/* func_801F6D50 */
MATCH static void Scene_ModeIdle_801F6D50(void) {
}

Callback D_801F6D6C[3] = {Scene_SelectFrameHandler1, Scene_ModeEnterArea, Scene_ModeRun};
