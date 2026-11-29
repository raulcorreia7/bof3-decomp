#include "area135_14.h"

/* func_801F3ED8 */
MATCH void Area_StartEvent12(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(0x12, 0);
    }
}
