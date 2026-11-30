/* area170: code that recurs in other area overlays. */
#include "area170_13.h"

/* func_801F44F8 */
MATCH static void Area_HeShellsGateRun(void) {
    SYS_DISPATCH_BYTE(D_801F57BC + 0x100, SELF(Actor)->header.step);
}

/* func_801F453C */
MATCH static void Area_HeShellsGateStart(void) {
    SELF(Actor)->screen_y = 0;
    SELF(Actor)->header.step++;
    Area_HeShellsDrawGate(0);
}

/* func_801F4574 */
MATCH static void Area_HeShellsGateWaitFlag(void) {
    if (SYS_TestFlag(g_SceneEventFlags, 103) != 0) {
        if (g_GameStateIndex == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
        }
        SELF(Actor)->header.step++;
    }
    Area_HeShellsDrawGate(1);
}

/* func_801F45E4 */
MATCH static void Area_HeShellsGateRise(void) {
    u16 value;

    value                 = SELF(Actor)->screen_y + 0x20;
    SELF(Actor)->screen_y = value;
    if ((s16)value >= 0x100) {
        Area_CellSetPalette(9, 15);
        Actor_Clear();
    }
    Area_HeShellsDrawGate(0);
}

/* func_801F4640 */
#ifdef NON_MATCHING
NON_MATCHING void Area_HeShellsDrawGate(s32 sample_height) {
    POLY_FT4* prim;
    long      depth;
    long      flag;
    s32       i;
    s32       x;
    s32       y;
    s16*      far_z;

    i                         = 0;
    g_ScratchPadVectors[0].vx = g_ScratchPadVectors[2].vx = SELF(Actor)->screen_y - 0x3BC0;
    g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx = SELF(Actor)->screen_y - 0x3AC0;
    far_z                                                 = &g_ScratchPadVectors[3].vz;
    for (; i < 2; i++) {
        SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256), NULL);
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 2, 0xC);
        prim = (POLY_FT4*)g_GfxPrimCursor;
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy = -0x3880 - (i << 4);
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy = -0x3880;
        if (sample_height != 0) {
            y                         = ((s16)(-0x3880 - (i << 4)) + 0x4000) << 9;
            x                         = (g_ScratchPadVectors[0].vx + 0x4000) << 9;
            g_ScratchPadVectors[0].vz = -Area_HeightSample(x, y) / 2;
            g_ScratchPadVectors[2].vz = -Area_HeightSample(x, y) / 2 + (i == 0 ? 0x180 : 0);
            x                         = (g_ScratchPadVectors[1].vx + 0x4000) << 9;
            y                         = (g_ScratchPadVectors[1].vy + 0x4000) << 9;
            g_ScratchPadVectors[1].vz = -Area_HeightSample(x, y) / 2;
            g_ScratchPadVectors[3].vz = -Area_HeightSample(x, y) / 2 + (i == 0 ? 0x180 : 0);
        } else {
            g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz = -0x480;
            if (i == 0) {
                g_ScratchPadVectors[3].vz = -0x300;
            } else {
                g_ScratchPadVectors[3].vz = -0x480;
            }
            g_ScratchPadVectors[2].vz = *far_z = *far_z;
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3,
                      &depth, &flag);
        Area_ApplyTileToQuad(D_801F58C8[i], prim, 1);
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 2, 0x28);
    }
}
#else
INCLUDE_ASM(Area_HeShellsDrawGate);
#endif

/* func_801F4950 */
MATCH static void Area_StartEvent25Step5(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(0x25, 5);
    }
}

/* func_801F49A4 */
MATCH static void Area_StartEvent25StepF(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(0x25, 0xF);
    }
}

/* func_801F49F8 */
MATCH static void Area_StartEvent25Step19(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(0x25, 0x19);
    }
}

/* func_801F4A4C */
MATCH static void Area_AnswerPickStep(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_ARMED()) {
        g_SceneEventState.step = 0x37;
    } else {
        g_SceneEventState.step = 0x34;
    }
}

/* Set the shared game work word's 0x1000 and 0x10 flags. */
/* func_801F4A7C */
MATCH static void Area_HeShellsSetGameFlags1010(void) {
    g_GameFlags |= 0x1010; /* 0x1000 is set by func_801BFF9C; Game_LeaderSwitchRequest reads 0x10 */
}

/* func_801F4A9C */
MATCH static void Area_HeShellsClearGameFlags1010(void) {
    g_GameFlags &= 0xEFEF;
}

/* func_801F4ABC */
MATCH static void Area_HeShellsInit(void) {
    s8* mode;

    mode = &g_SceneEventState.mode;
    if (*mode == 0x33) {
        *mode = 0x25;
    }
    Area_HeShellsSetMap();
    if (g_GameLastCellType == 2) {
        if (g_GameCellType == 1) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x0C));
        }
    }
    if (g_GameLastCellType == 3) {
        if (g_GameCellType == 2) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x0C));
        }
    }
}

MATCH void func_801F4B58(void) {
    u8   slot;
    u16* countdown;

    switch (g_SceneEventState.step) {
        case 0:
            Scene_SetupParty(0);
            g_SceneEventState.step = 1;
            break;
        case 1:
            if (g_ScriptVars[3] == 0x24) {
                SYS_SetFlag(g_SceneEventFlags, 0x55);
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_HE_SHELLS, TO_COORD(6), TO_COORD(63), AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
                g_SceneEventState.step = 0x1E;
            }
            break;
        case 5:
            Scene_SetupParty(1);
            g_SceneEventState.step = 6;
            break;
        case 6:
            if (g_ScriptVars[3] == 0x24) {
                SYS_SetFlag(g_SceneEventFlags, 0x55);
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_HE_SHELLS, TO_COORD(4), TO_COORD(117), AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
                g_SceneEventState.step = 0x1E;
            }
            break;
        case 10:
            Scene_SetupParty(4);
            g_SceneEventState.step = 0xB;
            break;
        case 11:
            if (g_ScriptVars[3] == 0x44) {
                SYS_SetFlag(g_SceneEventFlags, 0x56);
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_HE_SHELLS, TO_COORD(16), TO_COORD(93), AREA_ENTRY_MAP_LOADING | FACING_DOWN_LEFT);
                g_SceneEventState.step = 0x1E;
            }
            break;
        case 15:
            Scene_SetupParty(5);
            g_SceneEventState.step = 0x10;
            break;
        case 16:
            if (g_ScriptVars[3] == 0x44) {
                SYS_SetFlag(g_SceneEventFlags, 0x56);
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_HE_SHELLS, TO_COORD(10), TO_COORD(147), AREA_ENTRY_MAP_LOADING | FACING_LEFT);
                g_SceneEventState.step = 0x1E;
            }
            break;
        case 20:
            Scene_SetupParty(8);
            g_SceneEventState.step = 0x15;
            break;
        case 21:
            if (g_ScriptVars[3] == 0x64) {
                SYS_SetFlag(g_SceneEventFlags, 0x57);
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_HE_SHELLS, TO_COORD(23), TO_COORD(93), AREA_ENTRY_MAP_LOADING | 10);
                g_SceneEventState.step = 0x1E;
            }
            break;
        case 25:
            Scene_SetupParty(9);
            g_SceneEventState.step = 0x1A;
            break;
        case 26:
            if (g_ScriptVars[3] == 0x64) {
                SYS_SetFlag(g_SceneEventFlags, 0x57);
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_HE_SHELLS, TO_COORD(17), TO_COORD(147), AREA_ENTRY_MAP_LOADING | 11);
                g_SceneEventState.step = 0x1E;
            }
            break;
        case 29:
            if (g_ScriptVars[3] == 0) {
                g_GameFlags |= 0x1010;
                SYS_ClearFlag(g_SceneEventFlags, 0x57);
                g_SceneEventState.step = 0x35;
            }
            break;
        case 30:
            if (g_ScriptVars[3] == 0) {
                SYS_ClearFlag(g_SceneEventFlags, 0x55);
                SYS_ClearFlag(g_SceneEventFlags, 0x56);
                SYS_ClearFlag(g_SceneEventFlags, 0x57);
                g_SceneEventState.mode = 0;
                g_SceneEventState.step = 0;
            }
            break;
        case 40:
            slot = Actor_FindFreeSpawned();
            if (slot != GAME_NONE) {
                g_SpawnedActors[slot].header.flags = 1;
                g_SpawnedActors[slot].type         = 0x7D;
                g_SpawnedActors[slot].screen_x     = 100;
                g_SpawnedActors[slot].screen_y     = 100;
                /* FAKE: barrier keeps the message byte load after the slot stores. */
                FAKE_BARRIER();
                g_SpawnedActors[slot].unk_06 = LOBU(g_UIMessageRequest) - 0xB;
            }
            D_801448EE             = 0;
            g_SceneEventState.step = 0x29;
            break;
        case 41:
            if (LOHU(D_801448EE) == 1) {
                g_AreaScrollTargetX         = TO_COORD(26);
                g_AreaScrollTargetY         = TO_COORD(145);
                g_AreaCameraSpeed           = g_RouteSpeedScale[2] << 3;
                g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
                if (g_ScratchPad.cells.bytes[0] != GAME_NONE) {
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags   = 1;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = 0;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x70;
                }
                g_SceneEventState.step = 0x2A;
            }
            if (LOHU(D_801448EE) == 0xFF) {
                g_SceneEventState.step = 0x2D;
            }
            break;
        case 42:
            if (!g_AreaCameraMoving) {
                D_801448EE             = 0x1E;
                g_SceneEventState.step = 0x2B;
            }
            break;
        case 43:
            countdown = &D_801448EE;
            if (--*countdown == 0) {
                *countdown             = 0x1E;
                g_SceneEventState.step = 0x2C;
            }
            break;
        case 44:
            countdown = &D_801448EE;
            if (--*countdown == 0) {
                g_AreaCameraSpeed           = g_RouteSpeedScale[3] << 3;
                g_AreaScrollTargetX         = g_Game.members[0].pos.x.fixed;
                g_AreaScrollTargetY         = g_Game.members[0].pos.y.fixed;
                g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
                if (g_ScratchPad.cells.bytes[0] != GAME_NONE) {
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags   = 1;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -682;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 512;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x38;
                }
                g_SceneEventState.step = 0x2D;
            }
            break;
        case 45:
            if (!g_AreaCameraMoving) {
                Game_ClearScriptActive();
                g_SceneEventState.mode = 0;
                g_SceneEventState.step = 0;
            }
            break;
        case 50:
            MESSAGE_START_WAIT(MSG_AREA170_ASK_ENTER_SPARK_FLOOR);
            g_SceneEventState.step = 0x33;
            break;
        case 52:
            Game_ClearScriptActive();
            Scene_SetupParty(0xC);
            g_SceneEventState.step = 0x35;
            break;
        case 53:
            if (g_GameStateIndex == GAME_REQUEST_IDLE) {
                u16* input;
                u16  held;

                input                        = &g_PadStates[0].held;
                held                         = *input;
                g_ScratchPad.cells.halves[0] = held;
                *input                       = held & 0xFFF;
                *input |= D_801F64B8[held >> 12] << 12;
            }
            break;
        case 55:
            if (g_GameStateIndex == GAME_REQUEST_MESSAGE) {
                break;
            }
            Game_ClearScriptActive();
            g_SceneEventState.mode = 0;
            g_SceneEventState.step = 0;
            break;
        case 60:
            Game_ClearScriptActive();
            g_Game.members[1].u.field.unk_122++;
            g_SceneEventState.mode = 0;
            g_SceneEventState.step = 0;
            /* FAKE: block boundary keeps the second counter below the mode stores. */
            do {
                g_Game.members[2].u.field.unk_122++;
                g_GameFlags &= 0xEFEF;
            } while (0);
            break;
    }
}

/* func_801F53A4 */
MATCH s32 Area_HeShellsStepHook(s32 x, s32 y) {
    /* FAKE: retail addresses the scene flags (g_SceneEventFlags) from the mode byte. */
    u8* mode;

    if (g_GameCellType == 4) {
        if (((y == 0x708000 || y == 0x738000) && (u32)(FIX_INT(x) - 3) < 3U) || (x == 0x28000 && (u32)(FIX_INT(y) - 0x71) < 3U) || (x == 0x58000 && (u32)(FIX_INT(y) - 0x71) < 3U)) {
            Game_SetScriptActive();
            g_SceneEventMode = 0x25;
            g_SceneEventStep = 0;
            return 1;
        }
    }
    if (g_GameCellType != 5) {
        return 0;
    }
    if (((y == 0x8E8000 || y == 0x918000) && (u32)(FIX_INT(x) - 9) < 3U) || (x == 0x88000 && (u32)(FIX_INT(y) - 0x8F) < 3U) || (x == 0xB8000 && (u32)(FIX_INT(y) - 0x8F) < 3U)) {
        Game_SetScriptActive();
        g_SceneEventMode = 0x25;
        g_SceneEventStep = 0xA;
        return 1;
    }
    if (((y == 0x8E8000 || y == 0x918000) && (u32)(FIX_INT(x) - 0x10) < 3U) || (x == 0xF8000 && (u32)(FIX_INT(y) - 0x8F) < 3U) || (x == 0x128000 && (u32)(FIX_INT(y) - 0x8F) < 3U)) {
        Game_SetScriptActive();
        mode             = &g_SceneEventState.mode;
        *mode            = 0x25;
        g_SceneEventStep = 0x14;
        SYS_SetFlag(mode + 0x63D, 0x7E);
        g_GameFlags &= 0xEFEF;
        return 1;
    }
    if (SYS_TestFlag(g_SceneEventFlags, 0x7E) != 0) {
        return 0;
    }
    if (x == 0x208000 && y == 0x900000 && g_Game.members[0].facing == FACING_LEFT) {
        Game_SetScriptActive();
        g_SceneEventMode = 0x25;
        g_SceneEventStep = 0x32;
        return 1;
    }
    if (x == 0x218000 && y == 0x900000 && g_Game.members[0].facing == FACING_RIGHT) {
        g_SceneEventMode = 0x25;
        g_SceneEventStep = 0x3C;
    }
    return 0;
}

MATCH static s32 func_801F5698(void) {
    s8* flags;

    Game_SetScriptActive();
    flags                  = &g_SceneEventState.mode;
    *flags                 = 0x25;
    g_SceneEventState.step = 0x28;
    SYS_ClearFlag(flags + 0x63D, 126U);
    return 1;
}

/* func_801F56E0 */
MATCH static void Area_HeShellsSetEventFlag103(void) {
    SYS_SetFlag(g_SceneEventFlags, 103);
}

MATCH static void func_801F5708(void) {
    Actor* work;
    s32    request;

    work = SELF(Actor);
    if (SYS_TestFlag(g_SceneEventFlags, 121) != 0) {
        request = 1;
    } else if (Item_Add(ITEM_CATEGORY_WEAPON, WEAPON_HE_SHELLS, 1, 0) == 0) {
        request = 3;
    } else {
        SYS_SetFlag(g_SceneEventFlags, 121);
        Script_Select(1);
        UI_MessageStartArea(MSG_AREA170_FOUND_HE_SHELLS);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        goto done;
    }
    UI_MessageRequest(request);
done:
    Scene_SetupParty(13);
    g_GameStateIndex = GAME_REQUEST_MESSAGE;
    SELF_SET(work);
}
