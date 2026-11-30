/* The scenario update and the dispatch of a scenario record. */
#include "engine/game/00/game_00.h"

MATCH void Game_ScenarioUpdate(void) {
    g_ScenarioHandlers[g_ScenarioState.scenario_id]->update();
    Game_UpdateScene();
}

MATCH void Game_ScenarioDispatchRecord(Actor* record) {
    Actor* actor;

    actor = record;
    if (actor->unk_7C & 0x4000) {
        Scene_DispatchObject(actor);
    } else {
        g_ScenarioHandlers[g_ScenarioState.scenario_id]->record(actor);
    }
    actor->callback_index = GAME_NONE;
}
