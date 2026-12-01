/* scena19: one source file; the bytes show no boundary inside this image. */
#include "scena19_00.h"

MATCH static void func_801F6C0C(void) {
    /* Retail takes the handler index from the entry $v0; the uninitialised local reads it. */
    u32 index;

    SYS_DISPATCH_INDEX(D_801F6DD0, index);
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

MATCH static void func_801F6CA4(void) {
    SpawnedActor* slot;
    s32           index;

    if (g_PadStates[0].pressed & PADR1) {
        index = Actor_FindFreeSpawned();
        if (index != GAME_NONE) {
            slot               = &g_SpawnedActors[index];
            slot->header.flags = ACTOR_FLAG_IN_USE;
            slot->type         = 0x2F;
        }
    }
}

#include "overlays/scenario/shared/Scene_DispatchActor.h"

/* func_801F6D50 */
MATCH static void Scene_ModeIdle_801F6D50(void) {
}

/* func_801F6D58 */
MATCH static s32 Scene_Scenario19TestArriveTrigger(void) {
    return 0;
}

/* func_801F6D60 */
MATCH static s32 Scene_Scenario19TestStepTrigger(void) {
    return 0;
}

#include "overlays/scenario/shared/Scene_SetPartyRyuYoungTeepoRei.h"

/* func_801F6DB4 */
MATCH static void Scene_ModeIdle_801F6DB4(void) {
}

Callback D_801F6DD0[3] = {Scene_SelectFrameHandler1, Scene_ModeEnterArea, Scene_ModeRun};
