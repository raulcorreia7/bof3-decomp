/* The scene object dispatch and the handlers beside it. */
#include "engine/game/00/game_00.h"
#include "menu/save_data.h"

/* func_801A86D4 */
MATCH void Scene_DispatchObject(Actor* record) {
    g_SceneObjects[record->callback_index](record, &g_SaveData.scene_event_flags);
}

MATCH s32 func_801A8714(void) {
    g_ScriptVars[0] = 0xF0;
    return 0;
}
