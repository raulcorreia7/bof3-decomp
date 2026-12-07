/* area140: one source file; the bytes show no boundary inside this image. */
#include "area140_13.h"

static u8 Area_BlockRoomCellHook(s32 x, s32 y);

static void Area_BlockRoomDrawGate(void);
static void Area_BlockRoomDrawLift(s32 facing, s32 height);
static s32  Area_BlockRoomMemberNear(s32 x, s32 y);
static bool func_801F4058(s16 x, s16 y);

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2C34 */
MATCH static void Area_BlockRoomGateUpdate(void) {
    SYS_DISPATCH_BYTE(D_801F47C4, SELF(Actor)->header.step);
}

/* func_801F2C78 */
MATCH static void Area_BlockRoomGateStart(void) {
    Actor* work;
    s16    screen_y;

    COORD_INT(SELF(Actor)->pos.z) = -1472;
    SELF(Actor)->screen_y         = 0;
    SELF(Actor)->header.step++;
    if (!SYS_TestFlag(g_SceneEventFlags, 84)) {
        SELF(Actor)->header.step = 5;
    } else {
        work = SELF(Actor);
        if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD(COORD_INT(work->pos.x) + 1) | COORD_HALF)) > COORD_HALF) {
            goto call;
        }
        if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(COORD_INT(work->pos.y))) > TO_COORD(1) && abs(g_Game.members[0].pos.y.fixed - TO_COORD(COORD_INT(work->pos.y) + 1)) > TO_COORD(1)) {
            goto call;
        }
        screen_y          = -256;
        work->screen_y    = screen_y;
        work->header.step = 3;
    }
call:
    Area_BlockRoomDrawGate();
}

/* func_801F2D80 */
MATCH static void Area_BlockRoomGateWaitNear(void) {
    if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD(COORD_INT(SELF(Actor)->pos.x) + 1) | COORD_HALF)) <= COORD_HALF) {
        if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(COORD_INT(SELF(Actor)->pos.y))) <= TO_COORD(1) ||
            abs(g_Game.members[0].pos.y.fixed - TO_COORD(COORD_INT(SELF(Actor)->pos.y) + 1)) <= TO_COORD(1)) {
            if (g_GameStateIndex == GAME_REQUEST_IDLE) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
            }
            SELF(Actor)->header.step++;
        }
    }
    Area_BlockRoomDrawGate();
}

MATCH static void func_801F2E64(void) {
    Actor* work;

    work           = SELF(Actor);
    work->screen_y = work->screen_y - 0x20;
    if (work->screen_y < -0xFF) {
        work->header.step++;
    }
    Area_BlockRoomDrawGate();
}

MATCH static void func_801F2EC0(void) {
    Actor* work;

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
    Area_BlockRoomDrawGate();
}

/* func_801F2F7C */
MATCH static void Area_BlockRoomGateClose(void) {
    Actor* work;

    work = SELF(Actor);
    work->screen_y += 0x20;
    if (work->screen_y >= 0) {
        if (g_GameStateIndex == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
        }
        SELF(Actor)->header.step = 1;
    }
    Area_BlockRoomDrawGate();
}

/* func_801F2FEC */
MATCH static void Area_BlockRoomGateWaitFlag(void) {
    if (SYS_TestFlag(g_SceneEventFlags, 84) != 0) {
        if (g_GameStateIndex == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
        }
        SELF(Actor)->header.step = 2;
    }
    Area_BlockRoomDrawGate();
}

/* func_801F3050 */
MATCH static void Area_BlockRoomDrawGate(void) {
    POLY_FT4* prim;
    long      depth;
    long      flag;
    s32       y;
    s32       x;
    s32       y1;
    s32       x1;

    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_FIELD_SCENE, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256));
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx = ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x80) << 7) + 0x40;
    g_ScratchPadVectors[0].vy = g_ScratchPadVectors[2].vy = ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x7F) << 7) + ((u16)SELF(Actor)->screen_y + 0x40);
    g_ScratchPadVectors[1].vy = g_ScratchPadVectors[3].vy = ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) + (s16)(SELF(Actor)->screen_y - 0x40);
    x                                                     = (g_ScratchPadVectors[0].vx + 0x4000) << 9;
    y                                                     = (g_ScratchPadVectors[0].vy + 0x4000) << 9;
    g_ScratchPadVectors[0].vz                             = -Area_HeightSample(x, y) / 2 + 0x40;
    g_ScratchPadVectors[2].vz                             = -Area_HeightSample(x, y) / 2 + 0x180;
    x1                                                    = (g_ScratchPadVectors[1].vx + 0x4000) << 9;
    y1                                                    = (g_ScratchPadVectors[1].vy + 0x4000) << 9;
    g_ScratchPadVectors[1].vz                             = -Area_HeightSample(x1, y1) / 2 + 0x40;
    g_ScratchPadVectors[3].vz                             = -Area_HeightSample(x1, y1) / 2 + 0x180;
    RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3, &depth,
                  &flag);
    Area_ApplyTileToQuad((0x178 << 16) | 0x119, prim, 1);
    GFX_AddPrim(GFX_LAYER_FIELD_SCENE, sizeof(POLY_FT4));
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F32DC */
MATCH static void Area_BlockRoomLiftUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaBlockRoomLiftStepHandlers, SELF(Actor)->header.step);
}

/* func_801F3320 */
MATCH static void Area_BlockRoomLiftStart(void) {
    s32 i;

    i                             = COORD_INT(SELF(Actor)->pos.x);
    COORD_INT(SELF(Actor)->pos.x) = D_801F47F4[i].x;
    COORD_INT(SELF(Actor)->pos.y) = D_801F47F4[i].y;
    SELF(Actor)->direction        = D_801F47F4[i].facing;
    SELF(Actor)->param.value      = D_801F47F4[i].param;
    if (SELF(Actor)->direction == FACING_UP_LEFT) {
        COORD_INT(SELF(Actor)->pos.z) = 0;
        SELF(Actor)->header.step++;
    } else {
        COORD_INT(SELF(Actor)->pos.z) = 128;
        SELF(Actor)->header.step      = 4;
    }
    Area_BlockRoomDrawLift(SELF(Actor)->direction, COORD_INT(SELF(Actor)->pos.z));
}

/* func_801F33FC */
MATCH static void Area_BlockRoomLiftWaitFlag(void) {
    u8 direction;

    direction = SELF(Actor)->direction;
    if (direction != SYS_TestFlag(g_SceneEventFlags, (s32)SELF(Actor)->param.scene_event_flag) &&
        (s8)Area_BlockRoomMemberNear(SELF(Actor)->pos.x.fixed | COORD_HALF, SELF(Actor)->pos.y.fixed | COORD_HALF) < 0) {
        Area_CellSetPalette((s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1), (s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1));
        SELF(Actor)->header.step += 1;
        if (g_GameStateIndex == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x05));
        }
        Area_BlockRoomDrawLift(SELF(Actor)->direction, COORD_INT(SELF(Actor)->pos.z));
    }
}

/* func_801F34F4 */
MATCH static void Area_BlockRoomLiftRaise(void) {
    s16 height;

    height                        = (u16)COORD_INT(SELF(Actor)->pos.z) + 0x10;
    COORD_INT(SELF(Actor)->pos.z) = height;
    if (height >= 128) {
        Area_CellSetPalette((s32)COORD_INT(SELF(Actor)->pos.x), (s32)COORD_INT(SELF(Actor)->pos.y));
        Area_CellClearPalette((s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1), (s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1));
        SELF(Actor)->header.step += 1;
    }
    Area_BlockRoomDrawLift(SELF(Actor)->direction, COORD_INT(SELF(Actor)->pos.z));
}

MATCH static void func_801F35B0(void) {
    s32 column;
    s32 row;
    s32 id;
    s32 i;
    s32 offset;
    s32 row_adjustment;
    s32 prim;
    s32 row_id;
    s32 y;
    u8* entry;

    i = 0;
    do {
        column = COORD_INT(SELF(Actor)->pos.x) + SELF(Actor)->direction;
        if (SELF(Actor)->direction == 0) {
            column += i;
        }
        row_adjustment = 1;
        y              = COORD_INT(SELF(Actor)->pos.y);
        offset         = i * SELF(Actor)->direction;
        row            = y + (SELF(Actor)->direction != 0 ? offset : offset + row_adjustment);
        entry          = (u8*)&AREA_MAP_TILES[AREA_MAP_GRID_ROW(row)[column]];
        id             = Area_CellGetId(column, row);
        if (SELF(Actor)->direction != 0) {
            prim = g_AreaCellPrims[id][1].pad1;
            if (prim == 0) {
                prim                        = Area_CellAllocPrimSlot();
                g_AreaCellPrims[id][1].pad1 = prim;
                row_id                      = prim & HALF_MASK;
                Area_ApplyTileToQuad(*(u32*)(entry + 4), &g_AreaCellPrims[row_id][0], 2);
            }
        } else {
            prim = g_AreaCellPrims[id][1].pad2;
            if (prim == 0) {
                prim                        = Area_CellAllocPrimSlot();
                g_AreaCellPrims[id][1].pad2 = prim;
                row_id                      = prim & HALF_MASK;
                Area_ApplyTileToQuad(*(u32*)(entry + 4), &g_AreaCellPrims[row_id][0], 2);
            }
        }
        i++;
    } while (i < 2);
    g_AreaCameraRefreshCount = 2;
    SELF(Actor)->header.step++;
    Area_BlockRoomDrawLift(SELF(Actor)->direction, COORD_INT(SELF(Actor)->pos.z));
}

/* func_801F37C4 */
MATCH static void Area_BlockRoomLiftWaitFlagBack(void) {
    u8 direction;

    direction = SELF(Actor)->direction;
    if (SYS_TestFlag(g_SceneEventFlags, (s32)SELF(Actor)->param.scene_event_flag) == 0) {
        if ((direction ^ 0x1) != 0) {
            goto replay; /* FAKE: both flag branches enter the same block; an if/else duplicate changes the frame */
        }
    } else if (direction != FACING_UP_LEFT) {
    replay:
        Area_CellSetPalette((s32)COORD_INT(SELF(Actor)->pos.x), (s32)COORD_INT(SELF(Actor)->pos.y));
        Area_CellSetPalette((s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1), (s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1));
        SELF(Actor)->header.step += 1;
        if (g_GameStateIndex == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x05));
        }
        Area_BlockRoomDrawLift(SELF(Actor)->direction, COORD_INT(SELF(Actor)->pos.z));
    }
}

/* func_801F38C4 */
MATCH static void Area_BlockRoomLiftLower(void) {
    s16 z;

    z                             = (u16)COORD_INT(SELF(Actor)->pos.z) - 0x10;
    COORD_INT(SELF(Actor)->pos.z) = z;
    if ((z << 16) <= 0) {
        Area_CellClearPalette((s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1), (s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1));
        SELF(Actor)->header.step = 1;
    }
    Area_BlockRoomDrawLift(SELF(Actor)->direction, COORD_INT(SELF(Actor)->pos.z));
}

/* Lays the six textured quads of the actor's facing over the neighbouring cells. */
/* func_801F3950 */
MATCH static void Area_BlockRoomDrawLift(s32 facing, s32 height) {
    POLY_FT4* prim;
    long      depth;
    long      flag;
    s32       cell_x;
    s32       cell_y;
    s32       quad;
    s32       corner;

    for (quad = 0; quad < 6; quad++) {
        cell_x = TO_COORD(COORD_INT(SELF(Actor)->pos.x) + D_801F4824[facing][quad][0]);
        cell_y = TO_COORD(COORD_INT(SELF(Actor)->pos.y) + D_801F4824[facing][quad][1]);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256), NULL);
        Area_CellAddPrim(cell_x, cell_y, 1, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        for (corner = 0; corner < 4; corner++) {
            g_ScratchPadVectors[corner].vx = (((COORD_INT(SELF(Actor)->pos.x) + D_801F4824[facing][quad][0]) - 0x80 + D_801F4800[D_801F4824[facing][quad][2]][corner][0]) * 128) - 0x40;
            g_ScratchPadVectors[corner].vy = (((COORD_INT(SELF(Actor)->pos.y) + D_801F4824[facing][quad][1]) - 0x80 + D_801F4800[D_801F4824[facing][quad][2]][corner][1]) * 128) - 0x40;
            g_ScratchPadVectors[corner].vz = D_801F4854[facing] + D_801F4800[D_801F4824[facing][quad][2]][corner][2] * 128 - height;
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3,
                      &depth, &flag);
        Area_ApplyTileToQuad((0x12 << 24) + (D_801F4858[D_801F4824[facing][quad][2]] << 16) + D_801F4824[facing][quad][3], prim, 1);
        Area_CellAddPrim(cell_x, cell_y, 1, sizeof(POLY_FT4));
    }
}

/* Returns the first party member whose offset position lies within its reach of (x, y), or -1. */
/* func_801F3C44 */
MATCH static s32 Area_BlockRoomMemberNear(s32 x, s32 y) {
    s32 i;
    s32 sx;
    s32 sy;
    s32 px;
    s32 py;
    s32 reach;

    for (i = 0; i < g_PartySize; i++) {
        if (g_Game.members[i].header.flags != 0) {
            sx    = g_Game.members[i].vars[0] * g_Game.members[i].arg.count;
            sy    = g_Game.members[i].vars[1] * g_Game.members[i].arg.count;
            px    = g_Game.members[i].pos.x.fixed + sx;
            py    = g_Game.members[i].pos.y.fixed + sy;
            reach = (g_Game.members[i].speed + 3) << 15;
            if (abs(px - x) < reach && abs(py - y) < reach) {
                return (s8)i;
            }
        }
    }
    return -1;
}

MATCH static void func_801F3D4C(void) {
    s32 message;

    if (g_UIMessageChoice == 0) {
        message = 4;
    } else {
        if (g_UIMessageChoice == 1) {
            Scene_StartEvent(0x29, 0);
        }
        message = 0xFFFF;
    }
    g_UIMessageRequest = message;
}

MATCH static void func_801F3DAC(void) {
    g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    if (g_Game.members[0].chr.character_id == CHAR_ID_MOMO || g_Game.members[0].chr.character_id == CHAR_ID_PECO || g_Game.members[0].chr.character_id == CHAR_ID_RYU_ADULT) {
        SYS_SetFlag(g_SceneEventFlags, 84);
        Area_CellSetPalette(2, 7);
        SELF(Actor)->header.flags = 0;
    }
}

MATCH static void func_801F3E30(void) {
    u8  shift_x;
    u8  shift_y;
    u16 x;
    u16 y;
    s32 index;

    if (SYS_TestFlag(g_SceneEventFlags, 0x66) != 0) {
        SELF(Actor)->direction = g_Game.members[0].facing;
        shift_x                = D_80181B00[SELF(Actor)->direction][0];
        shift_y                = D_80181B00[SELF(Actor)->direction][1];
        x                      = COORD_INT(SELF(Actor)->pos.x) + (s8)shift_x;
        y                      = COORD_INT(SELF(Actor)->pos.y) + (s8)shift_y;
        if (g_Game.members[0].arg.count != 0 && g_Game.members[0].u.field.mode.unsigned_value == 1) {
            if ((func_801F4058(x, y) & BYTE_MASK) == 0) {
                if (((u16)(x - 0x44) < 0xD) && ((u16)(y - 6) < 0xB)) {
                    g_ScriptState->steps = 2;
                    Area_MoveActorRoute(g_ScriptState, SELF(Actor)->direction);
                }
            }
        } else {
            Script_DispatchSelector(SELF(Actor)->direction);
        }
        index = (SELF(Actor)->direction & 0x7) >> 1;
        if ((g_PadStates[0].pressed & g_InputMasks[INPUT_SLOT_ACTION]) != 0) {
            g_ScriptState->flags |= 0x40;
            SELF(Actor)->option_flags |= ACTOR_OPT_ROUTE_LOCKED;
            Script_Select(D_801F4A6C[index * 2]);
            SELF(Actor)->mirror = D_801F4A6D[index * 2];
            Area_BlockRoomCellHook(x, y);
        } else {
            g_ScriptState->cursor += 4;
        }
    } else {
        g_ScriptState->cursor += 4;
    }
}

MATCH static bool func_801F4058(s16 x, s16 y) {
    if ((Actor_IsAheadBlocked(g_CurrentActor) != 0) && ((Area_CellGetCode(x, y) & BYTE_MASK) != 0x89)) {
        return 1;
    }
    return 0;
}

MATCH void func_801F40C0(void) {
    s32  active;
    u16  flags;
    u16* held;
    u16  input;
    u16  low_buttons;
    u8   button_index;

    switch (g_SceneEventState.step) {
        case 0:
            active = 1;
            Game_ClearScriptActive();
            Scene_SetupParty(0);
            flags                    = g_GameFlags;
            g_Game.members[0].unk_48 = active;
            g_GameFlags              = flags | 0x1270;
            SYS_SetFlag(g_SceneEventFlags, 102);
            g_SceneEventState.step = active;
            break;
        case 1:
            if (g_AreaCameraOffsetZ != 1664) {
                g_AreaCameraOffsetZ += 64;
            } else {
                g_SceneEventState.step = 2;
            }
            g_AreaCameraRefreshCount = 2;
            break;
        case 2:
            if (g_GameStateIndex == GAME_REQUEST_IDLE) {
                held                                            = &g_PadStates[0].held;
                input                                           = *held;
                low_buttons                                     = input & 0x0FFF;
                ((Area140InputSnapshot*)&g_ScratchPad)->buttons = input;
                button_index                                    = input >> 12;
                *held                                           = low_buttons;
                low_buttons |= D_801F47C4[0x2B0 + button_index] << 12;
                *held = low_buttons;
            }
            break;
        case 5:
            g_ScriptVars[3]        = 1;
            g_SceneEventState.step = 6;
            break;
        case 6:
            if (g_AreaCameraOffsetZ != 0) {
                g_AreaCameraOffsetZ -= 64;
            } else {
                g_SceneEventState.step = 7;
            }
            Game_SetScriptActive();
            g_AreaCameraRefreshCount = 2;
            break;
        case 7:
            Game_ClearScriptActive();
            flags                    = g_GameFlags;
            g_Game.members[0].unk_48 = 0;
            g_GameFlags              = flags & 0xED8F;
            SYS_ClearFlag(g_SceneEventFlags, 102);
            Area_EncounterRollThreshold(0);
            g_SceneEventState.mode = SCENE_EVENT_NONE;
            g_SceneEventState.step = 0;
            break;
        case 10:
            MESSAGE_START_WAIT(MSG_AREA140_BLOCK_WARNING);
            g_SceneEventState.step = 11;
            break;
        case 11:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_SceneEventState.mode = SCENE_EVENT_NONE;
                g_SceneEventState.step = 0;
            }
            break;
    }
}

/* func_801F42F4 */
MATCH s32 Area_BlockRoomStepHook(s32 entry_x, s32 entry_y) {
    if (g_GameCellType == 0 && SYS_TestFlag(g_SceneEventFlags, 102)) {
        if (entry_x != TO_COORD(85) + COORD_HALF) {
            return 0;
        }
        if (FIX_INT(entry_y) >= 10 && FIX_INT(entry_y) <= 11) {
            Game_SetScriptActive();
            g_SceneEventState.step = 5;
        }
    }
    return 0;
}

/* The party at (x, y) facing the leader's way stands on a trigger: sets its flag and recolours the cell, or starts
 * the scene event while a party member stands ahead on the trigger's cell. Returns 1 when the trigger fired. */
/* func_801F4380 */
MATCH static u8 Area_BlockRoomCellHook(s32 x, s32 y) {
    s32 i;
    s32 j;
    u8  actor_slot;
    s32 ahead_x;
    s32 ahead_y;

    for (i = 0; i < AREA140_TRIGGER_COUNT; i++) {
        if ((u8)x == D_801F4A84[i].x && (u8)y == D_801F4A84[i].y && (D_801F4A84[i].facing & 0xF) == g_Game.members[0].facing) {
            break;
        }
    }
    if (i == AREA140_TRIGGER_COUNT) {
        return 0;
    }
    if (SYS_TestFlag(g_SceneEventFlags, D_801F4A84[i].flag) != 0) {
        return 0;
    }
    if (D_801F4A84[i].type != 0) {
        for (j = 0; j < g_PartySize; j++) {
            ahead_x = g_Game.members[j].pos.x.fixed + g_Game.members[j].vars[0] * g_Game.members[j].arg.count;
            ahead_y = g_Game.members[j].pos.y.fixed + g_Game.members[j].vars[1] * g_Game.members[j].arg.count;
            if ((u16)(FIX_INT(ahead_y) - D_801F4AB4[D_801F4A84[i].type].y) < 2 && (u16)(FIX_INT(ahead_x) - D_801F4AB4[D_801F4A84[i].type].x) < 2) {
                Game_SetScriptActive();
                g_SceneEventMode = 0x29;
                g_SceneEventStep = 0xA;
                return 0;
            }
        }
    }
    SYS_SetFlag(g_SceneEventFlags, D_801F4A84[i].flag);
    Area_CellSetPalette(D_801F4A84[i].x, D_801F4A84[i].y);
    if (D_801F4A84[i].spawn != 0) {
        actor_slot = Actor_FindFreeSpawned();
        if (actor_slot != GAME_NONE) {
            g_SpawnedActors[actor_slot].type         = 0x71;
            g_SpawnedActors[actor_slot].header.flags = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[actor_slot].pos.x.fixed  = TO_COORD(D_801F4A84[i].x);
            g_SpawnedActors[actor_slot].pos.y.fixed  = TO_COORD(D_801F4A84[i].y);
            g_SpawnedActors[actor_slot].link         = D_801F4A84[i].flag;
        }
    }
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
    return 1;
}

MATCH void func_801F4674(void) {
    Game_SetScriptActive();
    g_SceneEventState.step = 5;
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F46A0 */
MATCH static void Area_BlockRoomCountdownUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaBlockRoomCountdownModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F46E4 */
MATCH static void Area_BlockRoomCountdownStart(void) {
    SELF(Actor)->timer       = 210;
    SELF(Actor)->header.mode = 1;
}

/* func_801F4708 */
MATCH static void Area_BlockRoomCountdownTick(void) {
    Actor* work;

    work = SELF(Actor);
    work->timer--;
    if (work->timer == 0) {
        SELF(Actor)->header.mode = 2;
    }
    if (g_GameStateIndex == GAME_REQUEST_AREA_CHANGE) {
        SELF(Actor)->header.mode = 2;
    }
}

/* func_801F476C */
MATCH static void Area_BlockRoomCountdownEnd(void) {
    u8* work;

    work = SELF(u8);
    SYS_ClearFlag(g_SceneEventFlags, work[0xB]);
    work = SELF(u8);
    Area_CellSetPalette(FIELD(s16, work, 0x36), FIELD(s16, work, 0x3A));
    Actor_Clear();
}
