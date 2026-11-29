#include "area108_14.h"

/* func_801F43DC */
MATCH s32 Area_ClearScriptVar1Pair2(void) {
    u8* state;

    state = &g_ScriptVars[1];
    *state &= 0xCF;
}
