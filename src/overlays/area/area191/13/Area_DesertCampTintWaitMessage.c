#include "area191_13.h"

/* func_801F2DBC */
MATCH void Area_DesertCampTintWaitMessage(void) {
    u8* state;

    if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
        state                    = &g_ScenarioState.step;
        *state                   = *state + 1;
        SELF(Actor)->header.mode = 3;
    }
    Area_DrawScreenTint();
}
