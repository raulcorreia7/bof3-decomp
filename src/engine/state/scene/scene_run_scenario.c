#include "engine/game/00/game_00.h"

/* func_801C1DF0 */
MATCH void Scene_RunScenario(s32 handler_index) {
    ReturnIfOob(handler_index & BYTE_MASK, Game_ScenarioRowSize(g_ScenarioState.scenario_id, 0));
    SAFETY_RETURN_IF_DISPATCH_ROW_NULL(g_ScenarioRunHandlers, g_ScenarioState.scenario_id, SCENARIO_COUNT,
                                       handler_index & BYTE_MASK);
    g_ScenarioRunHandlers[g_ScenarioState.scenario_id][handler_index & BYTE_MASK]();
}
