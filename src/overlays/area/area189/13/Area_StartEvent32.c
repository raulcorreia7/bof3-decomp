#include "area189_13.h"

/* func_801F4C70 */
MATCH void Area_StartEvent32(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(0x32, 0);
    }
}
