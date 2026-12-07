/* area167: code that recurs in other area overlays. */
#include "area167_13.h"
#include "menu/save_data.h"

/* func_801F35E0 */
MATCH static void Area_MyriaWorkersCueLiftUpdate(void) {
    SYS_DISPATCH_BYTE(D_801F4A68 + 0x38, SELF(Actor)->header.step);
}

/* func_801F3624 */
MATCH static void Area_MyriaWorkersCueLiftStart(void) {
    Actor* work;
    Actor* cell;
    Actor* actor;
    s32    entry;
    s32    pair;
    s32    quad;
    s32    z;

    work            = SELF(Actor);
    entry           = COORD_INT(work->pos.x);
    pair            = entry * 2;
    work->direction = COORD_INT(work->pos.y) == 0;

    cell                    = SELF(Actor);
    COORD_INT(cell->pos.x)  = AREA167_ENTRY_TABLE(u8, 0x18, pair);
    COORD_INT(cell->pos.y)  = AREA167_ENTRY_TABLE(u8, 0x19, pair);
    z                       = -Area_HeightSample(cell->pos.x.fixed, cell->pos.y.fixed) / 2 - AREA167_ENTRY_TABLE(u16, 0x00, pair);
    quad                    = entry * 4;
    actor                   = SELF(Actor);
    COORD_INT(actor->pos.z) = z;
    actor->gravity          = AREA167_ENTRY_TABLE(s32, 0x08, quad);
    actor->screen_y         = 0;

    actor->header.step += 1;
    Area_Update();
}

/* func_801F36FC */
MATCH static void Area_MyriaWorkersCueLiftWaitCue(void) {
    if (g_AreaSceneMode == 0x10) {
        if (g_GameStateIndex == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
        }
        SELF(Actor)->header.step += 1;
    }
    Area_Update();
}

/* func_801F3764 */
MATCH static void Area_MyriaWorkersCueFlagUpdate(void) {
    SYS_DISPATCH_BYTE(D_801F4A68 + 0x48, SELF(Actor)->header.step);
}

/* func_801F37A8 */
MATCH static void Area_MyriaWorkersCueFlagWaitCue(void) {
    if (g_AreaSceneMode == 0x20) {
        if (g_GameStateIndex == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
        }
        SELF(Actor)->header.step += 1;
    }

    if (SYS_TestFlag(g_SaveData.scene_event_flags, 143)) {
        if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD((s32)COORD_INT(SELF(Actor)->pos.x) + 1) | COORD_HALF)) <= COORD_HALF) {
            if (abs(g_Game.members[0].pos.y.fixed - TO_COORD((s32)COORD_INT(SELF(Actor)->pos.y))) <= TO_COORD(1) ||
                abs(g_Game.members[0].pos.y.fixed - TO_COORD((s32)COORD_INT(SELF(Actor)->pos.y) + 1)) <= TO_COORD(1)) {
                if (g_GameStateIndex == GAME_REQUEST_IDLE) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
                }
                SELF(Actor)->header.step += 1;
            }
        }
    }

    Area_Update();
}

MATCH static void func_801F38F0(void) {
    Actor* work;

    if (g_AreaSceneMode == 0x20) {
        goto call;
    }
    work = SELF(Actor);
    if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD((s32)COORD_INT(work->pos.x) + 1) | COORD_HALF)) > TO_COORD(2)) {
        goto advance;
    }
    if (abs(g_Game.members[0].pos.y.fixed - TO_COORD((s32)COORD_INT(work->pos.y))) <= TO_COORD(2)) {
        goto call;
    }
    if (abs(g_Game.members[0].pos.y.fixed - TO_COORD((s32)COORD_INT(work->pos.y) + 1)) <= TO_COORD(2)) {
        goto call;
    }
advance:
    work->header.step++;
call:
    Area_Update();
}

#define AREA167_EFFECT_PART_WORD ((0xBB50u << 16) | 0x9100u)

/* Draws the falling effect as three widening quads, one per layer step. */
/* func_801F39BC */
MATCH void Area_MyriaStationWorkersFallEffectDraw(void) {
    POLY_FT4* prim;
    SVECTOR*  quad;
    long      depth;
    long      flag;
    s32       x;
    s32       y;
    s32       layer;
    s32       size;
    s32       x_high;
    s32       y_high;
    s32       row;
    s32       side;
    s32       z;
    s32       left;
    s32       top;

    layer = SELF(Actor)->param.value - 0x4B;
    if (SELF(Actor)->header.step == 0) {
        SELF(Actor)->vel.y    = ((layer * 3) << 9) + 0xC00 + RANDOM_MASK(0xFF);
        side                  = COORD_FRAC(SELF(Actor)->pos.x) == 0;
        SELF(Actor)->screen_x = D_801F4AC4[side][0];
        side                  = COORD_FRAC(SELF(Actor)->pos.x) == 0;
        SELF(Actor)->screen_y = D_801F4AC4[side][1];
        COORD_INT(SELF(Actor)->pos.y) += RANDOM_MASK(7);
        SELF(Actor)->header.step++;
    }
    if ((g_AreaDrawFlags & AREA_DRAW_CELL_LAYERS) == 0) {
        return;
    }

    SELF(Actor)->pos.y.fixed += SELF(Actor)->vel.y;
    if (COORD_INT(SELF(Actor)->pos.y) > SELF(Actor)->screen_y) {
        COORD_INT(SELF(Actor)->pos.y) = SELF(Actor)->screen_x;
    }

    x    = (SELF(Actor)->pos.x.fixed >> 9) - 0x4EC0;
    y    = (SELF(Actor)->pos.y.fixed >> 9) - (AREA_CELL_ORIGIN - AREA_CELL_HALF);
    size = ((2 - layer) << 8) + abs(0xF - (g_FrameCount & 0x1F));

    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_FIELD_SCENE, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256));

    row    = 0;
    quad   = g_ScratchPadVectors;
    z      = 0xB00;
    y_high = 0;
    x_high = 0;
    top    = y - size;
    left   = x - size;
    do {
        prim = GFX_CURSOR(POLY_FT4);
        row++;
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        quad[0].vx                = left;
        g_ScratchPadVectors[0].vy = top;
        g_ScratchPadVectors[0].vz = z;
        quad[1].vx                = x + size + x_high;
        quad[1].vy                = top;
        quad[1].vz                = z;
        setVector(&quad[2], left, y + size + y_high, z);
        quad[3].vx = x + size + x_high;
        quad[3].vz = z;
        quad[3].vy = y + size + y_high;
        RotTransPers4(&quad[0], &quad[1], &quad[2], &quad[3], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3, &depth, &flag);
        Area_ApplyTileToQuad(layer | AREA167_EFFECT_PART_WORD, prim, 1);
        GFX_AddPrim(GFX_LAYER_FIELD_SCENE, sizeof(POLY_FT4));
        top += 0x180;
        y_high += 0x180;
        left += 0xA00;
        x_high += 0xA00;
    } while (row < 3);
}

MATCH static void func_801F3CE0(void) {
    s8 variant;

    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice != 2) {
        variant = 2;
        if (g_UIMessageChoice == 0) {
            variant = 1;
        }
        g_ScriptVars[2] = variant;
        Game_SetScriptActive();
        g_ScriptVars[3]             = 0x40;
        g_SaveData.scene_event.mode = 0x20;
        g_SaveData.scene_event.step = 0x15;
    }
}

MATCH static void func_801F3D54(void) {
    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice != 2) {
        if (g_UIMessageChoice == 0) {
            g_ScriptVars[2] = 0;
        } else {
            g_ScriptVars[2] = 2;
        }
        Game_SetScriptActive();
        g_ScriptVars[3]             = 0x40;
        g_SaveData.scene_event.mode = 0x20;
        g_SaveData.scene_event.step = 0x14;
    }
}

MATCH static void func_801F3DD4(void) {
    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice != 2) {
        if (g_UIMessageChoice == 0) {
            g_ScriptVars[2] = 0;
        } else {
            g_ScriptVars[2] = 1;
        }
        Game_SetScriptActive();
        g_ScriptVars[3]             = 0x40;
        g_SaveData.scene_event.mode = 0x20;
        g_SaveData.scene_event.step = 0x14;
    }
}

/* func_801F3E54 */
MATCH static void Area_AnswerStartScript(void) {
    AREA167_START_SCRIPT_ON_IDLE();
}

/* func_801F3EB4 */
MATCH static void Area_AnswerStartScript_801F3EB4(void) {
    AREA167_START_SCRIPT_ON_IDLE();
}

/* func_801F3F14 */
MATCH static void Area_MyriaWorkersSetSceneMode2(void) {
    g_AreaSceneMode = 2;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_EndCutscene.inc.c"

MATCH static void func_801F3F58(void) {
    if (g_GameCellType == 2) {
        if (SYS_TestFlag(g_SaveData.scene_event_flags, 76)) {
            SYS_ClearFlag(g_SaveData.scene_event_flags, 76);
            g_ScriptState->script_index = 5;
            g_ScriptState->cursor       = 0xFFFE;
            return;
        }
        if (!SYS_TestFlag(g_SaveData.scene_event_flags, 75)) {
            COORD_INT(SELF(Actor)->pos.z) = -0x240;
            SELF(Actor)->header.flags |= ACTOR_FLAG_HIDDEN;
            return;
        }
    }
    if (g_GameCellType == 1) {
        if (SYS_TestFlag(g_SaveData.scene_event_flags, 76)) {
            SYS_ClearFlag(g_SaveData.scene_event_flags, 76);
            g_ScriptState->script_index = 4;
            g_ScriptState->cursor       = 0xFFFE;
            return;
        }
        if (SYS_TestFlag(g_SaveData.scene_event_flags, 75)) {
            COORD_INT(SELF(Actor)->pos.z) = 2496;
            SELF(Actor)->header.flags |= ACTOR_FLAG_HIDDEN;
            return;
        }
    }
    COORD_INT(SELF(Actor)->pos.z) = 960;
}

MATCH static void func_801F4080(void) {
    Actor* work;

    work = SELF(Actor);
    if (COORD_INT(work->pos.z) != 960) {
        work->header.flags &= ~ACTOR_FLAG_HIDDEN;
        SYS_ToggleFlag(g_SaveData.scene_event_flags, 75);
    } else {
        g_ScriptState->cursor += 8;
    }
}

/* func_801F40F4 */
MATCH static void Area_MyriaWorkersSkipScriptUnlessFlag75(void) {
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 75) == 0) {
        g_ScriptState->cursor += 3;
    }
}

MATCH void func_801F4140(void) {
    if (g_GameCellType == 2) {
        if (SYS_TestFlag(g_SaveData.scene_event_flags, 74)) {
            SYS_ClearFlag(g_SaveData.scene_event_flags, 74);
            g_ScriptState->cursor = 0xFFFE;
            if (g_GameLastCellType == 0) {
                g_ScriptState->script_index = 7;
                return;
            }
            g_ScriptState->script_index = 8;
            return;
        }
        if (SYS_TestFlag(g_SaveData.scene_event_flags, 72) == 0) {
            if (SYS_TestFlag(g_SaveData.scene_event_flags, 73) == 0) {
                COORD_INT(SELF(Actor)->pos.z) = 2496;
            } else {
                COORD_INT(SELF(Actor)->pos.z) = -0x240;
            }
            SELF(Actor)->header.flags |= ACTOR_FLAG_HIDDEN;
            return;
        }
    }

    if (g_GameCellType == 1) {
        if (SYS_TestFlag(g_SaveData.scene_event_flags, 74)) {
            SYS_ClearFlag(g_SaveData.scene_event_flags, 74);
            g_ScriptState->script_index = 7;
            g_ScriptState->cursor       = 0xFFFE;
            return;
        }
        if (SYS_TestFlag(g_SaveData.scene_event_flags, 73) == 0) {
            COORD_INT(SELF(Actor)->pos.z) = 2496;
            SELF(Actor)->header.flags |= ACTOR_FLAG_HIDDEN;
            return;
        }
    }

    COORD_INT(SELF(Actor)->pos.z) = 960;
}

MATCH static void func_801F42C4(void) {
    if (COORD_INT(SELF(Actor)->pos.z) != 960) {
        SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
        if (g_GameCellType == 1) {
            SYS_SetFlag(g_SaveData.scene_event_flags, 72);
            SYS_ClearFlag(g_SaveData.scene_event_flags, 73);
        } else if (g_GameCellType == 2) {
            SYS_ClearFlag(g_SaveData.scene_event_flags, 72);
            SYS_SetFlag(g_SaveData.scene_event_flags, 73);
        } else if (g_GameCellType == 3) {
            SYS_ClearFlag(g_SaveData.scene_event_flags, 72);
            SYS_ClearFlag(g_SaveData.scene_event_flags, 73);
        }
    } else {
        g_ScriptState->cursor += 8;
    }
}

/* func_801F43B8 */
MATCH static void Area_MyriaStationWorkersSkipByCellType(void) {
    if ((g_GameCellType == 2) && (g_ScriptVars[2] == 0)) {
        g_ScriptState->cursor += 3;
    }
    if (g_GameCellType == 1) {
        g_ScriptState->cursor += 3;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ActorPlaceAtFocus.inc.c"

/* func_801F446C */
MATCH static void Area_SetSceneMode1(void) {
    g_AreaSceneMode = 1;
}

/* func_801F4480 */
MATCH static void Area_MyriaWorkersSetSceneMode16(void) {
    g_AreaSceneMode = 0x10;
}

MATCH void func_801F4494(void) {
    u8*  flag;
    u8*  mode;
    u16* countdown;

    switch (g_SaveData.scene_event.step) {
        case 0:
            Scene_SetupParty(0);
            g_SaveData.scene_event.step = 1;
            break;
        case 1:
            if (g_ScriptVars[3] == 0x18) {
                mode                        = &g_SaveData.scene_event.mode;
                *mode                       = 0;
                g_SaveData.scene_event.step = 0;
                /* FAKE: retail reaches g_SceneEventFlags as the mode byte plus 0x63D. */
                SYS_SetFlag(mode + 0x63D, 0x46);
                Game_RequestAreaChange(AREA_ID_CAER_XHAN_LIFT_RIDE, TO_COORD(8), TO_COORD(12), AREA_ENTRY_MAP_LOADING | FACING_UP);
            }
            break;
        case 5:
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
            g_SaveData.scene_event.step  = 6;
            g_SaveData.scene_event_timer = 0xA;
            break;
        case 6:
            if (--LOHU(g_SaveData.scene_event_timer) == 0) {
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode = 0;
                g_SaveData.scene_event.step = 0;
            }
            break;
        case 10:
            if (g_ScriptVars[3] == 0x64) {
                Scene_SetupParty(5);
                g_SaveData.scene_event.step = 0xB;
            }
            break;
        case 11:
            if (g_ScriptVars[3] == 0x74) {
                if (g_GameCellType == 2) {
                    Game_RequestAreaChange(AREA_ID_MYRIA_STATION_WORKERS, TO_COORD(19), TO_COORD(154), AREA_ENTRY_MAP_LOADING | FACING_LEFT);
                } else {
                    Game_RequestAreaChange(AREA_ID_MYRIA_STATION_WORKERS, TO_COORD(10), TO_COORD(30), AREA_ENTRY_MAP_LOADING | FACING_DOWN_LEFT);
                }
                SYS_ToggleFlag(g_SaveData.scene_event_flags, 0x4B);
                SYS_SetFlag(g_SaveData.scene_event_flags, 0x4C);
                g_SaveData.scene_event.step = 0xC;
            }
            break;
        case 12:
            if (g_ScriptVars[3] == 0) {
                if (g_GameCellType == 0) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
                }
                g_ScriptVars[2]             = 0;
                g_SaveData.scene_event.mode = 0;
                g_SaveData.scene_event.step = 0;
            }
            break;
        case 20:
            if (g_ScriptVars[3] == 0x44) {
                Scene_SetupParty(2);
                g_SaveData.scene_event.step = 0x18;
            }
            break;
        case 21:
            Scene_SetupParty(8);
            g_SaveData.scene_event.step = 0x18;
            break;
        case 24:
            flag = &g_ScriptVars[3];
            if (*flag == 0x54) {
                if (g_ScriptVars[2] == 0) {
                    *flag = 0;
                    Game_ClearScriptActive();
                    Game_RequestAreaChange(AREA_ID_MYRIA_STATION_WORKERS, TO_COORD(26) + COORD_HALF, TO_COORD(86), FACING_DOWN);
                    SYS_ClearFlag(g_SaveData.scene_event_flags, 0x48);
                    SYS_ClearFlag(g_SaveData.scene_event_flags, 0x49);
                } else if (g_ScriptVars[2] == 1) {
                    Game_RequestAreaChange(AREA_ID_MYRIA_STATION_WORKERS, TO_COORD(32), TO_COORD(15), AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
                    SYS_SetFlag(g_SaveData.scene_event_flags, 0x48);
                    SYS_ClearFlag(g_SaveData.scene_event_flags, 0x49);
                } else if (g_ScriptVars[2] == 2) {
                    Game_RequestAreaChange(AREA_ID_MYRIA_STATION_WORKERS, TO_COORD(41), TO_COORD(139), AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
                    SYS_ClearFlag(g_SaveData.scene_event_flags, 0x48);
                    SYS_SetFlag(g_SaveData.scene_event_flags, 0x49);
                }
                if (g_GameCellType == 0) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
                }
                SYS_SetFlag(g_SaveData.scene_event_flags, 0x4A);
                g_SaveData.scene_event.step = 0xC;
            }
            break;
        case 30:
            g_SaveData.scene_event.step = 0x1F;
            break;
        case 31:
            if (!WINDOW_EFFECT_BUSY()) {
                g_AreaSceneMode              = 0x20;
                g_SaveData.scene_event_timer = 0x1E;
                g_SaveData.scene_event.step  = 0x20;
            }
            break;
        case 32:
            countdown = &g_SaveData.scene_event_timer;
            if (--*countdown == 0) {
                Game_ClearScriptActive();
                /* FAKE: retail reaches g_SceneEventFlags as the countdown halfword plus 0x31D. */
                SYS_SetFlag(countdown + 0x31D, 0x90);
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_MAIN_HALL, TO_COORD(21), TO_COORD(4), FACING_LEFT);
                g_AreaWalkFlags |= AREA_WALK_ENTRY_PENDING;
                g_SaveData.scene_event.mode = 0;
                g_SaveData.scene_event.step = 0;
            }
            break;
    }
}

/* func_801F48B4 */
MATCH static u8 Area_TestEventTrigger(s32 x, s32 y) {
    if (FIX_INT(y) == 102 && (u32)(FIX_INT(x) - 20) < 3) {
        Scene_StartEvent(0x20, 0);
        return 1;
    }
    return 0;
}

/* Sets the flag bit of the trigger record that matches the two cell coordinates and starts scene event 0x20. */
/* func_801F4914 */
MATCH s32 Area_MyriaStationWorkersStartTrigger(s32 x, s32 y) {
    s32 i;
    s32 off;
    u8* mode;

    i = 0;
    x &= BYTE_MASK;
    y &= BYTE_MASK;
    mode = &g_Game.members[0].facing;
    off  = 0;
    for (; i <= 0; i++, off += 4) {
        if (x == D_801F68B4[off] && y == D_801F68B4[off + 1] && (D_801F68B4[off + 2] & 0xF) == *mode) {
            break;
        }
    }
    if (i == 1) {
        return 0;
    }
    SYS_ToggleFlag(g_SaveData.scene_event_flags, D_801F68B4[i * 4 + 3]);
    Game_SetScriptActive();
    g_SaveData.scene_event.mode = 0x20;
    g_SaveData.scene_event.step = 5;
    return 1;
}

/* Area_MyriaWorkersInit */
/* func_801F49F0 */
MATCH static void Area_MyriaWorkersInit(void) {
    if ((g_GameCellType == 0) && (SYS_TestFlag(g_SaveData.scene_event_flags, 143) != 0) && (SYS_TestFlag(g_SaveData.scene_event_flags, 144) == 0)) {
        g_AreaCameraOffsetZ         = 0x980;
        g_SaveData.scene_event.mode = 0x20;
        g_SaveData.scene_event.step = 0x1E;
    }
}

u8 D_801F4A68[44] = {0,  254, 192, 253, 64, 254, 192, 255, 12, 1,  80,  20, 8,  1,   80,  20, 48, 1,   80,  1,  50, 1,
                     80, 1,   8,   37,  26, 84,  10,  105, 35, 90, 204, 44, 31, 128, 160, 46, 31, 128, 224, 47, 31, 128};

u8 D_801F4A94[16] = {60, 48, 31, 128, 76, 49, 31, 128, 1, 255, 0, 0, 36, 54, 31, 128};

u8 D_801F4AA4[12] = {252, 54, 31, 128, 224, 47, 31, 128, 188, 49, 31, 128};

u8 D_801F4AB0[12] = {204, 44, 31, 128, 168, 55, 31, 128, 224, 47, 31, 128};

u8 D_801F4ABC[12] = {240, 56, 31, 128, 76, 49, 31, 128, 0, 115, 50, 170};

u8 g_AreaExits[120] = {35, 90, 167, 0,  0, 46, 128, 27, 1,  2,  7,   0,  47,  27, 167, 0,  0, 36, 128, 90, 1,  2,  3,   0,  24,  77, 167, 0,  0,  25,  128, 4, 1,  3,  3,   0,  24, 4, 167, 0,
                       0,  23, 0,   78, 1, 2,  7,   0,  26, 13, 167, 0,  128, 35, 0,   50, 0, 2,  1,   0,  35, 51, 167, 0,  128, 26, 0,   14, 0,  2,   5,   0, 11, 88, 167, 0,  0,  9, 128, 22,
                       1,  2,  3,   0,  8, 22, 167, 0,  0,  10, 128, 88, 1,   2,  7,   0,  8, 37, 168, 0,  0,  78, 128, 34, 1,   3,  7,   0,  10, 105, 168, 0, 0,  50, 128, 16, 1,  2, 7,   0};

u8 g_AreaUnk2C[48] = {29, 85, 1, 1, 0, 128, 2, 0, 35, 13, 1, 1, 1, 128, 2, 0, 44, 137, 1, 1, 2, 128, 2, 0, 9, 27, 7, 1, 3, 128, 2, 0, 17, 151, 7, 1, 4, 128, 2, 0, 10, 105, 135, 2, 7, 128, 1, 0};

u8 g_AreaSetupStream[312] = {
    240, 8,   0,  241, 12,  70, 183, 0,   21,  0,   99,  4,   3,  0,  128, 0,   1,  0,   255, 255, 183, 0,   21,  0,   99,  4,   3,  0,  128, 1,  9, 1,  255, 255, 253, 183, 0,   40,  0,
    99,  4,   3,  0,   128, 0,  2,   0,   255, 255, 183, 0,   40, 0,  99,  4,   3,  0,   128, 1,   10,  1,   255, 255, 254, 224, 24, 0,  1,   0,  0, 72, 224, 24,  0,   2,   0,   1,   73,
    224, 24,  0,  3,   0,   1,  41,  224, 24,  1,   0,   0,   50, 75, 224, 24,  1,  5,   0,   0,   76,  224, 24,  1,   10,  0,   0,  75, 224, 24, 1, 25, 0,   45,  76,  224, 24,  1,   30,
    0,   70,  75, 224, 24,  1,  20,  0,   20,  76,  254, 240, 8,  1,  224, 24,  0,  0,   0,   90,  75,  224, 24,  0,   10,  0,   80, 76, 224, 24, 0, 15, 0,   120, 75,  224, 24,  0,   25,
    0,   100, 76, 224, 24,  0,  20,  0,   110, 75,  224, 24,  0,  30, 0,   140, 76, 254, 240, 8,   1,   181, 0,   41,  0,   136, 4,  2,  0,   0,  2, 6,  1,   255, 255, 179, 0,   16,  0,
    154, 4,   2,  0,   0,   2,  3,   2,   255, 255, 254, 240, 8,  2,  224, 24,  0,  0,   0,   1,   41,  181, 0,   32,  0,   12,  4,  2,  0,   0,  2, 6,  1,   255, 255, 179, 0,   7,   0,
    30,  4,   2,  0,   0,   2,  3,   2,   255, 255, 254, 240, 8,  3,  241, 12,  72, 241, 12,  73,  181, 0,   40,  0,   55,  4,   2,  0,  0,   2,  6, 1,  255, 255, 254, 254, 254, 144, 0,
    79,  0,   0,  6,   0,   86, 126, 25,  0,   0,   1,   144, 0,  75, 0,   0,   26, 0,   94,  127, 8,   0,   0,   0,   144, 1,   2,  0,  0,   39, 0, 92, 158, 79,  1,   0,   0,   255, 0};

u8 g_AreaScript0[4] = {255, 0, 0, 0};

u8 g_AreaScript1[20] = {214, 172, 0, 173, 16, 222, 0, 178, 2, 242, 3, 26, 174, 242, 3, 12, 172, 24, 46, 255};

u8 g_AreaScript2[24] = {3, 9, 214, 242, 7, 8, 172, 40, 242, 7, 30, 178, 3, 222, 1, 172, 48, 173, 0, 214, 134, 1, 0, 0};

u8 g_AreaScript3[52] = {222, 2,   173, 96,  222, 3,   178, 5,   244, 3,   192, 32, 178, 6, 172, 100, 173, 112, 178, 5,   222, 4,  1,   64, 0, 244,
                        5,   192, 16,  172, 116, 244, 7,   192, 16,  255, 10,  0,  244, 1, 192, 16,  172, 116, 244, 255, 192, 16, 255, 0,  0, 0};

u8 g_AreaScript4[16] = {244, 7, 192, 0, 244, 3, 192, 32, 178, 6, 172, 120, 134, 3, 255, 0};

u8 g_AreaScript5[16] = {244, 255, 192, 0, 244, 3, 192, 32, 178, 6, 172, 120, 134, 3, 255, 0};

u8 g_AreaScript6[52] = {222, 5,   173, 64,  222, 6,   178, 5,   244, 3,   192, 32, 178, 6, 172, 68, 173, 80, 178, 5,   222, 7,  1,   64, 0, 244,
                        5,   192, 16,  172, 84,  244, 7,   192, 16,  255, 10,  0,  244, 1, 192, 16, 172, 84, 244, 255, 192, 16, 255, 0,  0, 0};

u8 g_AreaScript7[16] = {244, 7, 192, 0, 244, 3, 192, 32, 178, 6, 172, 88, 134, 6, 255, 0};

u8 g_AreaScript8[16] = {244, 255, 192, 0, 244, 3, 192, 32, 178, 6, 172, 88, 134, 6, 255, 0};

u8 g_AreaScript9[32] = {214, 10, 0, 3, 8, 4, 17, 6, 64, 1, 64, 2, 10, 1, 212, 0, 0, 254, 128, 0, 0, 16, 174, 1, 64, 0, 10, 2, 80, 1, 64, 0};

u8 g_AreaScript10[56] = {214, 212, 0, 0,   254, 128, 4, 0,   0, 10, 0,  4,   0, 6,  64, 4,  64, 3,  10, 3,  3, 8,  4, 40,  6,   64, 1, 64,
                         2,   10,  1, 212, 0,   0,   1, 128, 0, 0,  16, 174, 1, 64, 0,  10, 2,  80, 1,  64, 0, 10, 4, 214, 134, 9,  0, 0};

u8* g_AreaScripts[11] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3, g_AreaScript4, g_AreaScript5, g_AreaScript6, g_AreaScript7, g_AreaScript8, g_AreaScript9, g_AreaScript10};

u8 g_AreaScript14_0[8] = {243, 0, 1, 2, 0, 0, 0, 0};

u8 g_AreaScript14_1[8] = {243, 3, 4, 5, 1, 0, 0, 0};

u8 g_AreaScript14_2[4] = {195, 6, 7, 8};

u8 g_AreaScript14_3[4] = {195, 9, 10, 11};

u8 g_AreaScript14_4[4] = {195, 12, 13, 14};

u8 g_AreaScript14_5[4] = {195, 15, 16, 17};

u8 g_AreaScript14_6[4] = {195, 18, 19, 20};

u8 g_AreaScript14_7[4] = {195, 21, 22, 23};

u8 g_AreaScript14_8[4] = {195, 24, 25, 25};

u8 g_AreaScript14_9[4] = {195, 26, 26, 26};

u8 g_AreaScript14_10[8] = {243, 27, 28, 29, 1, 0, 0, 0};

u8 g_AreaScript14_11[16] = {248, 7, 0, 3, 32, 40, 172, 8, 95, 95, 172, 16, 173, 24, 255, 0};

u8 g_AreaScript14_12[12] = {130, 248, 7, 0, 4, 1, 40, 173, 8, 131, 255, 0};

u8 g_AreaScript14_13[12] = {130, 248, 7, 0, 5, 1, 40, 173, 8, 131, 255, 0};

u8 g_AreaScript14_14[24] = {248, 7, 0, 0, 1, 72, 173, 48, 248, 4, 247, 21, 0, 104, 0, 32, 5, 172, 0, 133, 219, 240, 216, 0};

u8 g_AreaScript14_15[20] = {248, 7, 0, 1, 1, 72, 173, 48, 248, 4, 247, 21, 0, 104, 0, 32, 5, 219, 239, 0};

u8 g_AreaScript14_16[20] = {248, 7, 0, 2, 1, 72, 173, 48, 248, 4, 247, 21, 0, 104, 0, 32, 5, 219, 239, 0};

u8 g_AreaScript14_17[16] = {78, 24, 248, 7, 1, 6, 16, 56, 172, 72, 95, 95, 172, 80, 255, 0};

u8 g_AreaScript14_18[12] = {130, 248, 7, 1, 7, 1, 56, 173, 72, 131, 255, 0};

u8 g_AreaScript14_19[12] = {130, 248, 7, 1, 8, 1, 56, 173, 72, 131, 255, 0};

u8 g_AreaScript14_20[24] = {248, 7, 1, 6, 1, 56, 173, 88, 248, 4, 247, 32, 0, 15, 0, 32, 5, 172, 0, 133, 219, 240, 216, 0};

u8 g_AreaScript14_21[20] = {248, 7, 1, 7, 1, 56, 173, 88, 248, 4, 247, 32, 0, 15, 0, 32, 5, 219, 239, 0};

u8 g_AreaScript14_22[20] = {248, 7, 1, 8, 1, 56, 173, 88, 248, 4, 247, 32, 0, 15, 0, 32, 5, 219, 239, 0};

u8 g_AreaScript14_23[24] = {248, 7, 1, 6, 1, 56, 173, 88, 248, 4, 247, 41, 0, 139, 0, 32, 5, 172, 0, 133, 219, 240, 216, 0};

u8 g_AreaScript14_24[20] = {248, 7, 1, 7, 1, 56, 173, 88, 248, 4, 247, 41, 0, 139, 0, 32, 5, 219, 239, 0};

u8 g_AreaScript14_25[20] = {248, 7, 1, 8, 1, 56, 173, 88, 248, 4, 247, 41, 0, 139, 0, 32, 5, 219, 239, 0};

u8 g_AreaScript14_26[16] = {62, 72, 248, 7, 2, 6, 16, 40, 172, 104, 95, 95, 172, 112, 255, 0};

u8 g_AreaScript14_27[12] = {130, 248, 7, 2, 7, 16, 40, 173, 104, 131, 255, 0};

u8 g_AreaScript14_28[12] = {130, 248, 7, 2, 8, 16, 40, 173, 104, 131, 255, 0};

u8 g_AreaScript14_29[24] = {248, 7, 2, 6, 1, 40, 173, 120, 248, 4, 247, 10, 0, 30, 0, 32, 3, 172, 0, 133, 219, 240, 216, 0};

u8 g_AreaScript14_30[20] = {248, 7, 2, 7, 1, 40, 173, 120, 248, 4, 247, 10, 0, 30, 0, 32, 3, 219, 239, 0};

u8 g_AreaScript14_31[20] = {248, 7, 2, 8, 1, 40, 173, 120, 248, 4, 247, 10, 0, 30, 0, 32, 3, 219, 239, 0};

u8 g_AreaScript14_32[24] = {248, 7, 2, 6, 1, 40, 173, 120, 248, 4, 247, 19, 0, 154, 0, 32, 3, 172, 0, 133, 219, 240, 216, 0};

u8 g_AreaScript14_33[20] = {248, 7, 2, 7, 1, 40, 173, 120, 248, 4, 247, 19, 0, 154, 0, 32, 3, 219, 239, 0};

u8 g_AreaScript14_34[20] = {248, 7, 2, 8, 1, 40, 173, 120, 248, 4, 247, 19, 0, 154, 0, 32, 3, 219, 239, 0};

u8 g_AreaScript14_35[8] = {78, 25, 222, 10, 25, 172, 84, 255};

u8 g_AreaScript14_36[4] = {239, 0, 0, 0};

u8 g_AreaScript14_37[8] = {13, 0, 0, 0, 0, 255, 0, 0};

u8 g_AreaScript14_38[32] = {248, 7, 0, 0, 1, 72, 173, 48, 227, 10, 95, 95, 174, 173, 50, 180, 140, 248, 4, 247, 21, 0, 104, 0, 32, 5, 172, 0, 133, 219, 240, 216};

u8 g_AreaScript14_39[20] = {248, 7, 0, 1, 1, 72, 173, 49, 248, 4, 247, 21, 0, 104, 0, 32, 5, 219, 239, 0};

u8 g_AreaScript14_40[20] = {248, 7, 0, 2, 1, 72, 173, 49, 248, 4, 247, 21, 0, 104, 0, 32, 5, 219, 239, 0};

u8 g_AreaScript14_41[20] = {232, 3, 250, 1, 6, 3, 128, 173, 16, 250, 3, 28, 3, 128, 243, 3, 10, 253, 160, 239};

u8 g_AreaScript14_42[20] = {244, 253, 160, 0, 232, 3, 243, 7, 10, 3, 128, 250, 7, 28, 3, 128, 239, 0, 0, 0};

u8* g_AreaScripts14[43] = {g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,  g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,
                           g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11, g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17,
                           g_AreaScript14_18, g_AreaScript14_19, g_AreaScript14_20, g_AreaScript14_21, g_AreaScript14_22, g_AreaScript14_23, g_AreaScript14_24, g_AreaScript14_25, g_AreaScript14_26,
                           g_AreaScript14_27, g_AreaScript14_28, g_AreaScript14_29, g_AreaScript14_30, g_AreaScript14_31, g_AreaScript14_32, g_AreaScript14_33, g_AreaScript14_34, g_AreaScript14_35,
                           g_AreaScript14_36, g_AreaScript14_37, g_AreaScript14_38, g_AreaScript14_39, g_AreaScript14_40, g_AreaScript14_41, g_AreaScript14_42};

u8 g_AreaSetupChain0[16] = {241, 12, 71, 208, 0, 0, 1, 253, 208, 0, 0, 2, 254, 255, 0, 0};

u8 g_AreaSetupChain1[16] = {241, 12, 71, 208, 0, 0, 1, 253, 208, 0, 0, 3, 254, 255, 0, 0};

u8 g_AreaSetupChain2[16] = {241, 12, 71, 208, 0, 0, 1, 253, 208, 0, 0, 4, 254, 255, 0, 0};

u8 g_AreaSetupChain3[16] = {241, 12, 71, 208, 0, 0, 1, 253, 208, 0, 0, 5, 254, 255, 0, 0};

u8 g_AreaSetupChain4[16] = {241, 12, 71, 208, 0, 0, 1, 253, 208, 0, 0, 6, 254, 255, 0, 0};

u8* g_AreaSetupLists[5] = {g_AreaSetupChain0, g_AreaSetupChain1, g_AreaSetupChain2, g_AreaSetupChain3, g_AreaSetupChain4};

u8 g_AreaDefTarget2[2800] = {
    3, 0, 224, 255, 160, 255, 96,  254, 224, 255, 112, 255, 96,  254, 32,  0,   160, 255, 96,  254, 32,  0,   112, 255, 96,  254, 0,   0,   0,   0,   0,   240, 204, 170, 204, 165, 212, 170, 212, 165,
    3, 0, 192, 255, 80,  255, 128, 254, 64,  0,   80,  255, 128, 254, 224, 255, 112, 255, 96,  254, 32,  0,   112, 255, 96,  254, 0,   0,   184, 247, 80,  242, 199, 160, 216, 160, 204, 165, 212, 165,
    3, 0, 192, 255, 192, 255, 128, 254, 192, 255, 80,  255, 128, 254, 224, 255, 160, 255, 96,  254, 224, 255, 112, 255, 96,  254, 19,  247, 0,   0,   185, 242, 199, 176, 199, 160, 204, 170, 204, 165,
    3, 0, 64,  0,   192, 255, 128, 254, 32,  0,   160, 255, 96,  254, 64,  0,   80,  255, 128, 254, 32,  0,   112, 255, 96,  254, 237, 8,   0,   0,   185, 242, 216, 176, 212, 170, 216, 160, 212, 165,
    3, 0, 64,  0,   192, 255, 128, 254, 192, 255, 192, 255, 128, 254, 32,  0,   160, 255, 96,  254, 224, 255, 160, 255, 96,  254, 0,   0,   72,  8,   80,  242, 216, 176, 199, 176, 212, 170, 204, 170,
    3, 0, 80,  255, 112, 255, 128, 255, 80,  255, 80,  255, 128, 255, 80,  255, 112, 255, 16,  255, 80,  255, 80,  255, 16,  255, 0,   240, 0,   0,   0,   0,   176, 199, 183, 199, 176, 179, 183, 179,
    3, 0, 80,  255, 112, 255, 144, 254, 80,  255, 112, 255, 16,  255, 80,  255, 80,  255, 144, 254, 80,  255, 80,  255, 16,  255, 0,   240, 0,   0,   0,   0,   176, 160, 176, 179, 183, 160, 183, 179,
    3, 0, 176, 0,   112, 255, 128, 255, 176, 0,   112, 255, 16,  255, 176, 0,   80,  255, 128, 255, 176, 0,   80,  255, 16,  255, 0,   16,  0,   0,   0,   0,   176, 199, 176, 179, 183, 199, 183, 179,
    3, 0, 176, 0,   112, 255, 144, 254, 176, 0,   80,  255, 144, 254, 176, 0,   112, 255, 16,  255, 176, 0,   80,  255, 16,  255, 0,   16,  0,   0,   0,   0,   176, 160, 183, 160, 176, 179, 183, 179,
    3, 0, 112, 255, 112, 255, 128, 255, 80,  255, 112, 255, 128, 255, 112, 255, 112, 255, 16,  255, 80,  255, 112, 255, 16,  255, 0,   0,   0,   16,  0,   0,   175, 199, 168, 199, 175, 178, 168, 178,
    3, 0, 112, 255, 112, 255, 144, 254, 112, 255, 112, 255, 16,  255, 80,  255, 112, 255, 144, 254, 80,  255, 112, 255, 16,  255, 0,   0,   0,   16,  0,   0,   175, 160, 175, 178, 168, 160, 168, 178,
    3, 0, 144, 0,   112, 255, 128, 255, 144, 0,   112, 255, 16,  255, 176, 0,   112, 255, 128, 255, 176, 0,   112, 255, 16,  255, 0,   0,   0,   16,  0,   0,   168, 199, 168, 178, 175, 199, 175, 178,
    3, 0, 144, 0,   112, 255, 144, 254, 176, 0,   112, 255, 144, 254, 144, 0,   112, 255, 16,  255, 176, 0,   112, 255, 16,  255, 0,   0,   0,   16,  0,   0,   168, 160, 175, 160, 168, 178, 175, 178,
    3, 0, 112, 255, 80,  255, 128, 255, 112, 255, 112, 255, 128, 255, 112, 255, 80,  255, 16,  255, 112, 255, 112, 255, 16,  255, 0,   16,  0,   0,   0,   0,   183, 199, 176, 199, 183, 179, 176, 179,
    3, 0, 112, 255, 80,  255, 144, 254, 112, 255, 80,  255, 16,  255, 112, 255, 112, 255, 144, 254, 112, 255, 112, 255, 16,  255, 0,   16,  0,   0,   0,   0,   183, 160, 183, 179, 176, 160, 176, 179,
    3, 0, 144, 0,   80,  255, 128, 255, 144, 0,   80,  255, 16,  255, 144, 0,   112, 255, 128, 255, 144, 0,   112, 255, 16,  255, 0,   240, 0,   0,   0,   0,   183, 199, 183, 179, 176, 199, 176, 179,
    3, 0, 144, 0,   80,  255, 144, 254, 144, 0,   112, 255, 144, 254, 144, 0,   80,  255, 16,  255, 144, 0,   112, 255, 16,  255, 0,   240, 0,   0,   0,   0,   183, 160, 176, 160, 183, 179, 176, 179,
    3, 0, 64,  0,   80,  255, 144, 254, 144, 0,   80,  255, 144, 254, 64,  0,   80,  255, 16,  255, 144, 0,   80,  255, 16,  255, 0,   0,   0,   16,  0,   0,   214, 200, 223, 200, 214, 219, 223, 219,
    3, 0, 192, 255, 80,  255, 144, 254, 192, 255, 80,  255, 16,  255, 112, 255, 80,  255, 144, 254, 112, 255, 80,  255, 16,  255, 0,   0,   0,   16,  0,   0,   194, 200, 194, 219, 184, 200, 184, 219,
    3, 0, 192, 255, 80,  255, 144, 254, 64,  0,   80,  255, 144, 254, 192, 255, 80,  255, 16,  255, 64,  0,   80,  255, 16,  255, 0,   0,   0,   16,  0,   0,   194, 200, 214, 200, 194, 219, 214, 219,
    3, 0, 144, 0,   80,  255, 128, 255, 144, 0,   80,  255, 224, 255, 64,  0,   80,  255, 128, 255, 64,  0,   80,  255, 224, 255, 0,   0,   0,   16,  0,   0,   223, 239, 223, 255, 214, 239, 214, 255,
    3, 0, 192, 255, 80,  255, 128, 255, 64,  0,   80,  255, 128, 255, 192, 255, 80,  255, 224, 255, 64,  0,   80,  255, 224, 255, 0,   0,   0,   16,  0,   0,   194, 239, 214, 239, 194, 255, 214, 255,
    3, 0, 112, 255, 80,  255, 128, 255, 192, 255, 80,  255, 128, 255, 112, 255, 80,  255, 224, 255, 192, 255, 80,  255, 224, 255, 0,   0,   0,   16,  0,   0,   184, 239, 194, 239, 184, 255, 194, 255,
    3, 0, 144, 0,   80,  255, 16,  255, 144, 0,   80,  255, 128, 255, 64,  0,   80,  255, 16,  255, 64,  0,   80,  255, 128, 255, 0,   0,   0,   16,  0,   0,   223, 219, 223, 239, 214, 219, 214, 239,
    3, 0, 112, 255, 80,  255, 16,  255, 192, 255, 80,  255, 16,  255, 112, 255, 80,  255, 128, 255, 192, 255, 80,  255, 128, 255, 0,   0,   0,   16,  0,   0,   184, 219, 194, 219, 184, 239, 194, 239,
    3, 0, 192, 255, 80,  255, 16,  255, 64,  0,   80,  255, 16,  255, 192, 255, 80,  255, 128, 255, 64,  0,   80,  255, 128, 255, 0,   0,   0,   16,  0,   0,   194, 219, 214, 219, 194, 239, 214, 239,
    3, 0, 64,  0,   96,  0,   128, 254, 64,  0,   192, 255, 128, 254, 176, 0,   16,  0,   128, 254, 176, 0,   192, 255, 128, 254, 0,   0,   0,   0,   0,   240, 217, 199, 217, 177, 231, 185, 231, 177,
    3, 0, 64,  0,   80,  255, 128, 254, 176, 0,   80,  255, 128, 254, 64,  0,   192, 255, 128, 254, 176, 0,   192, 255, 128, 254, 0,   0,   0,   0,   0,   240, 217, 160, 231, 160, 217, 176, 231, 176,
    3, 0, 192, 255, 96,  0,   128, 254, 80,  255, 16,  0,   128, 254, 192, 255, 192, 255, 128, 254, 80,  255, 192, 255, 128, 254, 0,   0,   0,   0,   0,   240, 198, 199, 184, 185, 198, 177, 184, 177,
    3, 0, 192, 255, 80,  255, 128, 254, 192, 255, 192, 255, 128, 254, 80,  255, 80,  255, 128, 254, 80,  255, 192, 255, 128, 254, 0,   0,   0,   0,   0,   240, 198, 160, 198, 176, 184, 160, 184, 176,
    3, 0, 192, 255, 96,  0,   128, 254, 192, 255, 192, 255, 128, 254, 64,  0,   96,  0,   128, 254, 64,  0,   192, 255, 128, 254, 0,   0,   0,   0,   0,   240, 199, 199, 199, 177, 216, 199, 216, 177,
    3, 0, 176, 0,   16,  0,   144, 254, 64,  0,   96,  0,   144, 254, 176, 0,   16,  0,   128, 254, 64,  0,   96,  0,   128, 254, 134, 9,   219, 12,  0,   0,   255, 173, 232, 173, 255, 168, 232, 168,
    3, 0, 80,  255, 16,  0,   144, 254, 80,  255, 16,  0,   128, 254, 192, 255, 96,  0,   144, 254, 192, 255, 96,  0,   128, 254, 122, 246, 219, 12,  0,   0,   255, 173, 255, 168, 232, 173, 232, 168,
    3, 0, 176, 0,   192, 255, 144, 254, 176, 0,   16,  0,   144, 254, 176, 0,   192, 255, 128, 254, 176, 0,   16,  0,   128, 254, 0,   16,  0,   0,   0,   0,   241, 181, 232, 181, 241, 176, 232, 176,
    3, 0, 80,  255, 192, 255, 144, 254, 80,  255, 192, 255, 128, 254, 80,  255, 16,  0,   144, 254, 80,  255, 16,  0,   128, 254, 0,   240, 0,   0,   0,   0,   241, 181, 241, 176, 232, 181, 232, 176,
    3, 0, 192, 255, 96,  0,   144, 254, 192, 255, 96,  0,   128, 254, 64,  0,   96,  0,   144, 254, 64,  0,   96,  0,   128, 254, 0,   0,   0,   16,  0,   0,   232, 165, 232, 160, 255, 165, 255, 160,
    3, 0, 176, 0,   80,  255, 144, 254, 176, 0,   192, 255, 144, 254, 176, 0,   80,  255, 128, 254, 176, 0,   192, 255, 128, 254, 0,   16,  0,   0,   0,   0,   255, 181, 241, 181, 255, 176, 241, 176,
    3, 0, 80,  255, 80,  255, 144, 254, 80,  255, 80,  255, 128, 254, 80,  255, 192, 255, 144, 254, 80,  255, 192, 255, 128, 254, 0,   240, 0,   0,   0,   0,   255, 181, 255, 176, 241, 181, 241, 176,
    3, 0, 112, 255, 64,  0,   224, 255, 80,  255, 64,  0,   224, 255, 112, 255, 64,  0,   208, 255, 80,  255, 64,  0,   208, 255, 0,   0,   0,   16,  0,   0,   87,  199, 83,  199, 87,  194, 83,  194,
    3, 0, 144, 0,   64,  0,   224, 255, 144, 0,   64,  0,   208, 255, 176, 0,   64,  0,   224, 255, 176, 0,   64,  0,   208, 255, 0,   0,   0,   16,  0,   0,   83,  199, 83,  194, 87,  199, 87,  194,
    3, 0, 80,  255, 192, 255, 128, 255, 112, 255, 192, 255, 128, 255, 80,  255, 64,  0,   208, 255, 112, 255, 64,  0,   208, 255, 0,   0,   72,  8,   80,  242, 103, 179, 103, 183, 83,  179, 83,  183,
    3, 0, 112, 255, 64,  0,   224, 255, 112, 255, 64,  0,   208, 255, 112, 255, 192, 255, 224, 255, 112, 255, 192, 255, 128, 255, 0,   16,  0,   0,   0,   0,   120, 199, 120, 194, 135, 199, 135, 184,
    3, 0, 176, 0,   192, 255, 128, 255, 176, 0,   64,  0,   208, 255, 144, 0,   192, 255, 128, 255, 144, 0,   64,  0,   208, 255, 0,   0,   72,  8,   80,  242, 103, 183, 83,  183, 103, 179, 83,  179,
    3, 0, 144, 0,   64,  0,   224, 255, 144, 0,   192, 255, 224, 255, 144, 0,   64,  0,   208, 255, 144, 0,   192, 255, 128, 255, 0,   240, 0,   0,   0,   0,   120, 199, 135, 199, 120, 194, 135, 184,
    3, 0, 80,  255, 80,  255, 128, 255, 112, 255, 80,  255, 128, 255, 80,  255, 192, 255, 128, 255, 112, 255, 192, 255, 128, 255, 0,   0,   0,   0,   0,   240, 119, 179, 119, 183, 104, 179, 104, 183,
    3, 0, 176, 0,   80,  255, 128, 255, 176, 0,   192, 255, 128, 255, 144, 0,   80,  255, 128, 255, 144, 0,   192, 255, 128, 255, 0,   0,   0,   0,   0,   240, 119, 183, 104, 183, 119, 179, 104, 179,
    3, 0, 80,  255, 64,  0,   224, 255, 80,  255, 192, 255, 224, 255, 80,  255, 64,  0,   208, 255, 80,  255, 192, 255, 128, 255, 0,   240, 0,   0,   0,   0,   88,  199, 103, 199, 88,  194, 103, 184,
    3, 0, 176, 0,   64,  0,   224, 255, 176, 0,   64,  0,   208, 255, 176, 0,   192, 255, 224, 255, 176, 0,   192, 255, 128, 255, 0,   16,  0,   0,   0,   0,   88,  199, 88,  194, 103, 199, 103, 184,
    3, 0, 112, 255, 80,  255, 224, 255, 112, 255, 192, 255, 224, 255, 112, 255, 80,  255, 128, 255, 112, 255, 192, 255, 128, 255, 0,   16,  0,   0,   0,   0,   151, 199, 136, 199, 151, 184, 136, 184,
    3, 0, 144, 0,   80,  255, 224, 255, 144, 0,   80,  255, 128, 255, 144, 0,   192, 255, 224, 255, 144, 0,   192, 255, 128, 255, 0,   240, 0,   0,   0,   0,   151, 199, 151, 184, 136, 199, 136, 184,
    3, 0, 80,  255, 192, 255, 224, 255, 80,  255, 80,  255, 224, 255, 80,  255, 192, 255, 128, 255, 80,  255, 80,  255, 128, 255, 0,   240, 0,   0,   0,   0,   104, 199, 119, 199, 104, 184, 119, 184,
    3, 0, 176, 0,   192, 255, 224, 255, 176, 0,   192, 255, 128, 255, 176, 0,   80,  255, 224, 255, 176, 0,   80,  255, 128, 255, 0,   16,  0,   0,   0,   0,   104, 199, 104, 184, 119, 199, 119, 184,
    3, 0, 176, 0,   192, 255, 224, 255, 64,  0,   192, 255, 224, 255, 176, 0,   80,  255, 224, 255, 64,  0,   80,  255, 224, 255, 0,   0,   0,   0,   0,   240, 175, 216, 160, 216, 175, 200, 160, 200,
    3, 0, 192, 255, 192, 255, 224, 255, 192, 255, 80,  255, 224, 255, 64,  0,   192, 255, 224, 255, 64,  0,   80,  255, 224, 255, 0,   0,   0,   0,   0,   240, 142, 216, 142, 200, 160, 216, 160, 200,
    3, 0, 80,  255, 192, 255, 224, 255, 80,  255, 80,  255, 224, 255, 192, 255, 192, 255, 224, 255, 192, 255, 80,  255, 224, 255, 0,   0,   0,   0,   0,   240, 128, 216, 128, 200, 142, 216, 142, 200,
    3, 0, 176, 0,   64,  0,   224, 255, 64,  0,   64,  0,   224, 255, 176, 0,   192, 255, 224, 255, 64,  0,   192, 255, 224, 255, 0,   0,   0,   0,   0,   240, 175, 231, 160, 231, 175, 216, 160, 216,
    3, 0, 80,  255, 64,  0,   224, 255, 80,  255, 192, 255, 224, 255, 192, 255, 64,  0,   224, 255, 192, 255, 192, 255, 224, 255, 0,   0,   0,   0,   0,   240, 128, 231, 128, 216, 142, 231, 142, 216,
    3, 0, 176, 0,   80,  255, 0,   0,   176, 0,   192, 255, 0,   0,   176, 0,   80,  255, 224, 255, 176, 0,   192, 255, 224, 255, 0,   16,  0,   0,   0,   0,   181, 200, 181, 216, 176, 200, 176, 216,
    3, 0, 80,  255, 80,  255, 0,   0,   80,  255, 80,  255, 224, 255, 80,  255, 192, 255, 0,   0,   80,  255, 192, 255, 224, 255, 0,   240, 0,   0,   0,   0,   181, 200, 176, 200, 181, 215, 176, 215,
    3, 0, 192, 255, 64,  0,   224, 255, 192, 255, 192, 255, 224, 255, 64,  0,   64,  0,   224, 255, 64,  0,   192, 255, 224, 255, 0,   0,   0,   0,   0,   240, 142, 231, 142, 216, 160, 231, 160, 216,
    3, 0, 176, 0,   176, 0,   224, 255, 64,  0,   176, 0,   224, 255, 176, 0,   64,  0,   224, 255, 64,  0,   64,  0,   224, 255, 0,   0,   0,   0,   0,   240, 175, 247, 160, 247, 175, 231, 160, 231,
    3, 0, 80,  255, 176, 0,   224, 255, 80,  255, 64,  0,   224, 255, 192, 255, 176, 0,   224, 255, 192, 255, 64,  0,   224, 255, 0,   0,   0,   0,   0,   240, 128, 247, 128, 231, 142, 247, 142, 231,
    3, 0, 176, 0,   192, 255, 0,   0,   176, 0,   64,  0,   0,   0,   176, 0,   192, 255, 224, 255, 176, 0,   64,  0,   224, 255, 0,   16,  0,   0,   0,   0,   181, 216, 181, 231, 176, 216, 176, 231,
    3, 0, 80,  255, 192, 255, 0,   0,   80,  255, 192, 255, 224, 255, 80,  255, 64,  0,   0,   0,   80,  255, 64,  0,   224, 255, 0,   240, 0,   0,   0,   0,   181, 215, 176, 215, 181, 230, 176, 230,
    3, 0, 192, 255, 176, 0,   224, 255, 192, 255, 64,  0,   224, 255, 64,  0,   176, 0,   224, 255, 64,  0,   64,  0,   224, 255, 0,   0,   0,   0,   0,   240, 142, 247, 142, 231, 160, 247, 160, 231,
    3, 0, 176, 0,   176, 0,   0,   0,   176, 0,   176, 0,   224, 255, 176, 0,   64,  0,   0,   0,   176, 0,   64,  0,   224, 255, 0,   16,  0,   0,   0,   0,   181, 247, 176, 247, 181, 231, 176, 231,
    3, 0, 80,  255, 176, 0,   0,   0,   80,  255, 64,  0,   0,   0,   80,  255, 176, 0,   224, 255, 80,  255, 64,  0,   224, 255, 0,   240, 0,   0,   0,   0,   181, 247, 181, 230, 176, 247, 176, 230,
    3, 0, 64,  0,   176, 0,   0,   0,   64,  0,   176, 0,   224, 255, 176, 0,   176, 0,   0,   0,   176, 0,   176, 0,   224, 255, 0,   0,   0,   16,  0,   0,   160, 253, 160, 248, 175, 253, 175, 248,
    3, 0, 192, 255, 176, 0,   0,   0,   80,  255, 176, 0,   0,   0,   192, 255, 176, 0,   224, 255, 80,  255, 176, 0,   224, 255, 0,   0,   0,   16,  0,   0,   142, 253, 128, 253, 142, 248, 128, 248,
    3, 0, 192, 255, 176, 0,   0,   0,   192, 255, 176, 0,   224, 255, 64,  0,   176, 0,   0,   0,   64,  0,   176, 0,   224, 255, 0,   0,   0,   16,  0,   0,   142, 253, 142, 248, 160, 253, 160, 248};

u8 g_AreaDefTarget0[2200] = {
    2, 0, 160, 255, 224, 0,   16,  255, 160, 255, 208, 0,   240, 254, 96,  0,   224, 0,   16,  255, 96,  0,   208, 0,   240, 254, 0,   0,   207, 10,  52,  244, 63,  80,  63,  87,  31,  80,  31,  87,
    2, 0, 160, 255, 64,  0,   240, 254, 96,  0,   64,  0,   240, 254, 160, 255, 208, 0,   240, 254, 96,  0,   208, 0,   240, 254, 0,   0,   0,   0,   0,   240, 62,  109, 32,  109, 62,  88,  32,  88,
    2, 0, 224, 254, 224, 0,   16,  255, 0,   255, 208, 0,   240, 254, 160, 255, 224, 0,   16,  255, 160, 255, 208, 0,   240, 254, 0,   0,   207, 10,  52,  244, 94,  80,  87,  87,  63,  80,  63,  87,
    2, 0, 32,  1,   224, 0,   16,  255, 96,  0,   224, 0,   16,  255, 0,   1,   208, 0,   240, 254, 96,  0,   208, 0,   240, 254, 0,   0,   207, 10,  52,  244, 1,   80,  31,  80,  8,   87,  31,  87,
    2, 0, 224, 254, 224, 0,   16,  255, 224, 254, 64,  0,   16,  255, 0,   255, 208, 0,   240, 254, 0,   255, 64,  0,   240, 254, 244, 245, 0,   0,   140, 243, 95,  80,  95,  107, 88,  87,  88,  107,
    2, 0, 32,  1,   224, 0,   16,  255, 0,   1,   208, 0,   240, 254, 32,  1,   64,  0,   16,  255, 0,   1,   64,  0,   240, 254, 12,  10,  0,   0,   140, 243, 0,   80,  7,   87,  0,   109, 7,   109,
    2, 0, 160, 255, 208, 0,   240, 254, 0,   255, 208, 0,   240, 254, 160, 255, 64,  0,   240, 254, 0,   255, 64,  0,   240, 254, 0,   0,   0,   0,   0,   240, 62,  88,  87,  88,  62,  109, 87,  109,
    2, 0, 96,  0,   208, 0,   240, 254, 96,  0,   64,  0,   240, 254, 0,   1,   208, 0,   240, 254, 0,   1,   64,  0,   240, 254, 0,   0,   0,   0,   0,   240, 32,  88,  32,  109, 8,   88,  8,   109,
    2, 0, 224, 254, 64,  0,   16,  255, 224, 254, 192, 255, 16,  255, 0,   255, 64,  0,   240, 254, 0,   255, 192, 255, 240, 254, 244, 245, 0,   0,   140, 243, 95,  107, 95,  127, 88,  107, 88,  127,
    2, 0, 32,  1,   64,  0,   16,  255, 0,   1,   64,  0,   240, 254, 32,  1,   192, 255, 16,  255, 0,   1,   192, 255, 240, 254, 12,  10,  0,   0,   140, 243, 0,   109, 7,   109, 0,   128, 7,   128,
    2, 0, 160, 255, 64,  0,   240, 254, 160, 255, 192, 255, 240, 254, 96,  0,   64,  0,   240, 254, 96,  0,   192, 255, 240, 254, 0,   0,   0,   0,   0,   240, 62,  109, 62,  126, 32,  109, 32,  126,
    2, 0, 160, 255, 48,  255, 16,  255, 96,  0,   48,  255, 16,  255, 160, 255, 80,  255, 240, 254, 96,  0,   80,  255, 240, 254, 0,   0,   49,  245, 52,  244, 62,  151, 31,  151, 62,  144, 31,  144,
    2, 0, 224, 254, 48,  255, 16,  255, 160, 255, 48,  255, 16,  255, 0,   255, 80,  255, 240, 254, 160, 255, 80,  255, 240, 254, 0,   0,   49,  245, 52,  244, 95,  151, 62,  151, 88,  144, 62,  144,
    2, 0, 32,  1,   48,  255, 16,  255, 0,   1,   80,  255, 240, 254, 96,  0,   48,  255, 16,  255, 96,  0,   80,  255, 240, 254, 0,   0,   49,  245, 52,  244, 0,   151, 7,   144, 31,  151, 31,  144,
    2, 0, 224, 254, 48,  255, 16,  255, 0,   255, 80,  255, 240, 254, 224, 254, 192, 255, 16,  255, 0,   255, 192, 255, 240, 254, 244, 245, 0,   0,   140, 243, 95,  151, 88,  143, 95,  127, 88,  127,
    2, 0, 32,  1,   48,  255, 16,  255, 32,  1,   192, 255, 16,  255, 0,   1,   80,  255, 240, 254, 0,   1,   192, 255, 240, 254, 12,  10,  0,   0,   140, 243, 0,   150, 0,   128, 7,   143, 7,   128,
    2, 0, 0,   255, 64,  0,   240, 254, 0,   255, 192, 255, 240, 254, 160, 255, 64,  0,   240, 254, 160, 255, 192, 255, 240, 254, 0,   0,   0,   0,   0,   240, 87,  109, 87,  126, 62,  109, 62,  126,
    2, 0, 0,   1,   64,  0,   240, 254, 96,  0,   64,  0,   240, 254, 0,   1,   192, 255, 240, 254, 96,  0,   192, 255, 240, 254, 0,   0,   0,   0,   0,   240, 8,   109, 32,  109, 8,   126, 32,  126,
    2, 0, 0,   255, 192, 255, 240, 254, 0,   255, 80,  255, 240, 254, 160, 255, 192, 255, 240, 254, 160, 255, 80,  255, 240, 254, 0,   0,   0,   0,   0,   240, 87,  126, 87,  143, 62,  126, 62,  143,
    2, 0, 160, 255, 192, 255, 240, 254, 160, 255, 80,  255, 240, 254, 96,  0,   192, 255, 240, 254, 96,  0,   80,  255, 240, 254, 0,   0,   0,   0,   0,   240, 62,  126, 62,  143, 32,  126, 32,  143,
    2, 0, 0,   1,   192, 255, 240, 254, 96,  0,   192, 255, 240, 254, 0,   1,   80,  255, 240, 254, 96,  0,   80,  255, 240, 254, 0,   0,   0,   0,   0,   240, 8,   126, 32,  126, 8,   143, 32,  143,
    2, 0, 64,  0,   144, 255, 112, 255, 64,  0,   32,  0,   112, 255, 64,  0,   144, 255, 32,  255, 64,  0,   32,  0,   32,  255, 0,   16,  0,   0,   0,   0,   142, 113, 119, 113, 142, 97,  119, 97,
    2, 0, 64,  0,   32,  0,   112, 255, 64,  0,   176, 0,   112, 255, 64,  0,   32,  0,   32,  255, 64,  0,   176, 0,   32,  255, 0,   16,  0,   0,   0,   0,   119, 113, 96,  113, 119, 97,  96,  97,
    2, 0, 192, 255, 144, 255, 112, 255, 64,  0,   144, 255, 112, 255, 192, 255, 144, 255, 32,  255, 64,  0,   144, 255, 32,  255, 0,   0,   0,   240, 0,   0,   167, 114, 144, 114, 167, 96,  144, 96,
    2, 0, 64,  0,   144, 255, 0,   0,   64,  0,   144, 255, 112, 255, 192, 255, 144, 255, 0,   0,   192, 255, 144, 255, 112, 255, 0,   0,   0,   240, 0,   0,   144, 143, 144, 114, 167, 143, 167, 114,
    2, 0, 64,  0,   144, 255, 0,   0,   64,  0,   32,  0,   0,   0,   64,  0,   144, 255, 112, 255, 64,  0,   32,  0,   112, 255, 0,   16,  0,   0,   0,   0,   142, 142, 119, 142, 142, 113, 119, 113,
    2, 0, 64,  0,   32,  0,   0,   0,   64,  0,   176, 0,   144, 255, 64,  0,   32,  0,   112, 255, 64,  0,   176, 0,   112, 255, 0,   16,  0,   0,   0,   0,   119, 142, 96,  119, 119, 113, 96,  113,
    2, 0, 192, 0,   0,   0,   144, 255, 192, 0,   112, 0,   144, 255, 192, 0,   0,   0,   112, 255, 192, 0,   112, 0,   112, 255, 0,   16,  0,   0,   0,   0,   213, 133, 196, 133, 213, 128, 196, 128,
    2, 0, 96,  0,   112, 0,   112, 255, 96,  0,   0,   0,   112, 255, 192, 0,   112, 0,   112, 255, 192, 0,   0,   0,   112, 255, 0,   0,   0,   0,   0,   240, 196, 112, 212, 112, 196, 127, 212, 127,
    2, 0, 160, 255, 112, 0,   112, 255, 64,  255, 112, 0,   112, 255, 160, 255, 0,   0,   112, 255, 64,  255, 0,   0,   112, 255, 0,   0,   0,   0,   0,   240, 196, 112, 196, 127, 213, 112, 213, 127,
    2, 0, 192, 0,   0,   0,   144, 255, 192, 0,   0,   0,   112, 255, 192, 0,   176, 255, 144, 255, 192, 0,   176, 255, 112, 255, 0,   16,  0,   0,   0,   0,   213, 133, 213, 128, 225, 133, 225, 128,
    2, 0, 192, 0,   176, 255, 144, 255, 192, 0,   176, 255, 112, 255, 96,  0,   176, 255, 144, 255, 96,  0,   176, 255, 112, 255, 0,   0,   0,   240, 0,   0,   231, 127, 226, 127, 231, 112, 226, 112,
    2, 0, 192, 0,   0,   0,   112, 255, 96,  0,   0,   0,   112, 255, 192, 0,   176, 255, 112, 255, 96,  0,   176, 255, 112, 255, 0,   0,   0,   0,   0,   240, 212, 127, 212, 112, 225, 127, 225, 112,
    2, 0, 64,  255, 176, 255, 144, 255, 160, 255, 176, 255, 144, 255, 64,  255, 176, 255, 112, 255, 160, 255, 176, 255, 112, 255, 0,   0,   0,   240, 0,   0,   231, 112, 231, 127, 226, 112, 226, 127,
    2, 0, 64,  255, 0,   0,   112, 255, 64,  255, 176, 255, 112, 255, 160, 255, 0,   0,   112, 255, 160, 255, 176, 255, 112, 255, 0,   0,   0,   0,   0,   240, 213, 127, 225, 127, 213, 112, 225, 112,
    2, 0, 192, 0,   0,   0,   112, 255, 160, 0,   0,   0,   32,  255, 192, 0,   192, 255, 112, 255, 160, 0,   192, 255, 32,  255, 175, 14,  0,   0,   165, 249, 0,   79,  0,   64,  11,  79,  11,  64,
    2, 0, 192, 0,   192, 255, 112, 255, 160, 0,   192, 255, 32,  255, 128, 0,   192, 255, 112, 255, 128, 0,   192, 255, 32,  255, 0,   0,   0,   240, 0,   0,   14,  79,  21,  64,  27,  79,  27,  64,
    2, 0, 64,  255, 192, 255, 112, 255, 128, 255, 192, 255, 112, 255, 96,  255, 192, 255, 32,  255, 128, 255, 192, 255, 32,  255, 0,   0,   0,   240, 0,   0,   14,  79,  27,  79,  21,  64,  27,  64,
    2, 0, 192, 0,   112, 0,   112, 255, 160, 0,   112, 0,   32,  255, 192, 0,   64,  0,   112, 255, 160, 0,   64,  0,   32,  255, 173, 14,  227, 255, 161, 249, 0,   79,  0,   64,  11,  79,  11,  64,
    2, 0, 192, 0,   64,  0,   112, 255, 160, 0,   64,  0,   32,  255, 128, 0,   64,  0,   112, 255, 128, 0,   64,  0,   32,  255, 0,   0,   0,   240, 0,   0,   14,  79,  21,  64,  27,  79,  27,  64,
    2, 0, 224, 255, 80,  255, 224, 255, 32,  0,   80,  255, 224, 255, 224, 255, 32,  255, 112, 255, 32,  0,   32,  255, 112, 255, 0,   0,   244, 241, 170, 7,   255, 96,  255, 107, 234, 96,  234, 107,
    2, 0, 32,  0,   144, 255, 0,   0,   32,  0,   144, 255, 112, 255, 32,  0,   80,  255, 224, 255, 32,  0,   32,  255, 112, 255, 0,   16,  0,   0,   0,   0,   168, 142, 168, 114, 181, 136, 194, 114,
    2, 0, 224, 255, 32,  255, 112, 255, 32,  0,   32,  255, 112, 255, 224, 255, 32,  255, 32,  255, 32,  0,   32,  255, 32,  255, 0,   0,   0,   240, 0,   0,   233, 96,  233, 107, 216, 96,  216, 107,
    2, 0, 32,  0,   144, 255, 112, 255, 32,  0,   144, 255, 32,  255, 32,  0,   32,  255, 112, 255, 32,  0,   32,  255, 32,  255, 0,   16,  0,   0,   0,   0,   168, 114, 168, 97,  194, 114, 194, 97,
    2, 0, 224, 255, 144, 255, 32,  255, 224, 255, 32,  255, 32,  255, 32,  0,   144, 255, 32,  255, 32,  0,   32,  255, 32,  255, 0,   0,   0,   0,   0,   240, 196, 96,  215, 96,  196, 107, 215, 107,
    2, 0, 0,   255, 208, 0,   144, 254, 0,   255, 208, 0,   240, 254, 160, 255, 208, 0,   144, 254, 160, 255, 208, 0,   240, 254, 0,   0,   0,   240, 0,   0,   175, 80,  175, 95,  151, 80,  151, 95,
    2, 0, 160, 255, 208, 0,   144, 254, 160, 255, 208, 0,   240, 254, 96,  0,   208, 0,   144, 254, 96,  0,   208, 0,   240, 254, 0,   0,   0,   240, 239, 255, 151, 80,  151, 95,  120, 80,  120, 95,
    2, 0, 0,   1,   208, 0,   144, 254, 96,  0,   208, 0,   144, 254, 0,   1,   208, 0,   240, 254, 96,  0,   208, 0,   240, 254, 10,  0,   0,   240, 0,   0,   96,  80,  120, 80,  96,  95,  120, 95,
    2, 0, 192, 255, 48,  255, 224, 255, 192, 255, 112, 255, 224, 255, 192, 255, 48,  255, 112, 255, 192, 255, 112, 255, 112, 255, 0,   16,  0,   0,   0,   0,   255, 151, 244, 151, 255, 129, 244, 129,
    2, 0, 64,  0,   48,  255, 224, 255, 64,  0,   112, 255, 224, 255, 64,  0,   48,  255, 112, 255, 64,  0,   112, 255, 112, 255, 0,   16,  0,   0,   0,   0,   243, 151, 232, 151, 243, 129, 232, 129,
    2, 0, 224, 255, 32,  255, 0,   0,   32,  0,   32,  255, 0,   0,   224, 255, 80,  255, 224, 255, 32,  0,   80,  255, 224, 255, 0,   0,   86,  249, 116, 241, 231, 95,  216, 95,  231, 80,  216, 80,
    2, 0, 0,   255, 64,  0,   240, 254, 0,   255, 208, 0,   240, 254, 0,   255, 64,  0,   144, 254, 0,   255, 208, 0,   144, 254, 0,   16,  0,   0,   0,   0,   197, 95,  176, 95,  197, 80,  176, 80,
    2, 0, 0,   255, 192, 255, 240, 254, 0,   255, 64,  0,   240, 254, 0,   255, 192, 255, 144, 254, 0,   255, 64,  0,   144, 254, 0,   16,  0,   0,   0,   0,   215, 95,  197, 95,  215, 80,  197, 80,
    2, 0, 192, 255, 112, 255, 16,  255, 192, 255, 48,  255, 16,  255, 192, 255, 112, 255, 112, 255, 192, 255, 48,  255, 112, 255, 0,   16,  0,   0,   0,   0,   244, 108, 255, 108, 244, 129, 255, 129,
    2, 0, 64,  0,   112, 255, 16,  255, 64,  0,   48,  255, 16,  255, 64,  0,   112, 255, 112, 255, 64,  0,   48,  255, 112, 255, 0,   16,  0,   0,   0,   0,   232, 108, 243, 108, 232, 129, 243, 129};

u8 g_AreaDefTarget1[720] = {
    2, 0, 192, 0,   144, 255, 0,   0,   192, 0,   144, 255, 224, 255, 160, 0,   48,  255, 0,   0,   160, 0,   48,  255, 224, 255, 247, 14,  86,  250, 0,   0,   96,  149, 96,  144, 119, 149, 119, 144,
    2, 0, 160, 0,   48,  255, 0,   0,   160, 0,   48,  255, 224, 255, 96,  0,   80,  255, 0,   0,   96,  0,   80,  255, 224, 255, 142, 249, 91,  241, 0,   0,   120, 149, 120, 144, 135, 149, 135, 144,
    2, 0, 96,  255, 48,  255, 0,   0,   160, 255, 80,  255, 0,   0,   96,  255, 48,  255, 224, 255, 160, 255, 80,  255, 224, 255, 114, 6,   91,  241, 0,   0,   135, 53,  120, 53,  135, 48,  120, 48,
    2, 0, 192, 0,   0,   0,   0,   0,   192, 0,   112, 0,   0,   0,   192, 0,   0,   0,   224, 255, 192, 0,   112, 0,   224, 255, 0,   16,  0,   0,   0,   0,   119, 173, 96,  173, 119, 168, 96,  168,
    2, 0, 128, 0,   112, 0,   224, 255, 128, 0,   0,   0,   224, 255, 192, 0,   112, 0,   224, 255, 192, 0,   0,   0,   224, 255, 0,   0,   0,   0,   0,   240, 96,  152, 120, 152, 96,  167, 120, 167,
    2, 0, 128, 255, 112, 0,   224, 255, 64,  255, 112, 0,   224, 255, 128, 255, 0,   0,   224, 255, 64,  255, 0,   0,   224, 255, 0,   0,   0,   0,   0,   240, 96,  71,  96,  56,  118, 71,  118, 56,
    2, 0, 192, 0,   0,   0,   0,   0,   192, 0,   0,   0,   224, 255, 192, 0,   144, 255, 0,   0,   192, 0,   144, 255, 224, 255, 0,   16,  0,   0,   0,   0,   119, 173, 119, 168, 143, 173, 143, 168,
    2, 0, 96,  0,   80,  255, 224, 255, 160, 0,   48,  255, 224, 255, 128, 0,   144, 255, 224, 255, 192, 0,   144, 255, 224, 255, 0,   0,   0,   0,   0,   240, 159, 144, 165, 156, 144, 151, 144, 167,
    2, 0, 192, 0,   0,   0,   224, 255, 128, 0,   0,   0,   224, 255, 192, 0,   144, 255, 224, 255, 128, 0,   144, 255, 224, 255, 0,   0,   0,   0,   0,   240, 120, 167, 120, 152, 143, 167, 143, 152,
    2, 0, 160, 255, 80,  255, 224, 255, 128, 255, 144, 255, 224, 255, 96,  255, 48,  255, 224, 255, 64,  255, 144, 255, 224, 255, 0,   0,   0,   0,   0,   240, 159, 79,  144, 72,  165, 66,  144, 56,
    2, 0, 64,  255, 0,   0,   224, 255, 64,  255, 144, 255, 224, 255, 128, 255, 0,   0,   224, 255, 128, 255, 144, 255, 224, 255, 0,   0,   0,   0,   0,   240, 118, 56,  143, 56,  118, 71,  143, 71,
    2, 0, 160, 255, 80,  255, 0,   0,   128, 255, 144, 255, 0,   0,   160, 255, 80,  255, 224, 255, 128, 255, 144, 255, 224, 255, 234, 13,  231, 7,   0,   0,   119, 53,  96,  53,  119, 48,  96,  48,
    2, 0, 128, 255, 112, 0,   0,   0,   128, 255, 112, 0,   224, 255, 128, 255, 0,   0,   0,   0,   128, 255, 0,   0,   224, 255, 0,   16,  0,   0,   0,   0,   96,  77,  96,  77,  120, 75,  120, 72,
    2, 0, 128, 255, 144, 255, 0,   0,   128, 255, 0,   0,   0,   0,   128, 255, 144, 255, 224, 255, 128, 255, 0,   0,   224, 255, 0,   16,  0,   0,   0,   0,   143, 77,  120, 77,  143, 72,  120, 72,
    2, 0, 192, 0,   112, 0,   224, 255, 160, 0,   112, 0,   176, 255, 192, 0,   0,   0,   224, 255, 160, 0,   0,   0,   176, 255, 154, 13,  0,   0,   147, 247, 168, 156, 168, 144, 191, 156, 191, 144,
    2, 0, 192, 0,   0,   0,   224, 255, 160, 0,   0,   0,   176, 255, 128, 0,   0,   0,   224, 255, 128, 0,   0,   0,   176, 255, 0,   0,   0,   240, 0,   0,   192, 156, 198, 144, 203, 156, 203, 144,
    2, 0, 192, 0,   0,   0,   224, 255, 160, 0,   0,   0,   176, 255, 192, 0,   144, 255, 224, 255, 160, 0,   144, 255, 176, 255, 154, 13,  0,   0,   147, 247, 32,  79,  32,  64,  63,  79,  63,  64,
    2, 0, 64,  255, 0,   0,   224, 255, 96,  255, 0,   0,   176, 255, 64,  255, 144, 255, 224, 255, 96,  255, 144, 255, 176, 255, 102, 242, 0,   0,   147, 247, 32,  79,  32,  64,  63,  79,  63,  64};

AreaDefRow g_AreaDefRows[3] = {{{55, 1, 1, 8}, g_AreaDefTarget0}, {{18, 1, 1, 16}, g_AreaDefTarget1}, {{70, 0, 1, 8}, g_AreaDefTarget2}};

u8 g_AreaRoutePoints[56] = {0,   0,   96, 0, 240, 254, 160, 255, 240, 255, 240, 254, 96,  0,   240, 255, 240, 254, 0,   0,   192, 255, 240, 254, 160, 255, 96, 0,
                            240, 254, 96, 0, 96,  0,   240, 254, 0,   0,   192, 255, 224, 255, 176, 255, 96,  0,   224, 255, 80,  0,   96,  0,   224, 255, 0,  0};

Callback g_AreaSteps[16] = {func_801F3CE0,
                            func_801F3D54,
                            func_801F3DD4,
                            Area_AnswerStartScript,
                            Area_AnswerStartScript_801F3EB4,
                            Area_MyriaWorkersSetSceneMode2,
                            Area_EndCutscene,
                            func_801F3F58,
                            func_801F4080,
                            Area_MyriaWorkersSkipScriptUnlessFlag75,
                            func_801F4140,
                            func_801F42C4,
                            Area_MyriaStationWorkersSkipByCellType,
                            Area_ActorPlaceAtFocus,
                            Area_SetSceneMode1,
                            Area_MyriaWorkersSetSceneMode16};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaDefRows,
                       g_AreaRoutePoints,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[11],
                       &g_AreaScripts14[41],
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       9,
                       5,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       &g_AreaSteps[5],
                       Area_MyriaWorkersInit};

u8 D_801F68B4[4] = {42, 52, 7, 71};
