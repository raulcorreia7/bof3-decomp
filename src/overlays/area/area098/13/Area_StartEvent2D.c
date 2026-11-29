#include "area098_13.h"

/* func_801F5B50 */
MATCH void Area_StartEvent2D(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(0x2D, 0);
    }
}
