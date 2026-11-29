#include "area128_13.h"

/* func_801F307C */
MATCH void Area_SkipIfGarr(void) {
    if (g_Game.current->chr.character_id == CHAR_ID_GARR) {
        g_ScriptState->cursor = (g_ScriptState->cursor + 1);
    }
}
