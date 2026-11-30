/* scena11: scene modes. */
#include "scena11_00.h"
#include "area/map.h"

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

MATCH void func_801F70BC(void) {
    u8* entity;

    g_SceneEntityKindHandlers[entity[1]]();
    g_AreaCameraRefreshCount = 2;
}

MATCH s32 func_801F7104(void) {
    s32 mode;

    D_801481F8.x             = 0;
    D_801481F8.y             = 0;
    D_801481F8.z             = 0;
    D_801481E8.x             = TO_COORD(g_AreaCameraAngle.vx);
    D_801481E8.y             = TO_COORD(g_AreaCameraAngle.vy);
    D_801481E8.z             = TO_COORD(g_AreaCameraAngle.vz);
    g_AreaCameraRefreshCount = SELF(Actor)->timer;
    mode                     = 1;
    SELF(Actor)->header.mode = mode;
    return mode;
}

MATCH void func_801F7178(void) {
    u16 angle;
    s16 scroll;

    angle                = (u16)g_AreaCameraAngle.vy;
    scroll               = angle + 244;
    g_AreaCameraAngle.vy = angle + 4;
    Area_ScrollAdvance(scroll);
    if (g_AreaCameraAngle.vy >= 241) {
        if (g_GameStateIndex == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
        }
        SELF(Actor)->header.mode = 2;
    }
}

MATCH void func_801F7200(void) {
    u16 angle;
    s16 scroll;

    angle                = (u16)g_AreaCameraAngle.vy;
    scroll               = angle + 236;
    g_AreaCameraAngle.vy = angle - 4;
    Area_ScrollAdvance(scroll);
    if (g_AreaCameraAngle.vy < -240) {
        if (g_GameStateIndex == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
        }
        SELF(Actor)->header.mode = 1;
    }
}

/* func_801F7288 */
MATCH void Scene_RunFrame(void) {
    SYS_DISPATCH_BYTE(g_SceneFrameRoutines, D_80146872);
}

/* func_801F72C4 */
MATCH void Scene_ModeStart(void) {
    g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
    D_80146872      = 1;
}

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* func_801F72E4 */
MATCH void Scene_ModeEnterArea(void) {
    u8*           sub;
    u8            index;
    SpawnedActor* record;

    if (g_GameAreaId == AREA_ID_LEGENDARY_MARINER_HUT) {
        sub = &g_ScriptVars[2];
        switch (*sub) {
            case 0:
                if (SYS_TestFlag(g_SceneFlags, 12) == 0) {
                    break;
                }
                if (SYS_TestFlag(g_SceneFlags, 14) != 0) {
                    break;
                }
                Game_SetScriptActive();
                g_ScriptVars[0]          = 0;
                g_ScriptVars[1]          = 0;
                *sub                     = 0;
                g_ScriptVars[3]          = 0;
                g_AreaDrawFlags          = 0;
                g_ScenarioState.step     = 0;
                g_ScenarioState.state_04 = 8;
                switch (g_EmiLoadedCharacterIndex & 0x7F) {
                    case 7:
                        func_801C1E3C(1);
                        func_801C1E3C(0);
                        Scene_RunScenario(0);
                        break;
                    case 8:
                        func_801C1E3C(1);
                        Scene_RunScenario(1);
                        break;
                    case 9:
                        func_801C1E3C(1);
                        func_801C1E3C(2);
                        Scene_RunScenario(0);
                        break;
                    case 10:
                        func_801C1E3C(1);
                        Scene_RunScenario(2);
                        break;
                    case 13:
                        func_801C1E3C(0);
                        Scene_RunScenario(1);
                        break;
                    case 14:
                        func_801C1E3C(0);
                        func_801C1E3C(2);
                        Scene_RunScenario(0);
                        break;
                    case 15:
                        func_801C1E3C(0);
                        Scene_RunScenario(2);
                        break;
                    case 16:
                        func_801C1E3C(2);
                        Scene_RunScenario(1);
                        break;
                    case 18:
                        func_801C1E3C(2);
                        Scene_RunScenario(2);
                        break;
                }
                break;
            case 1:
                g_AreaDrawFlags = 0x1F;
                break;
            case 2:
                g_AreaDrawFlags = 0;
                break;
        }
    }
    if (g_GameAreaId == AREA_ID_STEEL_BEACH_MAP) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                g_AreaDrawFlags = 0;
                break;
        }
    }
    if (g_GameAreaId == AREA_ID_PARCH) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                g_AreaDrawFlags = 0x1F;
                break;
        }
    }
    if (g_GameAreaId == AREA_ID_ZIG_BOAT) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                Area_ScrollAdvance(0x498);
                g_AreaCameraRefreshCount = 2;
                break;
            case 2:
                g_AreaDrawFlags = 0x1F;
                g_GameFlags |= 0x16;
                break;
            case 3:
                g_AreaDrawFlags = 0x1F;
                break;
        }
    }
    if (g_GameAreaId == AREA_ID_BOAT_FROM_JUNK_TOWN) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                g_AreaDrawFlags = 0;
                g_GameFlags |= 0x16;
                break;
            case 2:
                g_AreaDrawFlags = 0x1F;
                break;
        }
    }
    if (g_GameAreaId == AREA_ID_BLACK_SHIP_BOOST_COUNTER) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                func_801C1E3C(3);
                break;
            case 2:
                Area_ScrollAdvance(0x200);
                g_AreaCameraRefreshCount = 2;
                break;
            case 3:
                break;
            case 4:
                break;
            case 5:
                break;
            case 6:
                break;
            case 7:
                break;
            case 8:
                break;
            case 9:
                break;
            case 10:
                index = Actor_FindFreeSpawned();
                if (index == 0xFF) {
                    break;
                }
                record               = g_SpawnedActors + index;
                record->header.flags = 1;
                record->type         = 0x77;
                record->header.mode  = 1;
                break;
        }
    }
    if (g_GameAreaId == AREA_ID_WYNDIA_WORLD_MAP || g_GameAreaId == AREA_ID_MOMO_TOWER_WORLD_MAP || g_GameAreaId == AREA_ID_RHAPALA_WORLD_MAP || g_GameAreaId == AREA_ID_YRAAL_WORLD_MAP ||
        g_GameAreaId == AREA_ID_DAUNA_WORLD_MAP) {
        g_ScriptVars[0]          = 0;
        g_ScriptVars[1]          = 0;
        g_ScriptVars[2]          = 0;
        g_ScriptVars[3]          = 0;
        g_ScenarioState.step     = 0;
        g_ScenarioState.state_04 = 0;
    }
    g_ScenarioState.mode_02 = 2;
}

#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

/* func_801F7748 */
MATCH void Scene_ModeRun(void) {
    SYS_DISPATCH_BYTE(g_SceneStateRoutines, g_ScenarioState.state_04);
}

/* func_801F7784 */
MATCH void Scene_ModeIdle(void) {
}
