#include "sisyou_00.h"

/* Panel-lock flag owned by the main executable. */

/* func_801D3E70 */
MATCH void Master_Step5Step2(void) {
    if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
        return;
    }
    g_MenuMasterCursor++;
    if ((g_MenuMasterCursor & BYTE_MASK) < g_Game.party_size) {
        g_MenuMasterSubStep = 1;
    } else {
        g_MenuMasterStep    = 2;
        g_MenuMasterSubStep = 1;
    }
}
