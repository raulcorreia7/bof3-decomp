/* The scene start and the overlay load. */
#include "engine/game/00/game_00.h"

/* func_801A7704 */
MATCH void Scene_Start(u8 scenario_index) {
    ScenarioState* state;
    u16            none_sel;
    u8             ready_phase;

    none_sel                    = 0xFFFFu;
    state                       = &g_ScenarioState;
    state->scenario_id          = scenario_index;
    state->mode                 = 0u;
    state->staged_actor_slot    = 0u;
    state->step                 = 0u;
    state->timer                = 0u;
    state->sub_step             = 0u;
    state->flags_01             = 0u;
    state->last_encounter_steps = 0u;

    *(u32*)g_SaveData.scene_flag_rows[(s8)scenario_index] = 0u;
    g_SceneFlags                                          = (u32*)g_SaveData.scene_flag_rows[state->scenario_id];
    ready_phase                                           = GAME_REQUEST_AREA_CHANGE;
    Scene_LoadOverlay();

    while (!EMI_IsReady()) {
        if ((g_GameAreaId != none_sel) && (g_GameStateIndex != ready_phase)) {
            Area_RunLoadingFrame();
        }
        SYS_ThreadWait(1u);
    }

    Game_ScenarioUpdate();
}

/* func_801A7804 */
MATCH void Scene_LoadOverlay(void) {
    EMI_ArchiveLoad(g_ScenarioState.scenario_id + EMI_SLOT_SCENA);
}
