#include "menu/gameui.h"

/* func_801F3DDC, func_801F3188 */
MATCH static void FairyNickname_AnswerKeepMakingNicknames(void) {
    if (MENU_SELECTION_IDLE()) {
        MESSAGE_REQUEST_CLEAR();
        D_801F294C = 0;
    } else {
        g_UIMessageRequest = MSG_AREA175_BYE_SEE_YOU;
        D_801F294C         = 4;
    }
}
