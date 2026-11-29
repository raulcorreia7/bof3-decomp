#include "area135_14.h"

/* func_801F3490 */
MATCH void Area_BlackShipPanelStart(void) {
    MESSAGE_REQUEST_CLEAR();
    SELF(Actor)->timer       = 0;
    SELF(Actor)->header.mode = 1;
}
