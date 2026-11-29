#include "area170_13.h"

/* func_801F4950 */
MATCH void Area_StartEvent25Step5(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(0x25, 5);
    }
}
