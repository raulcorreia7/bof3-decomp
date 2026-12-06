#include "menu/gameui.h"

/* func_801F386C, func_801F2C18 */
MATCH static void Fairy_AnswerWaitForNightfall(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_ARMED()) {
        g_ScenarioState.sub_step = 2;
    } else {
        g_ScenarioState.sub_step = 3;
    }
}
