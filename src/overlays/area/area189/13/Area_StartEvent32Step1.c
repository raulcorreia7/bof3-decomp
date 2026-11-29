#include "area189_13.h"

/* func_801F4CC0 */
MATCH void Area_StartEvent32Step1(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(0x32, 1);
    }
}
