#include "area108_14.h"

/* func_801F43F8 */
MATCH void Area_ClearScriptVar1Pair3(void) {
    u8* state;

    state = &g_ScriptVars[1];
    *state &= 0x3F;
}
