#include "menu/gameui.h"

/* func_801F389C, func_801F2C48 */
MATCH static void Fairy_AnswerReplayScene(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        g_ScriptVars[0]          = 0x28;
        g_ScenarioState.sub_step = 0x15;
    } else {
        g_ScriptVars[0]          = 0x32;
        g_ScenarioState.sub_step = 0x19;
    }
}
