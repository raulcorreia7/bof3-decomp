/* The script active clear and set. */
#include "engine/slus/slus.h"

/* Clears SCENARIO_STATE_SCRIPT_ACTIVE and bit 8 of g_Game.flags. */
/* func_8015C058 */
MATCH void Game_ClearScriptActive(void) {
    u8* p = &g_ScenarioState.flags_01;
    *p &= ~SCENARIO_STATE_SCRIPT_ACTIVE;
    g_GameFlags &= ~GAME_FLAG_SCRIPT_ACTIVE;
}

/* Declared int with no value returned: callers keep v0 for the unused result, so their constants after the call land in v1 (scena03 func_801FC6C4). */
/* func_8015C088 */
MATCH u8* Game_SetScriptActive(void) {
    u8* p = &g_ScenarioState.flags_01;
    (*p) |= SCENARIO_STATE_SCRIPT_ACTIVE;
    g_GameFlags |= GAME_FLAG_SCRIPT_ACTIVE;
    return p;
}
