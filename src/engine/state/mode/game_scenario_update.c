/* The scenario update and the dispatch of a scenario record. */
#include "engine/game/00/game_00.h"

/* func_801A782C */
MATCH void Game_ScenarioUpdate(void) {
    PORT(if (InBounds(g_ScenarioState.scenario_id, SCENARIO_COUNT) &&
             g_ScenarioHandlers[g_ScenarioState.scenario_id] != NULL &&
             g_ScenarioHandlers[g_ScenarioState.scenario_id]->update != NULL))
    g_ScenarioHandlers[g_ScenarioState.scenario_id]->update();
    Game_UpdateScene();
}

/* func_801A7878 */
MATCH void Game_ScenarioDispatchRecord(Actor* record) {
    Actor* actor;

    ReturnIfNull(record);
    actor = record;
    if (actor->message_id & 0x4000) {
        Scene_DispatchObject(actor);
    } else {
        PORT(if (InBounds(g_ScenarioState.scenario_id, SCENARIO_COUNT) &&
                 g_ScenarioHandlers[g_ScenarioState.scenario_id] != NULL &&
                 g_ScenarioHandlers[g_ScenarioState.scenario_id]->record != NULL))
        g_ScenarioHandlers[g_ScenarioState.scenario_id]->record(actor);
    }
    actor->callback_index = GAME_NONE;
}
