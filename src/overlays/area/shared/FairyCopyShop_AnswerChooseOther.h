#include "menu/gameui.h"

/* func_801F3998, func_801F2D44 */
MATCH static void FairyCopyShop_AnswerChooseOther(void) {
    if (MENU_SELECTION_IDLE()) {
        MESSAGE_REQUEST_CLEAR();
        D_801F294D = 0;
    } else {
        g_UIMessageRequest = MSG_AREA175_SEE_YOU_LATER;
        D_801F294C++;
    }
}
