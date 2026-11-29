#include "area168_13.h"

/* func_801F4980 */
MATCH void Area_StartEvent3BStepA(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(0x3B, 0xA);
    }
}
