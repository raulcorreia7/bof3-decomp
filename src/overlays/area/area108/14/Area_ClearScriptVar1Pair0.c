#include "area108_14.h"

/* func_801F43A4 */
MATCH void Area_ClearScriptVar1Pair0(void) {
    u8* state;

    state = &g_ScriptVars[1];
    *state &= 0xFC;
}
