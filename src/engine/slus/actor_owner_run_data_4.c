#include "engine/slus/slus.h"

/* Colour matrix, 16-byte copy block and the script handler table of the resident executable; the emi/etc/game/00 script interpreter indexes the handlers and its tail (g_ScriptFlowOperandHandlers). */

const MATRIX D_8018214C = {
    {{3096, 0, 0}, {3096, 0, 0}, {3096, 0, 0}},
    {0,            0,            0           },
};

/* D_8018216C */
const u8 s_ScriptCopyBlock[16] = {
    0x00, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x50, 0x50, 0x50, 0x50, 0x64, 0x64, 0xA0, 0x64,
};

/* D_8018217C */
const ScriptOpCell g_AreaScriptTests[17] = {
    GUEST_CELL_AS(ScriptOpCallback, Game_IsScenarioEqual),
    GUEST_CELL_AS(ScriptOpCallback, Game_IsAreaEqual),
    GUEST_CELL_AS(ScriptOpCallback, Game_TestSceneFlag),
    GUEST_CELL_AS(ScriptOpCallback, Game_IsScriptVar0Equal),
    GUEST_CELL_AS(ScriptOpCallback, Game_IsScriptVar1Equal),
    GUEST_CELL_AS(ScriptOpCallback, Game_IsScriptVar2Equal),
    GUEST_CELL_AS(ScriptOpCallback, Game_IsScriptVar3Equal),
    GUEST_CELL_AS(ScriptOpCallback, Game_IsScenarioStateEqual),
    GUEST_CELL_AS(ScriptOpCallback, Game_IsCellTypeEqual),
    GUEST_CELL_AS(ScriptOpCallback, Game_TestScenarioFlag),
    0,
    GUEST_CELL_AS(ScriptOpCallback, Game_IsLeaderEqual),
    GUEST_CELL_AS(ScriptOpCallback, Game_TestEventFlag),
    GUEST_CELL_AS(ScriptOpCallback, Game_HasVitalItem),
    GUEST_CELL_AS(ScriptOpCallback, Game_IsScenarioAtMost),
    GUEST_CELL_AS(ScriptOpCallback, Game_HasPartyFlag),
    GUEST_CELL_AS(ScriptOpCallback, Game_IsGeneFound),
};

/* The script variable ops by opcode & 3; the table g_AreaScriptTests ends where it begins. */
/* D_801821C0 */
const ScriptVarOpCell g_ScriptFlowOperandHandlers[4] = {
    GUEST_CELL_AS(ScriptVarOpCallback, Game_ScriptVarSet),
    GUEST_CELL_AS(ScriptVarOpCallback, Game_ScriptVarIsEqual),
    GUEST_CELL_AS(ScriptVarOpCallback, Game_ScriptVarInc),
    GUEST_CELL_AS(ScriptVarOpCallback, Game_TestNever),
};
