/* area081: one source file; the bytes show no boundary inside this image. */
#include "area081_13.h"

/* area081's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH static void Area_AnswerPickScript(void) {
    MESSAGE_REQUEST_CLEAR();
    switch (g_UIMessageChoice) {
        case 0:
            g_ScriptVars[0] = 1;
            break;
        case 1:
            g_ScriptVars[0] = 2;
            break;
    }
}

/* func_801F2C44 */
MATCH static void Area_AnswerPickMessageScript(void) {
    g_UIMessageRequest = g_AreaAnswerScriptMessages[g_UIMessageChoice];
    switch (g_UIMessageChoice) {
        case 0:
            g_ScriptVars[0] = 3;
            break;
        case 1:
            g_ScriptVars[0] = 4;
            break;
    }
}

/* func_801F2C94 */
MATCH static void Area_SpawnEffectAtActor(void) {
    SpawnedActor* slot;
    u8            index;

    index = Actor_FindFreeSpawned();
    if (index != GAME_NONE) {
        slot               = &g_SpawnedActors[index];
        slot->header.flags = ACTOR_FLAG_IN_USE;
        slot->type         = 0x27;
        slot->pos.x.fixed  = SELF(Actor)->pos.x.fixed;
        slot->pos.y.fixed  = SELF(Actor)->pos.y.fixed;
    }
}

/* func_801F2D14 */
MATCH static void Area_ContestSubCameraOffsetY15(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetY      = g_AreaCameraOffsetY - 0xF;
}

/* func_801F2D3C */
MATCH static void Area_ContestAddCameraOffsetY15(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetY      = g_AreaCameraOffsetY + 0xF;
}

#include "overlays/area/shared/Area_ResetCameraOffsetY.inc.c"
