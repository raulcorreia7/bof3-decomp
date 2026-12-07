/* area040: one source file; the bytes show no boundary inside this image. */
#include "area040_13.h"

static s32  Area_GateUpdateCells(void);
static void Area_DrawMarkedCellQuads(void);
static void Area_PuzzleClearGrid(void);
static void func_801F372C(s32 pos0, s32 pos1);
static s32  Area_IsPuzzleSolved(void);

/* func_801F2C04 */
MATCH static void Area_SpawnActorFromRecord(void) {
    s16 slot;

    slot = g_ScratchPad.cells.halves[0] = Actor_FindFreeField();
    if (slot != GAME_NONE) {
        Actor_SpawnFromRecord(D_801F4970);
    } else {
        g_ScriptState->cursor -= 2;
    }
}

/* func_801F2C74 */
MATCH static void Area_NudgeActorX(void) {
    Actor* actor;

    if (g_Game.current->chr.character_id == CHAR_ID_GARR) {
        actor = SELF(Actor);
        actor->pos.x.fixed += COORD_HALF;
    }
}

MATCH static void Area_ChoiceSetGateFlag5(void) {
    u8* flags;

    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_ARMED()) {
        g_ScenarioState.sub_step = 0x1E;
    } else {
        g_ScenarioState.sub_step = 0x1C;
    }
    SYS_SetFlag(g_SceneFlags, 5);
    flags = &g_ScenarioState.flags_01;
    g_GameFlags &= 0xFF77;
    *flags &= ~SCENARIO_STATE_SCRIPT_ACTIVE;
}

/* func_801F2D28 */
MATCH static void Area_ChoiceSetGateFlag11(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        SYS_SetFlag(D_80144EA8, 11);
        Area_GateUpdateCells();
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
    }
}

/* func_801F2D7C */
MATCH static void Area_ChoiceSetGateFlag10(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        SYS_SetFlag(D_80144EA8, 10);
        Area_GateUpdateCells();
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
    }
}

/* func_801F2DD0 */
MATCH static void Area_ChoiceSetGateFlag9(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        SYS_SetFlag(D_80144EA8, 9);
        Area_GateUpdateCells();
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
    }
}

MATCH static void Area_ChoiceSetGateFlag8(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        SYS_SetFlag(D_80144EA8, 8);
        Area_GateUpdateCells();
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
    }
}

MATCH static s32 Area_GateUpdateCells(void) {
    s32 value;
    s32 value2;
    s32 i;
    s32 j;

    if ((D_80144EA9 & 0xF) == 5) {
        i = 0;
        do {
            value = (i & BYTE_MASK) + 3;
            Area_CellSetCode(65, value, 0);
            Area_CellSetCode(66, value, 0);
            Area_CellSetCode(67, value, 0);
            Area_CellSetCode(68, value, 0);
            i += 1;
        } while ((i & BYTE_MASK) < 7U);
        return 1;
    }
    j = 0;
    do {
        value2 = (j & BYTE_MASK) + 3;
        Area_CellSetCode(65, value2, 0xA4);
        Area_CellSetCode(66, value2, 0xA4);
        Area_CellSetCode(67, value2, 0xA4);
        Area_CellSetCode(68, value2, 0xA4);
        j += 1;
    } while ((j & BYTE_MASK) < 7U);
    return 0;
}

MATCH static void Area_AnswerStartPuzzle(void) {
    u16* request;
    s8*  mode;

    request  = &g_UIMessageRequest;
    *request = MESSAGE_NONE;
    if (MENU_SELECTION_IDLE()) {
        if (g_Game.members[0].chr.character_id != CHAR_ID_GARR) {
            mode = &g_SceneEventState.mode;
            if (*mode == 0) {
                Game_SetScriptActive();
                *mode                  = 0x10;
                g_SceneEventState.step = 0;
            }
        } else {
            *request = 0x3C;
        }
    } else {
        g_GameFlags &= ~0x1006;
        g_SceneEventState.mode = 0;
        g_SceneEventState.step = 0;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageClearRequest.inc.c"

#include "overlays/area/shared/UI_MessageClear.inc.c"

MATCH static s32 Area_PuzzleTileLit(s32 x, s32 y) {
    s16  dx;
    s16  dy;
    s32  row;
    s32  col;
    s32  one;
    s32  next;
    u16  cell;
    u8*  map;
    u8*  entry;
    u8*  end;
    s32  word;
    s32  value;
    s32* object;

    dx  = x - g_AreaTileOriginX;
    dy  = y - g_AreaTileOriginY;
    row = dx + dy;
    if (((u32)row) >= AREA_CELL_GRID_ROWS) {
        return 0;
    }
    next = row + 1;
    row  = g_AreaGridRowCursor + next;
    row  = (row >= AREA_CELL_GRID_ROWS) ? (row - AREA_CELL_GRID_ROWS) : (row);
    col  = dx - dy;
    one  = 1;
    if (((u32)col) >= AREA_CELL_GRID_ROWS) {
        return 0;
    }
    col  = g_AreaGridColCursor + ((col / 2) + one);
    col  = (col >= AREA_CELL_GRID_COLS) ? (col - AREA_CELL_GRID_COLS) : (col);
    cell = g_AreaCellGrid[row][col];
    if (cell == 0) {
        return 0;
    }
    map   = (u8*)MAP_BUNDLE_BASE;
    entry = (u8*)(g_AreaMapBundle.cell_record_offset * 4 + (s32)(map + cell * 4));
    end   = entry + ((MEM(u16, entry - 2) * 4) - 4);
    if (entry != end) {
        do {
            word = MEM(s32, entry);
            if ((word & BUNDLE_COMMAND_MASK) == BUNDLE_COMMAND(0x23) || (word & BUNDLE_COMMAND_MASK) == BUNDLE_COMMAND(0x24) || (word & BUNDLE_COMMAND_MASK) == BUNDLE_COMMAND(0x25)) {
                object = MEM_PTR(s32, (*MEM_PTR(u16, MAP_BUNDLE_BASE + 0x28) * 4) + MAP_BUNDLE_BASE + MEM(u16, entry) * 4);
                value  = *object;
                if ((value & 0xF000) == 0x8000) {
                    return value & 1;
                }
            }
            entry += entry[2] * 4;
        } while (entry != end);
    }
    return 0;
}

MATCH void Area_PuzzleRun(void) {
    u16  held;
    u16* input;
    s8*  step;

    step = &g_SceneEventState.step;
    switch (*step) {
        case 0:
            Game_ClearScriptActive();
            /* The event flags sit 0x63C bytes past the step byte. */
            if (SYS_TestFlag(step + 0x63C, 0x27) == 0) {
                Scene_SetupParty(4);
                *step = 1;
                /* The flag word has no named bits 12 and 1-2; the load sets them. */
                g_GameFlags |= 0x1000;
            } else {
                *step = 10;
            }
            break;
        case 1:
            if (g_ScriptVars[0] == 0x63) {
                g_ScriptVars[0] = 0;
                *step           = 2;
                g_GameFlags |= 0x6;
            }
            break;
        case 2:
            if (g_GameStateIndex == GAME_REQUEST_IDLE) {
                input                        = &g_PadStates[0].held;
                held                         = *input;
                g_ScratchPad.cells.halves[0] = held;
                *input                       = held & 0xFFF;
                *input |= D_801F4984[held >> 12] << 12;
            }
            Area_DrawMarkedCellQuads();
            break;
    }
    if (g_GameAreaId != AREA_ID_MOMO_TOWER_FIRST_FLOOR || g_SceneEventState.step == 10 || g_GameCellType != 6) {
        g_SceneEventState.mode = 0;
        g_SceneEventState.step = 0;
        g_GameFlags &= ~0x1006;
    }
}

MATCH s32 Area_PuzzleArriveHook(s32 x, s32 y) {
    s32 i;
    s32 j;
    /* FAKE: un-pinned C leaves 6 rows different; keep the x range value in a0. */
    FAKE_REG(s32, test_x, "a0");
    /* FAKE: un-pinned C leaves 6 rows different; keep the y range value in a1. */
    FAKE_REG(s32, test_y, "a1");
    /* FAKE: un-pinned C leaves 6 rows different; preserve the accepted x in s0. */
    FAKE_REG(s32, cell_x, "s0");
    /* FAKE: un-pinned C leaves 6 rows different; preserve the accepted y in s1. */
    FAKE_REG(s32, cell_y, "s1");

    if (g_GameCellType != 6) {
        return 0;
    }
    if (LOBU(g_Game.current->unk_2B) != 0) {
        return 0;
    }
    if (SYS_TestFlag(g_SceneEventFlags, 0x27) != 0) {
        return 0;
    }
    if (g_SceneEventState.mode != 0x10) {
        return 0;
    }
    Area_PuzzleClearGrid();
    test_x = FIX_INT(x);
    test_y = FIX_INT(y);
    if ((u32)(test_x - 0x94) < 4U && (u32)(test_y - 0x20) < 4U) {
        cell_x = test_x;
        cell_y = test_y;
        if ((Area_PuzzleTileLit(cell_x, cell_y) & BYTE_MASK) == 0) {
            Area_CellSetPalette(cell_x, cell_y);
        } else {
            Area_CellClearPalette(cell_x, cell_y);
        }
        func_801F372C(x, y);
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
        return 0;
    }
    if ((Area_IsPuzzleSolved() & BYTE_MASK) != 0) {
        return 0;
    }
    for (i = 0; (i & BYTE_MASK) < 4U; i++) {
        for (j = 0; (j & BYTE_MASK) < 4U; j++) {
            Area_CellClearPalette((s16)((i & BYTE_MASK) + 0x94), (j & BYTE_MASK) + 0x20);
        }
    }
    return 0;
}

MATCH static s32 Area_IsPuzzleSolved(void) {
    u8 row;
    u8 column;

    for (row = 0; row < 4; row++) {
        for (column = 0; column < 4; column++) {
            if ((Area_PuzzleTileLit((s16)(column + 0x94), (s16)(row + 0x20)) & BYTE_MASK) != D_801F4960[row][column]) {
                return 0;
            }
        }
    }

    SYS_SetFlag(g_SceneEventFlags, 0x27);
    Area_CellSetCode(0x92, 0x1C, 0xA1);
    Area_CellSetCode(0x93, 0x1C, 0xA1);
    Area_CellSetCode(0x92, 0x1D, 0xC0);
    Area_CellSetCode(0x93, 0x1D, 0xC0);
    g_SceneEventState.step = 0xA;
    Area_CellSetPalette(0x92, 0x1D);
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
    return 1;
}

MATCH static void Area_PuzzleClearGrid(void) {
    s8 row;
    s8 col;

    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++) {
            Area_CellSetCode(col + 0x94, row + 0x20, 0);
        }
    }
}

MATCH static void func_801F372C(s32 pos0, s32 pos1) {
    s16 cell0;
    s16 cell1;
    s32 off;
    s32 x;
    s32 y;

    cell0 = FIX_INT(pos0);
    pos0  = FIX_FRAC(pos0);
    cell1 = FIX_INT(pos1);
    pos1  = FIX_FRAC(pos1);
    off   = g_Game.members[0].facing & 7;
    cell0 -= D_80181B00[off][0];
    pos0 = pos0 | (cell0 << 16);
    cell1 -= D_80181B00[off][1];
    pos1 = pos1 | (cell1 << 16);
    x    = FIX_INT(pos0);
    if ((u32)(x - 0x94) < 4) {
        y = FIX_INT(pos1);
        if ((u32)(y - 0x20) < 4) {
            Area_CellSetCode(x, y, 0x50);
        }
    }
}

/* Each 4x4 cell with code 0x50 and a cell id gets a flat quad at its corners, grey pulsing with the frame. */
/* func_801F37D4 */
MATCH static void Area_DrawMarkedCellQuads(void) {
    POLY_F4* prim;
    s32      shade;
    s32      id;
    s32      x;
    u8       i;
    s32      j;

    for (i = 0; i < 4; i++) {
        for (j = 0; (u8)j < 4; j++) {
            if ((u8)Area_CellGetCode((j & BYTE_MASK) + 0x94, (s16)(i + 0x20)) != 0x50) {
                continue;
            }
            x  = ((u8)j) + 0x94;
            id = Area_CellGetId(x, i + 0x20);
            if (id == 0) {
                continue;
            }
            prim = GFX_CURSOR(POLY_F4);
            SetPolyF4(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            prim->x0 = g_AreaCellPrims[id][(g_GfxBufferIndex) ? (0) : (1)].x0, prim->y0 = g_AreaCellPrims[id][(g_GfxBufferIndex) ? (0) : (1)].y0,
            prim->x1 = g_AreaCellPrims[id][(g_GfxBufferIndex) ? (0) : (1)].x1, prim->y1 = g_AreaCellPrims[id][(g_GfxBufferIndex) ? (0) : (1)].y1,
            prim->x2 = g_AreaCellPrims[id][(g_GfxBufferIndex) ? (0) : (1)].x2, prim->y2 = g_AreaCellPrims[id][(g_GfxBufferIndex) ? (0) : (1)].y2,
            prim->x3 = g_AreaCellPrims[id][(g_GfxBufferIndex) ? (0) : (1)].x3, prim->y3 = g_AreaCellPrims[id][(g_GfxBufferIndex) ? (0) : (1)].y3;
            shade    = ((g_FrameCount >> 1) & 0xF) - 8;
            shade    = (shade < 0 ? -shade : shade) * 31;
            prim->r0 = (prim->g0 = (prim->b0 = shade));
            Area_CellAddPrim(TO_COORD(x), TO_COORD(i + 0x20), 0, sizeof(POLY_F4));
        }
    }
}

MATCH static void Area_PuzzleInitCells(void) {
    u8* mode;
    u8  y;
    u8  x;

    mode = &D_80144EA9;
    if (g_GameCellType != 1) {
        *mode &= 0xF0;
        for (y = 0; y < 7; y++) {
            Area_CellSetCode(0x41, y + 3, 0xA4);
            Area_CellSetCode(0x42, y + 3, 0xA4);
            Area_CellSetCode(0x43, y + 3, 0xA4);
            Area_CellSetCode(0x44, y + 3, 0xA4);
        }
    }
    if (g_GameCellType == 6 && SYS_TestFlag(g_SceneEventFlags, 0x27) == 0) {
        Area_CellSetCode(0x92, 0x1D, 0);
        Area_CellSetCode(0x93, 0x1D, 0);
        Area_CellSetCode(0x92, 0x1C, 0x50);
        Area_CellSetCode(0x93, 0x1C, 0x50);
    }
    if (g_GameLastCellType == 6) {
        if (g_GameCellType == 2) {
            g_GameFlags &= ~BIT(12);
            SYS_ClearFlag(g_SceneEventFlags, 0x27);
            g_ScriptVars[0] = 0;
        }
    }
    if (g_GameLastCellType == 4) {
        for (y = 0; y < 4; y++) {
            for (x = 0; x < 4; x++) {
                if (D_801F4960[y][x] != 0) {
                    Area_CellSetPalette((s16)(x + 0x94), (s16)(y + 0x20));
                }
            }
        }
    }
}
