#include "area135_14.h"

/* func_801F4888 */
MATCH void Area_BlackShipFreeCellsOnLeave(void) {
    if (g_GameStateIndex == GAME_REQUEST_AREA_CHANGE) {
        Area_BlackShipFreeCells();
    } else {
        g_ScriptState->cursor = (g_ScriptState->cursor - 2);
    }
}
