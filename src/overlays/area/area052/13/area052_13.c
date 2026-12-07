/* area052: one source file; the bytes show no boundary inside this image. */
#include "area052_13.h"

static void Area_ClearEffectRows(void);
static void Area_EffectRowsSpawn(void);
static s32  Area_UpdateEffectRows(void);
static s32  Area_GetCursor(s32* x, s32* y);
static void Area_BlockRestore(s32 x, s32 y);
static void func_801F431C(void);
static void Area_BlockDropColumn(s32 x, s32 y);

/* func_801F2CC4 */
#include "overlays/area/shared/Area_RunMode.inc.c"

MATCH static void func_801F2D08(void) {
    SpawnedActor* slot;
    u8            i;

    slot = g_SpawnedActors;
    for (i = 0; i < ACTOR_SLOT_COUNT; i++) {
        if (slot->header.flags != 0 && slot->type == 0x48 && (void*)slot != (void*)g_Self) {
            Actor_Clear();
            return;
        }
        slot++;
    }
    SELF(Actor)->vars[3] = 0;
    SELF(Actor)->timer   = 0;
    Area_ClearEffectRows();
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
    SELF(Actor)->header.mode++;
}

/* func_801F2DCC */
MATCH static void Area_EffectBurstRun(void) {
    if (SELF(Actor)->timer == 0) {
        Area_EffectRowsSpawn();
    }
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer == 4) {
        SELF(Actor)->timer = 0;
        SELF(Actor)->vars[3] += 1;
    }
    Area_UpdateEffectRows();
    if (SELF(Actor)->vars[3] == SELF(Actor)->param.value) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F2E94 */
MATCH static void Area_EffectRowsEnd(void) {
    if (!(Area_UpdateEffectRows() & BYTE_MASK)) {
        Actor_Clear();
    }
}

/* func_801F2EC8 */
MATCH static void Area_EffectRowDraw(AreaEffectRow* row) {
    DVECTOR   screen;
    u16       size[2];
    VECTOR    object;
    POLY_FT4* prim;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256));
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);

    screen.vx = row->unk_10 >> 6;
    /* The row's four leading words are the projection input; retail copies them whole, and no
     * view type describes that prefix. */
    memcpy(&object, row, sizeof(object));
    object.vz <<= 8;

    Game_ProjectWorldPoint(&object, &screen, size);
    Camera_ProjectPoint(&object.vx, &screen);

    prim->x0 = prim->x2 = screen.vx - size[0];
    prim->x1 = prim->x3 = screen.vx + size[0];
    prim->y0 = prim->y1 = screen.vy - size[0];
    prim->y2 = prim->y3 = screen.vy + size[0];
    setClut(prim, 160, STAGE_PALETTE_Y + 3);
    setTPage(prim, TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256);
    setUV4(prim, 224, 48, 255, 48, 224, 79, 255, 79);
    setRGB0(prim, row->unk_14, row->unk_14, row->unk_14);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}

/* func_801F3084 */
MATCH static void Area_EffectRowsSpawn(void) {
    AreaEffectRow* row;
    u16            angle;
    u8             i;

    angle = 128;
    for (i = 0; i < 4; i++) {
        row = (AreaEffectRow*)Area_FindFreeWorkRow();
        if (row != NULL) {
            row->active      = 1;
            row->unk_16      = 8;
            row->pos.x.fixed = SELF(Actor)->pos.x.fixed + (rcos(angle) << 4);
            row->pos.y.fixed = SELF(Actor)->pos.y.fixed + (rsin(angle) << 4);
            row->pos.z.fixed = SELF(Actor)->pos.z.fixed;
            row->unk_10      = 0x1800;
            row->unk_14      = 0xC0;
        }
        angle += 256;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_FindFreeWorkRow.inc.c"

/* func_801F3194 */
MATCH static void Area_ClearEffectRows(void) {
    s32   index;
    void* cell;

    cell  = (void*)AREA_WORK;
    index = 0;
    do {
        FIELD(s8, cell, 0x15u) = 0;
        index += 1;
        cell += 0x18;
    } while ((index & BYTE_MASK) < 0x10U);
}

/* func_801F31C0 */
MATCH static s32 Area_UpdateEffectRows(void) {
    MATRIX         camera;
    AreaEffectRow* row;
    s32            active;
    u8             i;
    u8             life;

    active = 0;
    Camera_SetMatrix(&camera);
    row = MEM_PTR(AreaEffectRow, AREA_WORK);
    for (i = 0; i < 16; i++) {
        if (row->active != 0) {
            Area_EffectRowDraw(row);
            life = row->unk_16 - 1;
            row->pos.z.fixed += 0x3000;
            row->unk_14 -= 0x18;
            row->unk_16 = life;
            if (life == 0) {
                row->active = 0;
            }
            active = 1;
        }
        row++;
    }
    return active;
}

/* Saves the cell codes of the two-by-two block under the actor in its two words, a byte per cell, and blocks the four cells. */
/* func_801F3280 */
MATCH static void Area_BlockCellsUnderActor(void) {
    s32 column;
    s32 row;
    s32 cell;
    u8  i;

    if (g_GameStateIndex == 5) {
        g_ScriptState->cursor -= 2;
        return;
    }
    column               = FIX_INT(SELF(Actor)->pos.x.fixed - COORD_HALF);
    row                  = FIX_INT(SELF(Actor)->pos.y.fixed - COORD_HALF);
    SELF(Actor)->args[0] = 0;
    SELF(Actor)->args[1] = 0;
    i                    = 0;
    do {
        Area_HeightSet((s16)column + i, (s16)row, 0x10);
        cell = (s16)(i + column);
        SELF(Actor)->args[0] |= (u8)Area_CellGetCode(cell, (s16)row) << (i * 8);
        Area_CellSetCode((s16)column + i, (s16)row, 0x11);
        Area_HeightSet((s16)column + i, (s16)row + 1, 0x10);
        SELF(Actor)->args[1] |= (u8)Area_CellGetCode(cell, (s16)((s16)row + 1)) << (i * 8);
        Area_CellSetCode((s16)column + i, (s16)row + 1, 0x11);
        i++;
    } while (i < 2);
}

/* func_801F3414 */
MATCH static void Area_BlockShiftZ(void) {
    Coord x;
    Coord y;

    if ((u8)Area_GetCursor(&x.fixed, &y.fixed) != 0) {
        Area_HeightSet(COORD_INT(x), COORD_INT(y), 0);
        Area_CellSetCode(COORD_INT(x), COORD_INT(y), (u8)SELF(Actor)->args[0]);
        Area_HeightSet(COORD_INT(x) + 1, COORD_INT(y), 0);
        Area_CellSetCode(COORD_INT(x) + 1, COORD_INT(y), (u8)(SELF(Actor)->args[0] >> 8));
        SELF(Actor)->args[0] = SELF(Actor)->args[1];
        SELF(Actor)->args[1] = 0;
        Area_HeightSet(COORD_INT(x), COORD_INT(y) += 2, 0x10);
        SELF(Actor)->args[1] |= (u8)Area_CellGetCode(COORD_INT(x), COORD_INT(y));
        Area_CellSetCode(COORD_INT(x), COORD_INT(y), 0x11);
        Area_HeightSet(++COORD_INT(x), COORD_INT(y), 0x10);
        SELF(Actor)->args[1] |= (u8)Area_CellGetCode(COORD_INT(x), COORD_INT(y)) << 8;
        Area_CellSetCode(COORD_INT(x), COORD_INT(y), 0x11);
        SELF(Actor)->direction = FACING_DOWN;
        Area_MoveActorRoute(g_ScriptState, 5);
        g_ScriptState->steps = 2;
    }
}

MATCH static void func_801F35A0(void) {
    s32 column_fixed;
    s32 initial_column;
    s32 column;
    s32 cell_column;
    s16 row;
    s32 i;
    u8  read_index;

    if (SELF(Actor)->pos.x.fixed != TO_COORD_HALF(0x11)) {
        return;
    }
    if (SELF(Actor)->pos.y.fixed != TO_COORD_HALF(0x29)) {
        return;
    }
    column_fixed   = TO_COORD(0x11);
    i              = 0;
    initial_column = 0x11;
    row            = 0x29;
    do {
        Area_HeightSet(initial_column + (i & BYTE_MASK), row, 0);
        Area_CellSetCode(initial_column + (i & BYTE_MASK), row, (SELF(Actor)->args[0] >> ((i & BYTE_MASK) * 8)) & BYTE_MASK);
        Area_HeightSet(initial_column + (i & BYTE_MASK), row + 1, 0);
        Area_CellSetCode(initial_column + (i & BYTE_MASK), row + 1, (SELF(Actor)->args[1] >> ((i & BYTE_MASK) * 8)) & BYTE_MASK);
        i++;
    } while ((u32)(i & BYTE_MASK) < 2U);

    SELF(Actor)->args[0]     = 0;
    SELF(Actor)->args[1]     = 0;
    SELF(Actor)->pos.y.fixed = TO_COORD_HALF(7);
    i                        = 0;
    column                   = FIX_INT(column_fixed);
    cell_column              = FIX_INT(column_fixed);
    row                      = 7;

    do {
        Area_HeightSet(column + (i & BYTE_MASK), row, 0x10);
        read_index = i;
        SELF(Actor)->args[0] |= (u8)Area_CellGetCode(read_index + cell_column, row) << ((i & BYTE_MASK) * 8);
        Area_CellSetCode(column + (i & BYTE_MASK), row, 0x11);
        Area_HeightSet(column + (i & BYTE_MASK), row + 1, 0x10);
        read_index = i;
        SELF(Actor)->args[1] |= (u8)Area_CellGetCode(read_index + cell_column, (s16)(row + 1)) << ((i & BYTE_MASK) * 8);
        Area_CellSetCode(column + (i & BYTE_MASK), row + 1, 0x11);
        i++;
    } while ((u32)(i & BYTE_MASK) < 2U);
}

/* Area_StepPartyToBridge */
/* Area_StepPartyToBridge */
/* func_801F37A8 */
MATCH static void Area_StepPartyToBridge(void) {
    AREA_STEP_PARTY_TO_BRIDGE(TO_COORD_HALF(104));
}

/* Area_StepPartyToBridge_801F3894 */
/* Area_StepPartyToBridge_801F3894 */
/* func_801F3894 */
MATCH static void Area_StepPartyToBridge_801F3894(void) {
    AREA_STEP_PARTY_TO_BRIDGE(TO_COORD_HALF(102));
}

MATCH static s32 Area_GetCursor(s32* x, s32* y) {
    Actor* actor = SELF(Actor);
    s32    y_half;

    *x     = actor->pos.x.fixed - COORD_HALF;
    y_half = actor->pos.y.fixed - COORD_HALF;
    *y     = y_half;
    if (g_GameStateIndex == GAME_REQUEST_AREA_CHANGE) {
        Area_BlockRestore(*x, y_half);
    }
    if (g_ScriptVars[3] == 0) {
        g_ScriptState->cursor -= 2;
        return 0;
    }
    return 1;
}

/* func_801F3A14 */
MATCH void Area_BlockShiftX(Coord x, Coord y) {
    Actor* actor;
    s32    next_row;
    u8     left_code;
    u8     right_code;

    Area_HeightSet(COORD_INT(x), COORD_INT(y), 0);
    Area_CellSetCode(COORD_INT(x), COORD_INT(y), (u8)SELF(Actor)->args[0]);
    next_row = COORD_INT(y) + 1;
    Area_HeightSet(COORD_INT(x), next_row, 0);
    Area_CellSetCode(COORD_INT(x), next_row, (u8)SELF(Actor)->args[1]);

    COORD_INT(x) += 2;
    actor = SELF(Actor);
    actor->args[0] >>= 8;
    actor->args[1] >>= 8;
    Area_HeightSet(COORD_INT(x), COORD_INT(y), 0x10);
    left_code = Area_CellGetCode(COORD_INT(x), COORD_INT(y));
    SELF(Actor)->args[0] |= left_code << 8;
    Area_CellSetCode(COORD_INT(x), COORD_INT(y), 0x11);

    COORD_INT(y)++;
    Area_HeightSet(COORD_INT(x), COORD_INT(y), 0x10);
    right_code = Area_CellGetCode(COORD_INT(x), COORD_INT(y));
    SELF(Actor)->args[1] |= right_code << 8;
    Area_CellSetCode(COORD_INT(x), COORD_INT(y), 0x11);
    SELF(Actor)->direction = FACING_RIGHT;
    Area_MoveActorRoute(g_ScriptState, 3);
    g_ScriptState->steps = 2;
}

/* func_801F3BA0 */
MATCH static void Area_BlockDropColumn(s32 x, s32 y) {
    s32 column;
    s32 row;
    s32 row_integer;

    row_integer = FIX_INT(y);
    column      = FIX_INT(x) + 1;
    row         = row_integer;
    Area_HeightSet(column, row, 0);
    Area_CellSetCode(column, row, (u8)(SELF(Actor)->args[0] >> 8));
    row++;
    Area_HeightSet(column, row, 0);
    Area_CellSetCode(column, row, (u8)(SELF(Actor)->args[1] >> 8));
    SELF(Actor)->args[0] <<= 8;
    SELF(Actor)->args[1] <<= 8;
}

/* func_801F3C4C */
MATCH static void Area_BlockRestore(s32 x, s32 y) {
    s32 column;
    s32 row;
    u8  i;

    i      = 0;
    column = FIX_INT(x);
    row    = FIX_INT(y);
    do {
        Area_HeightSet(column + i, row, 0);
        Area_CellSetCode(column + i, row, (SELF(Actor)->args[0] >> (i * 8)) & BYTE_MASK);
        Area_HeightSet(column + i, row + 1, 0);
        Area_CellSetCode(column + i, row + 1, (SELF(Actor)->args[1] >> (i * 8)) & BYTE_MASK);
        i++;
    } while (i < 2);
}

MATCH static void func_801F3D24(void) {
    func_801F431C();
}

/* func_801F3D44 */
MATCH static bool Area_IsPartyInRect(void) {
    u8  i;
    s32 rect_index;

    rect_index = g_SceneEventState.step != 0;
    for (i = 0; i < g_Game.party_size; i++) {
        if ((u16)(COORD_INT(g_Game.members[i].pos.x) - D_801F510C[rect_index].x) < D_801F510C[rect_index].w) {
            if ((u16)(COORD_INT(g_Game.members[i].pos.y) - D_801F510C[rect_index].y) < D_801F510C[rect_index].h) {
                return true;
            }
        }
    }
    return false;
}

MATCH u8 func_801F3E14(u8 x, u8 y) {
    s32 i;
    /* FAKE: retail addresses the scene flags (g_SceneEventFlags) from the mode byte. */
    u8* mode;

    for (i = 0; i < 4; i++) {
        if (x == D_801F5114[i].x && y == D_801F5114[i].y && (D_801F5114[i].facing & 0xF) == g_Game.members[0].facing) {
            break;
        }
    }
    if (i == 4) {
        return 0;
    }
    Game_SetScriptActive();
    mode                   = &g_SceneEventState.mode;
    *mode                  = 15;
    g_SceneEventState.step = D_801F5114[i].step;
    if (Area_IsPartyInRect() & BYTE_MASK) {
        g_SceneEventState.step = 10;
    } else {
        SYS_ToggleFlag(mode + 0x63D, D_801F5114[i].flag);
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
    }
    return 1;
}

#include "menu/save_data.h"

MATCH void func_801F3F34(void) {
    switch (g_SceneEventState.step) {
        case 0:
            g_ScriptVars[3]              = 1;
            g_SaveData.scene_event_timer = 16;
            g_SceneEventState.step       = 1;
            D_801F5071                   = 0;
            break;

        case 1:
            if (--g_SaveData.scene_event_timer < 4) {
                g_ScriptVars[3]        = 0;
                g_SceneEventState.step = 2;
            }
            break;

        case 2:
            if (--g_SaveData.scene_event_timer == 0) {
                SYS_ClearFlag(g_SaveData.scene_event_flags, 0x24);
                D_801F5071 = -1;
                Game_ClearScriptActive();
                g_SceneEventState.mode = SCENE_EVENT_NONE;
                g_SceneEventState.step = 0;
            }
            break;

        case 10:
            MESSAGE_START_WAIT(MSG_AREA052_CONVEYOR_WARNING);
            g_SceneEventState.step = 11;
            break;

        case 11:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_SceneEventState.mode = SCENE_EVENT_NONE;
                g_SceneEventState.step = 0;
            }
            break;

        case 20:
            g_ScriptVars[3]              = 10;
            g_SaveData.scene_event_timer = 16;
            D_801F5071                   = 0;
            g_SceneEventState.step       = 21;
            break;

        case 21:
            if (--g_SaveData.scene_event_timer < 4) {
                g_ScriptVars[3]        = 0;
                g_SceneEventState.step = 22;
            }
            break;

        case 22:
            if (--g_SaveData.scene_event_timer == 0) {
                SYS_ClearFlag(g_SaveData.scene_event_flags, 0x26);
                D_801F5071 = -1;
                Game_ClearScriptActive();
                g_SceneEventState.mode = SCENE_EVENT_NONE;
                g_SceneEventState.step = 0;
            }
            break;

        case 40:
            g_ScriptVars[3]              = 20;
            g_SaveData.scene_event_timer = 16;
            D_801F5071                   = 0;
            g_SceneEventState.step       = 41;
            break;

        case 41:
            if (--g_SaveData.scene_event_timer < 4) {
                g_ScriptVars[3]        = 0;
                g_SceneEventState.step = 42;
            }
            break;

        case 42:
            if (--g_SaveData.scene_event_timer == 0) {
                SYS_ClearFlag(g_SaveData.scene_event_flags, 0x25);
                D_801F5071 = -1;
                Game_ClearScriptActive();
                g_SceneEventState.mode = SCENE_EVENT_NONE;
                g_SceneEventState.step = 0;
            }
            break;

        case 45:
            g_ScriptVars[3]        = 0;
            g_SceneEventState.step = 46;
            break;

        case 46:
            if (g_ScriptVars[3] == 30) {
                func_801F3D24();
                g_SceneEventState.step = 47;
            }
            break;

        case 47:
            if (g_ScriptVars[3] == 40) {
                Area_HeightSet(134, 17, 0);
                Area_CellSetCode(134, 17, 0);
                Area_HeightSet(134, 18, 0);
                Area_CellSetCode(134, 18, 0);
                Area_HeightSet(135, 17, 0);
                Area_CellSetCode(135, 17, 16);
                Area_HeightSet(135, 18, 0);
                Area_CellSetCode(135, 18, 16);
                g_SaveData.scene_event_timer = 10;
                g_SceneEventState.step       = 41;
            }
            break;
    }
}

/* func_801F4268 */
MATCH static void Area_ClearSceneFlag37(void) {
    SYS_ClearFlag(g_SceneEventFlags, 37U);
}

MATCH static void func_801F4290(void) {
    s32           actor_slot;
    SpawnedActor* slot;

    actor_slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (actor_slot == GAME_NONE) {
        return;
    }
    slot               = &g_SpawnedActors[actor_slot];
    slot->header.flags = ACTOR_FLAG_IN_USE;
    slot->type         = 0x48;
    slot->pos.x.fixed  = TO_COORD(136);
    slot->pos.y.fixed  = TO_COORD(17);
    /* kept: retail reads the sampled height as an int, with no halfword extension. */
    {
        Coord sample_x = {slot->pos.x.fixed};
        Coord sample_y = {TO_COORD(17)};

        slot->pos.z.fixed = ((s32 (*)(s32, s32))Area_HeightSample)(sample_x.fixed, sample_y.fixed) << 8;
    }
    slot->link = 8;
}

MATCH static void func_801F431C(void) {
    s32           actor_slot;
    SpawnedActor* slot;

    actor_slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (actor_slot == GAME_NONE) {
        return;
    }
    slot               = &g_SpawnedActors[actor_slot];
    slot->header.flags = ACTOR_FLAG_IN_USE;
    slot->pos.x.fixed  = TO_COORD(137);
    slot->type         = 0x48;
    slot->pos.y.fixed  = TO_COORD(17) + COORD_HALF;
    /* kept: retail reads the sampled height as an int, with no halfword extension. */
    {
        Coord sample_x = {slot->pos.x.fixed};
        Coord sample_y = {TO_COORD(17) + COORD_HALF};

        slot->pos.z.fixed = ((s32 (*)(s32, s32))Area_HeightSample)(sample_x.fixed, sample_y.fixed) << 8;
    }
    slot->link = 16;
}

/* func_801F43B0 */
MATCH static void Area_BlockShiftXBack(void) {
    Coord x;
    Coord y;

    Area_GetCursor(&x.fixed, &y.fixed);
    Area_HeightSet(--COORD_INT(x), COORD_INT(y), 0x10);
    SELF(Actor)->args[0] |= (u8)Area_CellGetCode(COORD_INT(x), COORD_INT(y));
    Area_CellSetCode(COORD_INT(x), COORD_INT(y), 0x11);
    Area_HeightSet(COORD_INT(x), ++COORD_INT(y), 0x10);
    SELF(Actor)->args[1] |= (u8)Area_CellGetCode(COORD_INT(x), COORD_INT(y));
    Area_CellSetCode(COORD_INT(x), COORD_INT(y), 0x11);
    SELF(Actor)->direction = FACING_LEFT;
    Area_MoveActorRoute(g_ScriptState, 7);
    g_ScriptState->steps = 2;
}

Callback g_AreaModeHandlers[] = {
    func_801F2D08,
    Area_EffectBurstRun,
    Area_EffectRowsEnd,
};
