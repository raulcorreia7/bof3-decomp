/* The scenario, area, cell, leader and event flag tests. */
#include "engine/slus/slus.h"

/* Returns 1 when the first byte of the record at cursor equals g_ScenarioState. */
/* func_8015B61C */
MATCH u8 Game_IsScenarioEqual(u8** cursor) {
    u8 result; /* the record byte, then the verdict */

    result = **cursor;
    if (g_SceneRecord.ubyte != result) {
        return 0;
    }
    result = 1;
    return result;
}

/* Returns 1 when the first byte of the record at cursor equals g_GameAreaId. */
/* func_8015B644 */
MATCH u8 Game_IsAreaEqual(u8** cursor) {
    u8 result; /* the record byte, then the verdict */

    result = **cursor;
    if (g_GameAreaId != result) {
        return 0;
    }
    result = 1;
    return result;
}

/* Reports bit **cursor of the g_SaveData.scene_flag_rows flag row selected by g_ScriptScenarioId. */
/* func_8015B66C */
MATCH u8 Game_TestSceneFlag(u8** cursor) {
    return SYS_TestFlag(g_SaveData.scene_flag_rows[LOBU(g_ScriptScenarioId)], **cursor) & BYTE_MASK;
}

/* Returns 1 when the first byte of the record at cursor equals g_ScenarioState.state_04. */
/* func_8015B6A8 */
/* Script condition: the record byte equals the scenario state byte. */
/* func_8015B6A8 */
MATCH u8 Game_IsScenarioStateEqual(u8** cursor) {
    u8 result; /* the record byte, then the verdict */

    result = **cursor;
    /* FAKE: retail reads g_ScenarioState.state_04 as RecordKey. */
    if ((*(RecordKey*)&g_ScenarioState.step).ubyte != result) {
        return 0;
    }
    result = 1;
    return result;
}

/* Returns 1 when the first byte of the record at cursor equals g_GameCellType. */
/* func_8015B6D0 */
/* Script condition: the record byte equals the current cell type. */
/* func_8015B6D0 */
MATCH u8 Game_IsCellTypeEqual(u8** cursor) {
    u8 result; /* the record byte, then the verdict */

    result = **cursor;
    if (g_GameCellType != result) {
        return 0;
    }
    result = 1;
    return result;
}

/* Returns bit 0 of g_ScenarioState.flags_01, inverted unless the record byte is 1. */
/* func_8015B6F8 */
/* Script condition: the scenario flag, inverted when the record byte is not 1. */
/* func_8015B6F8 */
MATCH u8 Game_TestScenarioFlag(u8** cursor) {
    if (**cursor != 1) {
        return (g_ScenarioState.flags_01 & 0x1) ^ 0x1;
    }
    return g_ScenarioState.flags_01 & 0x1;
}

/* Returns 1 when the first byte of the record at cursor equals the leader's character id. */
/* func_8015B73C */
MATCH u8 Game_IsLeaderEqual(u8** cursor) {
    u8 result; /* the record byte, then the verdict */

    result = **cursor;
    if (g_Game.members[0].chr.character_id != result) {
        return 0;
    }
    result = 1;
    return result;
}

/* Reports bit **cursor of the g_SceneEventFlags flag byte. */
/* func_8015B764 */
MATCH u8 Game_TestEventFlag(u8** cursor) {
    return SYS_TestFlag(g_SaveData.scene_event_flags, **cursor) & BYTE_MASK;
}

/* Forwards the byte at **cursor to Item_VitalHas and returns its low 8 bits. */
/* func_8015B798 */
MATCH u8 Game_HasVitalItem(u8** cursor) {
    return Item_VitalHas(**cursor) & BYTE_MASK;
}

/* Returns 1 when g_SceneRecord.ubyte is at most the first byte of the record at cursor. */
/* func_8015B7C4 */
MATCH u8 Game_IsScenarioAtMost(u8** cursor) {
    u32 result;

    result = **cursor;
    if (g_SceneRecord.ubyte > result) {
        /* the global is at or below the record byte */
        return 0;
    }
    result = 1;
    return result;
}

/* Reports bit 0 of the +0x6F flag of the 0xA4-stride record selected by the byte at *cursor. */
/* func_8015B7F0 */
/* Script condition: the named character has the party flag set. */
/* func_8015B7F0 */
MATCH u8 Game_HasPartyFlag(u8** cursor) {
    s16 flags;

    flags = g_SaveData.characters[**cursor].party_flags;
    if (0x1 & flags) {
        return 1;
    }
    flags = 0;
    return flags;
}

/* Reports bit **cursor of the found-genes mask. */
/* func_8015B83C */
MATCH u8 Game_IsGeneFound(u8** cursor) {
    return SYS_TestFlag((u8*)&g_SaveData.found_genes, **cursor) & BYTE_MASK;
}
