#include "area170_13.h"

/* func_801F49A4 */
MATCH void Area_StartEvent25StepF(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(0x25, 0xF);
    }
}
