#include "area175_13.h"

/* func_801F3324 */
MATCH void Area_DolphinFadeWaitMessage(void) {
    if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
        SELF(Actor)->timer       = 16;
        SELF(Actor)->header.mode = 3;
    }
    Area_DrawScreenTint();
}
