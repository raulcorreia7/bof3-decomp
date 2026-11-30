/* scena02: scene modes. */
#include "scena02_00.h"
#include "area/map.h"

#include "overlays/area/shared/Actor_SeedPartySlot.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

MATCH void func_801F71A4(void) {
    /* Retail takes the handler index from the entry $v0; the uninitialised local reads it. */
    u32 index;

    SYS_DISPATCH_INDEX(D_801FE288, index);
}

MATCH void func_801F71D8(void) {
    *g_Scenario2Flags = 0;
    g_ScriptVarsWord  = 0;
    D_80146872        = 1;
}

#include "overlays/area/shared/Actor_SeedPartySlot.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* func_801F71FC */
MATCH void Scene_ModeEnterArea(void) {
    u8* flags_byte;
    u16 area_id;

    if (g_GameAreaId == AREA_ID_MCNEIL) {
        if (!SYS_TestFlag(g_SceneFlags, 0x37)) {
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
        }
        if (SYS_TestFlag(g_SceneFlags, 0x19)) {
            SYS_SetFlag(g_SceneFlags, 3);
        }
    }
    if (g_GameAreaId == AREA_ID_CEDAR_WOODS_BUNYAN) {
        if (SYS_TestFlag(g_SceneFlags, 0x1D)) {
            if (!SYS_TestFlag(g_SceneFlags, 0x1F)) {
                func_801C1E3C(1);
                func_801FD6FC(3);
                func_801FD6FC(4);
                SCRIPT_VARS_CLEAR_ALL();
                g_ScenarioState.state_04 = 0x15;
                g_ScenarioState.step     = 0;
            }
            if (!SYS_TestFlag(g_SceneFlags, 0x20)) {
                SND_BGMRequest(0xF);
                while (!EMI_IsReady()) {
                    SYS_ThreadWait(1);
                }
                SCRIPT_VARS_CLEAR_ALL();
            }
        }
    }
    if (g_GameAreaId == AREA_ID_CEDAR_WOODS_HOUSE) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                break;
            case 2:
                g_GameFlags ^= 7;
                break;
            case 3:
                break;
            case 5:
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                break;
            case 4:
                g_ScenarioState.step     = 3;
                g_ScriptVars[0]          = 0;
                g_ScenarioState.state_04 = 6;
                break;
            case 6:
                if (!SYS_TestFlag(g_SceneFlags, 0x19)) {
                    g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
                    g_ScriptVars[0]          = 0;
                    g_ScriptVars[1]          = 0;
                    g_ScriptVars[3]          = 0;
                    g_ScenarioState.state_04 = 0x11;
                    SYS_SetFlag(g_SceneFlags, 0x19);
                    SYS_SetFlag(g_SceneFlags, 0x37);
                }
                break;
        }
    }
    if (g_GameAreaId == AREA_ID_CEDAR_WOODS_HOUSE_BALIO_SUNDER) {
        if (!SYS_TestFlag(g_SceneFlags, 0x1D)) {
            g_ScenarioState.state_04 = 0x13;
            g_AreaDrawFlags          = 0;
            g_ScriptVars[0]          = 0;
            g_ScenarioState.step     = 0xA;
        }
    }
    if (g_GameAreaId == AREA_ID_FARM) {
        u8* script_phase = &g_ScriptVars[2];

        switch (*script_phase) {
            case 0:
                if (SYS_TestFlag(g_SceneFlags, 0x1A) && !SYS_TestFlag(g_SceneFlags, 0x1B) && g_GameCellType == 1) {
                    g_AreaDrawFlags = 0;
                    Game_SetScriptActive();
                    g_ScriptVars[0]          = 0;
                    g_ScriptVars[1]          = 0;
                    *script_phase            = 0;
                    g_ScenarioState.step     = 5;
                    g_ScriptVars[3]          = 0;
                    g_ScenarioState.state_04 = 0x12;
                }
                break;
            case 1:
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                break;
        }
    }
    if (g_GameAreaId == AREA_ID_MCNEIL_MANOR_AREA) {
        if (!SYS_TestFlag(g_SceneFlags, 0)) {
            SYS_SetFlag(g_SceneFlags, 0);
            flags_byte = &g_ScenarioState.flags_01;
            *flags_byte |= 1;
            g_GameFlags |= 0x80;
            Game_SetScriptActive();
            g_GameFlags |= 0x30;
            SCRIPT_VARS_CLEAR_ALL();
            g_ScenarioState.step     = 0;
            g_ScenarioState.state_04 = 2;
        }
    }
    area_id = g_GameAreaId;
    if (area_id == AREA_ID_YRAAL_ROAD || (area_id >= AREA_ID_NUE_CAVE && area_id <= AREA_ID_MOUNT_GLAUS) || area_id == AREA_ID_YRAAL_BATTLEFIELD_BEFORE_NUE || area_id == AREA_ID_WYNDIA_WORLD_MAP) {
        SCRIPT_VARS_CLEAR_ALL();
        g_ScenarioState.step     = 0;
        g_ScenarioState.state_04 = 0;
        g_ScenarioState.timer_06 = 0;
    }
    if (g_GameAreaId == AREA_ID_MCNEIL_MANOR_COURTYARD) {
        u8* script_phase = &g_ScriptVars[2];

        switch (*script_phase) {
            case 0:
                Game_ClearScriptActive();
                g_ScriptVars[0] = 0;
                g_ScriptVars[1] = 0;
                *script_phase   = 0;
                g_ScriptVars[3] = 0;
                break;
            case 1:
                if (!SYS_TestFlag(g_SceneFlags, 7)) {
                    g_ScriptVars[0]      = 0;
                    g_ScriptVars[1]      = 0;
                    g_ScriptVars[3]      = 0;
                    g_ScenarioState.step = 4;
                }
                break;
            case 3:
                if (!SYS_TestFlag(g_SceneFlags, 0xC)) {
                    g_ScriptVars[0]      = 0;
                    g_ScriptVars[1]      = 0;
                    g_ScriptVars[3]      = 0;
                    g_ScenarioState.step = 0xF;
                }
                break;
        }
    }
    if (g_GameAreaId == AREA_ID_MCNEIL_MANOR) {
        switch (g_ScriptVars[2]) {
            case 0:
                if (!SYS_TestFlag(g_SceneFlags, 8)) {
                    SCRIPT_VARS_CLEAR_ALL();
                    SYS_SetFlag(g_SceneFlags, 8);
                }
                break;
            case 1:
                break;
            case 2:
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                break;
            case 3:
                break;
            case 4:
                g_ScriptVars[0] = 0;
                break;
        }
    }
    if (g_GameAreaId == AREA_ID_MCNEIL_MANOR_ROOF) {
        u8* script_phase = &g_ScriptVars[2];

        switch (*script_phase) {
            case 0:
                if (!SYS_TestFlag(g_SceneFlags, 0x15)) {
                    g_ScriptVars[0]          = 0;
                    g_ScriptVars[1]          = 0;
                    *script_phase            = 0;
                    g_ScriptVars[3]          = 0;
                    g_AreaDrawFlags          = 0;
                    g_ScenarioState.step     = 0;
                    g_ScenarioState.state_04 = 0x10;
                }
                break;
            case 1:
                break;
            case 2:
                SYS_SetFlag(g_SceneFlags, 0x16);
                Area_CellSetPalette(0x27, 0x15);
                break;
        }
    }
    if (g_GameAreaId == AREA_ID_CAMP_ANGEL_TOWER) {
        if ((g_ScenarioState.flags_01 & 1) != 0 && !SYS_TestFlag(g_SceneFlags, 2)) {
            SYS_SetFlag(g_SceneFlags, 2);
            SND_SeqStop(0, 0);
            SND_BGMRequest(0x4D);
            while (!EMI_IsReady()) {
                SYS_ThreadWait(1);
            }
            SND_BGMPlay(0x4D, 0x64, 8);
        }
    }
    if (g_GameAreaId == AREA_ID_YRAAL_WORLD_MAP) {
        SCRIPT_VARS_CLEAR_ALL();
        g_ScenarioState.step     = 0;
        g_ScenarioState.state_04 = 0;
        g_ScenarioState.timer_06 = 0;
        if ((g_ScenarioState.flags_01 & 1) != 0 && g_GameLastAreaId == AREA_ID_CAMP_ANGEL_TOWER) {
            SYS_ClearFlag(g_SceneFlags, 2);
            SND_SeqStop(0, 0);
            SND_BGMRequest(0x11);
            while (!EMI_IsReady()) {
                SYS_ThreadWait(1);
            }
            SND_BGMPlay(0x11, 0x64, 8);
        }
    }
    g_ScenarioState.mode_02 = 2;
}

#include "overlays/area/shared/Actor_SeedPartySlot.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* func_801F7A60 */
MATCH void Scene_ModeRun(void) {
    SYS_DISPATCH_BYTE(g_SceneStateRoutines, g_ScenarioState.state_04);
}

MATCH void func_801F7A9C(void) {
    if ((SYS_TestFlag(g_SceneFlags, 0x3F) == 0) && (g_GameAreaId == AREA_ID_MCNEIL_MANOR_COURTYARD)) {
        if (SYS_TestFlag(g_SceneFlags, 0x28) != 0) {
            Scene_TestPartyBehindX(0);
        }
        if (SYS_TestFlag(g_SceneFlags, 0x29) != 0) {
            Scene_TestPartyNearY(0);
        }
        if ((SYS_TestFlag(g_SceneFlags, 7) == 0) || (SYS_TestFlag(g_SceneFlags, 0x34) != 0)) {
            if (SYS_TestFlag(g_SceneFlags, 0x2B) != 0) {
                func_801FC0F4(5);
            }
            if (SYS_TestFlag(g_SceneFlags, 0x2C) != 0) {
                func_801FC1A4(5);
            }
        }
        Scene_TestPartyNearY_801FC25C(1);
        func_801FC308(2);
        Scene_TestPartyBandY(3);
        Scene_TestPartyBandY_801FC5D0(4);
        if ((SYS_TestFlag(g_SceneFlags, 7) == 0) || (SYS_TestFlag(g_SceneFlags, 0x34) != 0)) {
            Scene_TestPartyBehindX_801FC3B4(6);
            Scene_TestPartyNearY_801FC46C(7);
            Scene_TestPartyNearX(8);
        }
        if (SYS_TestFlag(g_SceneFlags, 0x2E) == 0) {
            Scene_TestPartyNearX_801FC734(9);
            func_801FC7E4();
            return;
        }
        func_801FC9CC();
    }
}

/* func_801F7C30 */
MATCH void Scene_ModeIdle(void) {
}
