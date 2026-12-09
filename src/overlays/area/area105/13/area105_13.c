/* area105: one source file; the bytes show no boundary inside this image. */
#include "area105_13.h"

static void func_801F2D9C(s32 phase);

/* func_801F2C04 */
#include "overlays/area/shared/Area_RunStep.inc.c"

MATCH void func_801F2C48(void) {
    if (SCENARIO_PROGRESS == 0x20C) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
        SELF(Actor)->header.step++;
    }
}

MATCH void func_801F2C94(void) {
    if (g_AreaSceneMode == 1) {
        SELF(Actor)->header.step += 1;
        func_801F2D9C(0);
    }
}

MATCH void func_801F2CDC(void) {
    if (g_AreaSceneMode == 2) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
        SELF(Actor)->header.step++;
    }
    func_801F2D9C(0);
}

MATCH void func_801F2D38(void) {
    SELF(Actor)->timer++;
    if (g_AreaSceneMode == 0) {
        Actor_Clear();
    }
    func_801F2D9C(SELF(Actor)->timer);
}

/* Draws the three cell-row quads: the texture window, a semi-transparent quad a row, and the
 * final 0x100-wide window. */
MATCH static void func_801F2D9C(s32 phase) {
    POLY_FT4* prim;
    RECT*     tw;
    s32       depth;
    s32       flag;
    s32       i;
    s32       x;
    s32       y;
    SVECTOR*  corner;

    tw = GFX_CURSOR(RECT);
    g_GfxPrimCursor += sizeof(RECT);
    tw->x = 0x60;
    tw->y = 0x10;
    tw->h = 0x10;
    tw->w = 0x10;
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 704, 256), tw);
    GFX_AddPrim(GFX_LAYER_SCENE_BACK, sizeof(DR_MODE));

    corner = g_ScratchPadVectors;
    for (i = 0; i < 3; i++) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        PSX_SET_SEMI_TRANSPARENT(prim);
        prim->tpage  = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_QUARTER, 704, 256);
        prim->clut   = getClut(96, 483);
        corner[0].vx = corner[2].vx = x = (phase * 4 + ((g_Area105CellRows[i].x - 0x80) << 7)) - 0x40;
        corner[1].vx                    = corner[3].vx =
            (phase * 4 + ((g_Area105CellRows[i].x + g_Area105CellRows[i].w - 0x81) << 7)) + 0x40;
        corner[0].vy = corner[1].vy = y = (phase * 4 + ((g_Area105CellRows[i].y - 0x80) << 7)) - 0x40;
        corner[2].vy                    = corner[3].vy =
            (phase * 4 + ((g_Area105CellRows[i].y + g_Area105CellRows[i].h - 0x81) << 7)) + 0x40;
        corner[0].vz = corner[1].vz = corner[2].vz = corner[3].vz = phase * 6 - 0x380;
        if (i == 2) {
            corner[0].vx = x + (phase << 3);
            corner[0].vy = y + (phase << 3);
        }
        setUV4(prim, 0, 0, (g_Area105CellRows[i].w << 4) - 1, 0, 0, (g_Area105CellRows[i].h << 4) - 1,
               (g_Area105CellRows[i].w << 4) - 1, (g_Area105CellRows[i].h << 4) - 1);
        PSX_SET_NEUTRAL_RGB(prim);
        RotTransPers4(corner, &corner[1], &corner[2], &corner[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2,
                      (s32*)&prim->x3, &depth, &flag);
        GFX_AddPrim(GFX_LAYER_SCENE_BACK, sizeof(POLY_FT4));
    }

    tw = GFX_CURSOR(RECT);
    g_GfxPrimCursor += sizeof(RECT);
    tw->x = 0;
    tw->y = 0;
    tw->h = 0x100;
    tw->w = 0x100;
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 704, 256), tw);
    GFX_AddPrim(GFX_LAYER_SCENE_BACK, sizeof(DR_MODE));
}

/* func_801F3140 */
MATCH static void Area_StartGeneFoundEvent(void) {
    Scene_StartEvent(0x2C, 0);
    g_SaveData.scene_event.selection = 9;
}

MATCH void func_801F3180(void) {
    s8* state;

    state = &g_SaveData.scene_event.step;
    switch (*state) {
        case 0:
            MESSAGE_START_WAIT(MSG_AREA105_TIDE_BLOCKS_PATH);
            *state = 1;
            return;
        case 1:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                *state                      = 0;
            }
            return;
    }
}

MATCH s32 func_801F3210(s32 x, s32 y) {
    u32 facing;

    if (g_ScenarioState.scenario_id < SCENARIO_JUNK_TOWN) {
        if (g_GameCellType == 0) {
            facing                      = g_Game.members[0].facing;
            g_ScratchPad.cells.bytes[0] = g_Game.members[0].facing;
            if (facing >= 2U) {
                if (facing != FACING_UP_RIGHT) {
                    if (FIX_INT(y) >= 30) {
                        Scene_StartEvent(0x3D, 0);
                        return 1;
                    }
                    return 0;
                }
                return 0;
            }
        }
        return 0;
    }
    return 0;
}

MATCH void func_801F32B0(void) {
    if (g_GameLastAreaId == AREA_ID_RHAPALA_WORLD_MAP) {
        if (g_GameCellType == 0) {
            SYS_SetFlag(g_SaveData.scene_event_flags, 79);
        }
        if (g_GameCellType == 1) {
            SYS_ClearFlag(g_SaveData.scene_event_flags, 79);
        }
    }
}

/* D_801F3320 */
GuestCallback g_AreaStepHandlers[4] = {GUEST_CELL(func_801F2C48), GUEST_CELL(func_801F2C94), GUEST_CELL(func_801F2CDC),
                                       GUEST_CELL(func_801F2D38)};
