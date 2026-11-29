#include "area136_13.h"

/* func_801F2C94 */
MATCH void Area_AnswerStartEvent(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(0x13, 0);
        g_SceneEventState.selection = 1;
    }
}
