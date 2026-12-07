/* area167: code that recurs in other area overlays. */
#include "area167_13.h"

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

    if (SYS_TestFlag(g_SceneEventFlags, 143)) {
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
        g_ScriptVars[3]        = 0x40;
        g_SceneEventState.mode = 0x20;
        g_SceneEventState.step = 0x15;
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
        g_ScriptVars[3]        = 0x40;
        g_SceneEventState.mode = 0x20;
        g_SceneEventState.step = 0x14;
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
        g_ScriptVars[3]        = 0x40;
        g_SceneEventState.mode = 0x20;
        g_SceneEventState.step = 0x14;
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
        if (SYS_TestFlag(g_SceneEventFlags, 76)) {
            SYS_ClearFlag(g_SceneEventFlags, 76);
            g_ScriptState->script_index = 5;
            g_ScriptState->cursor       = 0xFFFE;
            return;
        }
        if (!SYS_TestFlag(g_SceneEventFlags, 75)) {
            COORD_INT(SELF(Actor)->pos.z) = -0x240;
            SELF(Actor)->header.flags |= ACTOR_FLAG_HIDDEN;
            return;
        }
    }
    if (g_GameCellType == 1) {
        if (SYS_TestFlag(g_SceneEventFlags, 76)) {
            SYS_ClearFlag(g_SceneEventFlags, 76);
            g_ScriptState->script_index = 4;
            g_ScriptState->cursor       = 0xFFFE;
            return;
        }
        if (SYS_TestFlag(g_SceneEventFlags, 75)) {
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
        SYS_ToggleFlag(g_SceneEventFlags, 75);
    } else {
        g_ScriptState->cursor += 8;
    }
}

/* func_801F40F4 */
MATCH static void Area_MyriaWorkersSkipScriptUnlessFlag75(void) {
    if (SYS_TestFlag(g_SceneEventFlags, 75) == 0) {
        g_ScriptState->cursor += 3;
    }
}

MATCH void func_801F4140(void) {
    if (g_GameCellType == 2) {
        if (SYS_TestFlag(g_SceneEventFlags, 74)) {
            SYS_ClearFlag(g_SceneEventFlags, 74);
            g_ScriptState->cursor = 0xFFFE;
            if (g_GameLastCellType == 0) {
                g_ScriptState->script_index = 7;
                return;
            }
            g_ScriptState->script_index = 8;
            return;
        }
        if (SYS_TestFlag(g_SceneEventFlags, 72) == 0) {
            if (SYS_TestFlag(g_SceneEventFlags, 73) == 0) {
                COORD_INT(SELF(Actor)->pos.z) = 2496;
            } else {
                COORD_INT(SELF(Actor)->pos.z) = -0x240;
            }
            SELF(Actor)->header.flags |= ACTOR_FLAG_HIDDEN;
            return;
        }
    }

    if (g_GameCellType == 1) {
        if (SYS_TestFlag(g_SceneEventFlags, 74)) {
            SYS_ClearFlag(g_SceneEventFlags, 74);
            g_ScriptState->script_index = 7;
            g_ScriptState->cursor       = 0xFFFE;
            return;
        }
        if (SYS_TestFlag(g_SceneEventFlags, 73) == 0) {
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
            SYS_SetFlag(g_SceneEventFlags, 72);
            SYS_ClearFlag(g_SceneEventFlags, 73);
        } else if (g_GameCellType == 2) {
            SYS_ClearFlag(g_SceneEventFlags, 72);
            SYS_SetFlag(g_SceneEventFlags, 73);
        } else if (g_GameCellType == 3) {
            SYS_ClearFlag(g_SceneEventFlags, 72);
            SYS_ClearFlag(g_SceneEventFlags, 73);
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

    switch (g_SceneEventState.step) {
        case 0:
            Scene_SetupParty(0);
            g_SceneEventState.step = 1;
            break;
        case 1:
            if (g_ScriptVars[3] == 0x18) {
                mode                   = &g_SceneEventState.mode;
                *mode                  = 0;
                g_SceneEventState.step = 0;
                /* FAKE: retail reaches g_SceneEventFlags as the mode byte plus 0x63D. */
                SYS_SetFlag(mode + 0x63D, 0x46);
                Game_RequestAreaChange(AREA_ID_CAER_XHAN_LIFT_RIDE, TO_COORD(8), TO_COORD(12), AREA_ENTRY_MAP_LOADING | FACING_UP);
            }
            break;
        case 5:
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
            g_SceneEventState.step = 6;
            D_801448EE             = 0xA;
            break;
        case 6:
            if (--LOHU(D_801448EE) == 0) {
                Game_ClearScriptActive();
                g_SceneEventState.mode = 0;
                g_SceneEventState.step = 0;
            }
            break;
        case 10:
            if (g_ScriptVars[3] == 0x64) {
                Scene_SetupParty(5);
                g_SceneEventState.step = 0xB;
            }
            break;
        case 11:
            if (g_ScriptVars[3] == 0x74) {
                if (g_GameCellType == 2) {
                    Game_RequestAreaChange(AREA_ID_MYRIA_STATION_WORKERS, TO_COORD(19), TO_COORD(154), AREA_ENTRY_MAP_LOADING | FACING_LEFT);
                } else {
                    Game_RequestAreaChange(AREA_ID_MYRIA_STATION_WORKERS, TO_COORD(10), TO_COORD(30), AREA_ENTRY_MAP_LOADING | FACING_DOWN_LEFT);
                }
                SYS_ToggleFlag(g_SceneEventFlags, 0x4B);
                SYS_SetFlag(g_SceneEventFlags, 0x4C);
                g_SceneEventState.step = 0xC;
            }
            break;
        case 12:
            if (g_ScriptVars[3] == 0) {
                if (g_GameCellType == 0) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
                }
                g_ScriptVars[2]        = 0;
                g_SceneEventState.mode = 0;
                g_SceneEventState.step = 0;
            }
            break;
        case 20:
            if (g_ScriptVars[3] == 0x44) {
                Scene_SetupParty(2);
                g_SceneEventState.step = 0x18;
            }
            break;
        case 21:
            Scene_SetupParty(8);
            g_SceneEventState.step = 0x18;
            break;
        case 24:
            flag = &g_ScriptVars[3];
            if (*flag == 0x54) {
                if (g_ScriptVars[2] == 0) {
                    *flag = 0;
                    Game_ClearScriptActive();
                    Game_RequestAreaChange(AREA_ID_MYRIA_STATION_WORKERS, TO_COORD(26) + COORD_HALF, TO_COORD(86), FACING_DOWN);
                    SYS_ClearFlag(g_SceneEventFlags, 0x48);
                    SYS_ClearFlag(g_SceneEventFlags, 0x49);
                } else if (g_ScriptVars[2] == 1) {
                    Game_RequestAreaChange(AREA_ID_MYRIA_STATION_WORKERS, TO_COORD(32), TO_COORD(15), AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
                    SYS_SetFlag(g_SceneEventFlags, 0x48);
                    SYS_ClearFlag(g_SceneEventFlags, 0x49);
                } else if (g_ScriptVars[2] == 2) {
                    Game_RequestAreaChange(AREA_ID_MYRIA_STATION_WORKERS, TO_COORD(41), TO_COORD(139), AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
                    SYS_ClearFlag(g_SceneEventFlags, 0x48);
                    SYS_SetFlag(g_SceneEventFlags, 0x49);
                }
                if (g_GameCellType == 0) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
                }
                SYS_SetFlag(g_SceneEventFlags, 0x4A);
                g_SceneEventState.step = 0xC;
            }
            break;
        case 30:
            g_SceneEventState.step = 0x1F;
            break;
        case 31:
            if (!WINDOW_EFFECT_BUSY()) {
                g_AreaSceneMode        = 0x20;
                D_801448EE             = 0x1E;
                g_SceneEventState.step = 0x20;
            }
            break;
        case 32:
            countdown = &D_801448EE;
            if (--*countdown == 0) {
                Game_ClearScriptActive();
                /* FAKE: retail reaches g_SceneEventFlags as the countdown halfword plus 0x31D. */
                SYS_SetFlag(countdown + 0x31D, 0x90);
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_MAIN_HALL, TO_COORD(21), TO_COORD(4), FACING_LEFT);
                g_AreaWalkFlags |= AREA_WALK_ENTRY_PENDING;
                g_SceneEventState.mode = 0;
                g_SceneEventState.step = 0;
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
    SYS_ToggleFlag(g_SceneEventFlags, D_801F68B4[i * 4 + 3]);
    Game_SetScriptActive();
    g_SceneEventState.mode = 0x20;
    g_SceneEventState.step = 5;
    return 1;
}

/* Area_MyriaWorkersInit */
/* func_801F49F0 */
MATCH static void Area_MyriaWorkersInit(void) {
    if ((g_GameCellType == 0) && (SYS_TestFlag(g_SceneEventFlags, 143) != 0) && (SYS_TestFlag(g_SceneEventFlags, 144) == 0)) {
        g_AreaCameraOffsetZ    = 0x980;
        g_SceneEventState.mode = 0x20;
        g_SceneEventState.step = 0x1E;
    }
}
