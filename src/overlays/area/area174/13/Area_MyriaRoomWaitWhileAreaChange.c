#include "area174_13.h"

/* func_801F3D40 */
MATCH void Area_MyriaRoomWaitWhileAreaChange(void) {
    if (g_GameStateIndex == GAME_REQUEST_AREA_CHANGE) {
        g_ScriptState->cursor = (g_ScriptState->cursor - 2u);
    }
}
