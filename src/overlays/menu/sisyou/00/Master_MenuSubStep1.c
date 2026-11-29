#include "sisyou_00.h"

/* Panel-lock flag owned by the main executable. */

/* func_801D2738 */
MATCH void Master_MenuSubStep1(void) {
    if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
        return;
    }
    SYS_SetFlag(D_8014554F, g_SceneEventState.selection);
    g_MenuMasterStep    = 3;
    g_MenuMasterSubStep = 0;
}
