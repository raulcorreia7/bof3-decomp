#include "area135_14.h"

/* func_801F40F8 */
MATCH void Area_BlackShipResetSelection(void) {
    SYS_ClearFlag(g_SceneEventFlags, 12);
    g_SceneEventState.selection = 0;
}
