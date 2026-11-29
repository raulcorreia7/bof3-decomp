#include "area108_14.h"

/* func_801F43C0 */
MATCH void Area_ClearScriptVar1Pair1(void) {
    u8* state;

    state = &g_ScriptVars[1];
    *state &= 0xF3;
}
