#include "engine/game/00/game_00.h"

/* func_801A78F8 */
MATCH void Scene_RequestChapterAdvance(void) {
    g_ScenarioState.flags_01 |= SCENARIO_STATE_CHAPTER_ADVANCE;
}
