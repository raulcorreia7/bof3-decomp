/* The scenario update and the dispatch of a scenario record. */
#include "engine/game/00/game_00.h"

/* func_801A782C */
MATCH void Game_ScenarioUpdate(void) {
    CALL_GUEST(g_ScenarioHandlers[g_ScenarioState.scenario_id]->update)();
    Game_UpdateScene();
}

/* func_801A7878 */
MATCH void Game_ScenarioDispatchRecord(Actor* record) {
    Actor* actor;

    actor = record;
    if (actor->message_id & 0x4000) {
        Scene_DispatchObject(actor);
    } else {
        CALL_GUEST_AS(ScenarioRecordCallback, g_ScenarioHandlers[g_ScenarioState.scenario_id]->record)(actor);
    }
    actor->callback_index = GAME_NONE;
}
