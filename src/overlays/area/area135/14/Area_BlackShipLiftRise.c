#include "area135_14.h"

/* func_801F4DCC */
MATCH void Area_BlackShipLiftRise(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraHeight += 4;
    SELF(Actor)->unk_04++;
    g_ScriptState->cursor = (g_ScriptState->cursor - 2);
}
