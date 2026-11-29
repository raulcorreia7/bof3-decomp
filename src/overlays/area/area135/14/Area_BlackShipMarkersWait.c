#include "area135_14.h"

/* func_801F30E4 */
MATCH void Area_BlackShipMarkersWait(void) {
    if (g_ScriptVars[3] == 0xA) {
        SELF(Actor)->header.mode = 2;
    }
}
