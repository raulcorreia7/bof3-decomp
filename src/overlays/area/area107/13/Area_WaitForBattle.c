#include "area107_13.h"

/* func_801F2C48 */
MATCH void Area_WaitForBattle(void) {
    Actor* state;

    if (g_GameStateIndex == GAME_REQUEST_BATTLE) {
        state              = SELF(Actor);
        state->header.mode = 1;
    }
}
