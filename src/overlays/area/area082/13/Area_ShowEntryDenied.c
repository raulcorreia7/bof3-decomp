#include "area082_13.h"

/* func_801F56EC */
MATCH void Area_ShowEntryDenied(void) {
    UI_MessageStartArea(SYS_TestFlag(g_SceneFlags, 4) ? MSG_AREA082_ENTRY_DENIED_HOLY_GROUND : MSG_AREA082_ENTRY_DENIED_PERMIT);
    g_GameStateIndex = 2;
}
