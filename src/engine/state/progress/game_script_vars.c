/* The script variable tests and sets. */
#include "engine/slus/slus.h"

/* Returns 1 when the first byte of the record at cursor equals g_ScriptVars. */
/* func_8015B98C */
MATCH u8 Game_IsScriptVar0Equal(u8** cursor) {
    u8 result; /* the record byte, then the verdict */

    result = **cursor;
    if (g_ScriptVars[0] != result) {
        return 0;
    }
    result = 1;
    return result;
}

/* Returns 1 when the first byte of the record at cursor equals g_ScriptVars[1]. */
/* func_8015B9B4 */
MATCH u8 Game_IsScriptVar1Equal(u8** cursor) {
    u8 result; /* the record byte, then the verdict */

    result = **cursor;
    if (g_ScriptVars[1] != result) {
        return 0;
    }
    result = 1;
    return result;
}

/* Returns 1 when the first byte of the record at cursor equals g_ScriptVars[2]. */
/* func_8015B9DC */
MATCH u8 Game_IsScriptVar2Equal(u8** cursor) {
    u8 result; /* the record byte, then the verdict */

    result = **cursor;
    if (g_ScriptVars[2] != result) {
        return 0;
    }
    result = 1;
    return result;
}

/* Returns 1 when the first byte of the record at cursor equals g_ScriptVars[3]. */
/* func_8015BA04 */
MATCH u8 Game_IsScriptVar3Equal(u8** cursor) {
    u8 result; /* the record byte, then the verdict */

    result = **cursor;
    if (g_ScriptVars[3] != result) {
        return 0;
    }
    result = 1;
    return result;
}

/* func_8015BA2C */
MATCH s32 Game_ScriptVarSet(u8* operand) {
    g_ScriptVars[(operand[0] & SCRIPT_VAR_MASK) >> SCRIPT_VAR_SHIFT] = operand[1];
    return 1;
}

/* 1 when the operand's value equals its selected script variable, else -1. */
/* func_8015BA50 */
MATCH s32 Game_ScriptVarIsEqual(u8* operand) {
    u8 selector;
    u8 expected;

    selector = operand[0];
    expected = operand[1];
    if (g_ScriptVars[(selector & SCRIPT_VAR_MASK) >> SCRIPT_VAR_SHIFT] == expected) {
        return 1;
    }
    return -1;
}

/* func_8015BA84 */
MATCH s32 Game_ScriptVarInc(u8* operand) {
    g_ScriptVars[(operand[0] & SCRIPT_VAR_MASK) >> SCRIPT_VAR_SHIFT] += 1;
    return 0;
}

/* returns 0.
 */
/* func_8015BABC */
/* Script condition that is always false. */
/* func_8015BABC */
MATCH s32 Game_TestNever(u8* operand) {
    return 0;
}
