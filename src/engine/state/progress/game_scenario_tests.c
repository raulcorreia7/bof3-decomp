/* The scenario, area, cell, leader and event flag tests. */
#include "engine/slus/slus.h"

/* Returns 1 when the first byte of the record at cursor equals g_ScenarioState. */
MATCH s32 Game_IsScenarioEqual(u8** cursor) {
    u8 result; /* the record byte, then the verdict */

    result = **cursor;
    if (g_SceneRecord.ubyte != result) {
        result = 0;
        return result;
    }
    result = 1;
    return result;
}

/* Returns 1 when the first byte of the record at cursor equals g_GameAreaId. */
MATCH s32 Game_IsAreaEqual(u8** cursor) {
    u8 result; /* the record byte, then the verdict */

    result = **cursor;
    if (g_GameAreaId != result) {
        result = 0;
        return result;
    }
    result = 1;
    return result;
}

/* Reports bit **cursor of the g_SceneFlagRows flag row selected by D_8014820C. */
MATCH s32 Game_TestSceneFlag(u8** cursor) {
    return SYS_TestFlag(g_SceneFlagRows[D_8014820C], **cursor) & BYTE_MASK;
}

/* Returns 1 when the first byte of the record at cursor equals g_ScenarioState.state_04. */
/* func_8015B6A8 */
/* Script condition: the record byte equals the scenario state byte. */
MATCH s32 Game_IsScenarioStateEqual(u8** cursor) {
    u8 result; /* the record byte, then the verdict */

    result = **cursor;
    /* FAKE: retail reads g_ScenarioState.state_04 as RecordKey. */
    if ((*(RecordKey*)&g_ScenarioState.state_04).ubyte != result) {
        result = 0;
        return result;
    }
    result = 1;
    return result;
}

/* Returns 1 when the first byte of the record at cursor equals g_GameCellType. */
/* func_8015B6D0 */
/* Script condition: the record byte equals the current cell type. */
MATCH s32 Game_IsCellTypeEqual(u8** cursor) {
    u8 result; /* the record byte, then the verdict */

    result = **cursor;
    if (g_GameCellType != result) {
        result = 0;
        return result;
    }
    result = 1;
    return result;
}

/* Returns bit 0 of g_ScenarioState.flags_01, inverted unless the record byte is 1. */
/* func_8015B6F8 */
/* Script condition: the scenario flag, inverted when the record byte is not 1. */
MATCH s32 Game_TestScenarioFlag(u8** cursor) {
    if (**cursor != 1) {
        return (g_ScenarioState.flags_01 & 0x1) ^ 0x1;
    }
    return g_ScenarioState.flags_01 & 0x1;
}

/* Returns 1 when the first byte of the record at cursor equals the leader's character id. */
/* func_8015B73C */
MATCH s32 Game_IsLeaderEqual(u8** cursor) {
    u8 result; /* the record byte, then the verdict */

    result = **cursor;
    if (g_Game.members[0].chr.character_id != result) {
        result = 0;
        return result;
    }
    result = 1;
    return result;
}

/* Reports bit **cursor of the g_SceneEventFlags flag byte. */
MATCH s32 Game_TestEventFlag(u8** cursor) {
    return SYS_TestFlag(g_SceneEventFlags, **cursor) & BYTE_MASK;
}
