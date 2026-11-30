/* scena06: scene modes. */
#include "scena06_00.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

MATCH void func_801F72A0(void) {
    /* Retail takes the handler index from the entry $v0; the uninitialised local reads it. */
    u32 index;

    SYS_DISPATCH_INDEX(D_801FE3D8, index);
}

MATCH void func_801F72D4(void) {
    func_801FD29C();
    D_80146872 = 1;
}

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* func_801F7300 */
MATCH void Scene_ModeEnterArea(void) {
    if (g_GameAreaId == AREA_ID_WYNDIA_CASTLE) {
        if (!SYS_TestFlag(g_SceneFlags, 3)) {
            g_ScriptVars[0] = 0;
            g_ScriptVars[1] = 0;
            switch (g_EmiLoadedCharacterIndex & 0x7F) {
                case 0:
                    g_Characters[g_CharSlot[5]].party_flags &= 0xFE;
                    g_Characters[g_CharSlot[6]].party_flags &= 0xFE;
                    func_801C1E3C(0);
                    break;
                case 1:
                    g_Characters[g_CharSlot[6]].party_flags &= 0xFE;
                    g_Characters[g_CharSlot[2]].party_flags &= 0xFE;
                    func_801C1E3C(1);
                    break;
                case 2:
                    g_Characters[g_CharSlot[2]].party_flags &= 0xFE;
                    g_Characters[g_CharSlot[5]].party_flags &= 0xFE;
                    func_801C1E3C(2);
                    break;
            }
        }
    }
    if (g_GameAreaId == AREA_ID_RHAPALA_CHECKPOINT) {
        if (SYS_TestFlag(g_SceneFlags, 0xB) && !SYS_TestFlag(g_SceneFlags, 0x3C)) {
            g_AreaDrawFlags = 0;
            Game_SetScriptActive();
            SCRIPT_VARS_CLEAR_ALL();
            g_ScenarioState.step     = 0;
            g_ScenarioState.state_04 = 0x11;
            SYS_SetFlag(g_SceneFlags, 0x3C);
            switch (g_EmiLoadedCharacterIndex & 0x7F) {
                case 0:
                    break;
                case 1:
                    func_801C1E3C(6);
                    func_801C1DF0(7);
                    break;
                case 2:
                    func_801C1E3C(4);
                    func_801C1DF0(7);
                    break;
                case 3:
                    func_801C1E3C(6);
                    func_801C1DF0(8);
                    break;
                case 4:
                    func_801C1E3C(4);
                    func_801C1DF0(8);
                    break;
                case 5:
                    break;
                case 6:
                    func_801C1E3C(7);
                    func_801C1DF0(9);
                    break;
            }
        }
    }
    if (g_GameAreaId == AREA_ID_CAMP_BEFORE_ANGEL_TOWER) {
        if (!SYS_TestFlag(g_SceneFlags, 0xB)) {
            func_801C1DF0(0);
            SCRIPT_VARS_CLEAR_ALL();
        }
        if (SYS_TestFlag(g_SceneFlags, 0xE) && !SYS_TestFlag(g_SceneFlags, 0x11)) {
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            func_801FCD38();
        }
    }
    if (g_GameAreaId == AREA_ID_LIGHTHOUSE_OUTSIDE) {
        if (SYS_TestFlag(g_SceneFlags, 0x2C) && !SYS_TestFlag(g_SceneFlags, 0x3F)) {
            SCRIPT_VARS_CLEAR_ALL();
            SYS_SetFlag(g_SceneFlags, 0x3F);
            Scene_RequestChapterAdvance();
        }
    }
    if (g_GameAreaId == AREA_ID_RHAPALA_WORLD_MAP) {
        u8* script_phase = &g_ScriptVars[2];

        switch (*script_phase) {
            case 0:
                break;
            case 1:
                if (!SYS_TestFlag(g_SceneFlags, 0x1F)) {
                    g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                    Game_ClearScriptActive();
                    g_ScriptVars[0]          = 0;
                    g_ScriptVars[1]          = 0;
                    *script_phase            = 0;
                    g_ScriptVars[3]          = 0;
                    g_ScenarioState.step     = 0;
                    g_ScenarioState.state_04 = 0;
                }
                break;
            case 2:
                if (!SYS_TestFlag(g_SceneFlags, 0x21)) {
                    SYS_SetFlag(g_SceneFlags, 0x21);
                    Game_ClearScriptActive();
                    g_ScriptVars[0]          = 0;
                    g_ScriptVars[1]          = 0;
                    *script_phase            = 0;
                    g_ScriptVars[3]          = 0;
                    g_ScenarioState.step     = 0;
                    g_ScenarioState.state_04 = 0;
                }
                break;
        }
    }
    if (g_GameAreaId == AREA_ID_BEYD_TRAINING) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                if (!SYS_TestFlag(g_SceneFlags, 0x1A)) {
                    g_AreaDrawFlags = 0;
                }
                break;
            case 2:
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                break;
            case 3:
                break;
            case 4:
                func_801BFE34(TO_COORD(0x1D), TO_COORD(0x3E), 0x1B);
                break;
        }
    }
    if (g_GameAreaId == AREA_ID_RHAPALA_DOCK) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                if (!SYS_TestFlag(g_SceneFlags, 0xF)) {
                    g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                }
                break;
            case 2:
                if (!SYS_TestFlag(g_SceneFlags, 0x13)) {
                    g_AreaCameraOffsetZ      = 0x480;
                    g_ScriptVars[3]          = 0;
                    g_AreaCameraRefreshCount = 2;
                    g_AreaDrawFlags          = 0;
                    func_801FCD38();
                }
                break;
        }
        if (SYS_TestFlag(g_SceneFlags, 0x11) && !SYS_TestFlag(g_SceneFlags, 0x3B)) {
            SYS_SetFlag(g_SceneFlags, 0x3B);
            g_AreaDrawFlags = 0;
            func_801FCD38();
            g_ScenarioState.step     = 0x1E;
            g_ScenarioState.state_04 = 6;
        }
    }
    if (g_GameAreaId == AREA_ID_WYNDIA_WORLD_MAP || g_GameAreaId == AREA_ID_MOMO_TOWER_WORLD_MAP || g_GameAreaId == AREA_ID_RHAPALA_WORLD_MAP || g_GameAreaId == AREA_ID_YRAAL_WORLD_MAP) {
        SCRIPT_VARS_CLEAR_ALL();
    }
    g_ScenarioState.mode_02 = 2;
}

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* func_801F7A00 */
MATCH void Scene_ModeRun(void) {
    SYS_DISPATCH_BYTE(g_SceneStateRoutines, g_ScenarioState.state_04);
}

/* func_801F7A3C */
MATCH void Scene_ModeIdle(void) {
}
