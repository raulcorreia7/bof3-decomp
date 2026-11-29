#include "area173_14.h"

/* func_801F4A9C */
MATCH void Area_SkipIfGarr(void) {
    if (g_Game.current->chr.character_id == CHAR_ID_GARR) {
        g_ScriptState->cursor += 1;
    }
}
