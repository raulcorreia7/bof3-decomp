#include "engine/game/00/game_00.h"

MATCH void Scene_RunScenario(s32 handler_index) {
    D_801CD4C0[g_ScenarioState.scenario_id][handler_index & BYTE_MASK]();
}
