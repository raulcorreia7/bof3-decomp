/* area121: code that recurs in other area overlays. */
#include "area121_14.h"
#include "area/map.h"
#include "scenario/state.h"

/* func_801F4B00 */
MATCH void Area_RunStepGauge(void) {
    (*g_AreaStepGaugeRoutines[SELF(Actor)->header.step])();
    Area_UpdateRunGauge();
}

#include "overlays/area/shared/Area_WalkByPad.h"

/* func_801F4B4C */
MATCH void Area_SteelBeachWalkLeaderByPad(s32 input) {
    AREA_WALK_BY_PAD(func_801F5268, Area_TestViewInput_801F55EC, func_801F50F4);
}

#include "overlays/area/shared/Actor_FacingToward.h"

MATCH u8 func_801F5028(s32 x, s32 y, u8 dir) {
    s32 tries;

    if (dir != 0xFF) {
        tries                  = 0;
        SELF(Actor)->direction = CALL_AS(s32 (*)(), Actor_FacingToward)();
        do {
            if (func_801B0E44() == 0 && Actor_FindInRange(x, y, 0) == -1) {
                break;
            }
            SELF(Actor)->direction = (SELF(Actor)->direction + 1) & 0x7;
            tries++;
        } while (tries < 8);
        if (tries < 8) {
            return 1;
        }
    }
    return 0;
}

#include "overlays/area/shared/Area_SteelBeachInteractStep.h"

MATCH void func_801F50F4(void) {
    AREA_STEEL_BEACH_INTERACT_STEP(func_801F5028);
}

#include "overlays/area/shared/Area_SteelBeachProbeStep.h"

MATCH bool func_801F5268(void) {
    AREA_STEEL_BEACH_PROBE_STEP(func_801F5028);
}

MATCH void func_801F5324(void) {
    u8     count;
    Actor* work;

    g_Game.current->u.field.mode.unsigned_value = 1;
    work                                        = SELF(Actor);
    count                                       = work->timer;
    if (count == 0) {
        Area_SteelBeachWalkLeaderStep();
    } else {
        work->timer = count - 1;
        Actor_MovementUpdate();
    }
}

#include "overlays/area/shared/Area_WalkStep.h"

/* func_801F5380 */
MATCH void Area_SteelBeachWalkLeaderStep(void) {
    AREA_WALK_STEP(Area_SteelBeachWalkLeaderByPad);
}

#include "overlays/area/shared/Game_RequestMenuOnInput.h"

/* func_801F55EC */
MATCH bool Area_TestViewInput_801F55EC(void) {
    if (g_Game.flags & 0x2000) {
        return 0;
    }
    if ((g_Game.input & g_InputMasks[WORLD_INPUT_VIEW]) == 0) {
        return 0;
    }
    g_GameStateIndex         = 4;
    SELF(Actor)->header.step = 0;
    return 1;
}

#include "overlays/area/shared/Actor_StopMoving.h"

#include "overlays/area/shared/Actor_TurnByPad.h"

#include "overlays/area/shared/Area_UpdatePanelRun.h"

#include "overlays/area/shared/Area_UpdateRunGauge.h"

/* func_801F5918 */
MATCH void Area_RunMode_801F5918(void) {
    SYS_DISPATCH_BYTE(D_801F64E8 + 0x3BC, SELF(Actor)->header.mode);
}

/* Appends one textured torch gauge bar to the primitive cursor. */
/* func_801F595C */
MATCH void Area_TorchGaugeDrawBar(s32 width, s32 palette) {
    POLY_FT4*       prim;
    TorchGaugeCells cells;

    prim  = (POLY_FT4*)g_GfxPrimCursor;
    cells = D_801F2C04;
    SetPolyFT4(prim);
    prim->tpage = getTPage(0, 0, 960, 0);
    prim->clut  = (cells.rows[(u8)palette].clut >> 4) | 0x7800;
    prim->x0    = 0xE4;
    prim->x1    = (u8)width + 0xE4;
    prim->y0    = 0x1D;
    prim->y1    = 0x1D;
    prim->x2    = prim->x0;
    prim->x3    = prim->x1;
    prim->y2    = prim->y0 + 0xA;
    prim->y3    = prim->y2;
    prim->u0    = cells.rows[(u8)palette].u;
    prim->u1    = prim->u0 + 4;
    prim->u2    = prim->u0;
    prim->u3    = prim->u1;
    prim->v0    = 0xD8;
    prim->v1    = 0xD8;
    setRGB0(prim, 0x80, 0x80, 0x80);
    prim->v2 = prim->v0 + 8;
    prim->v3 = prim->v2;
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, 0x28);
}

/* func_801F5AA0 */
MATCH void Area_TorchGaugeDrawSprite(s16 x, s16 y, u8 row) {
    SPRT* sprite;

    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 768, 256));
    sprite = GFX_CURSOR(SPRT);
    SetSprt(sprite);
    setWH(sprite, 0x50, 0x20);
    sprite->clut = WORLD_SPRITE_CLUT;
    setXY0(sprite, x, y);
    setUV0(sprite, 0, row * 0x20 + 0x78);
    setRGB0(sprite, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(SPRT));
}

#include "overlays/area/shared/Area_UpdateTorchGauge.h"

/* func_801F5B90 */
MATCH void Area_TorchGaugeUpdate(void) {
    AREA_UPDATE_TORCH_GAUGE(!(g_ScenarioState.flags_01 & SCENARIO_STATE_SCRIPT_ACTIVE), (g_Game.members[0].timer == 0), Area_TorchGaugeDrawSprite, Area_TorchGaugeDrawBar);
}

/* func_801F5C7C */
MATCH void Area_FollowLeaderDraw_801F5C7C(void) {
    SELF(Actor)->pos.x.fixed      = g_Game.members[0].pos.x.fixed;
    SELF(Actor)->pos.y.fixed      = g_Game.members[0].pos.y.fixed;
    COORD_INT(SELF(Actor)->pos.z) = COORD_INT(g_Game.members[0].pos.z);
    Actor_ProjectForDraw();
    Area_TorchGaugeUpdate();
}

#include "overlays/area/shared/Area_SpawnSpinEffect.h"

#include "overlays/area/shared/Area_EndTurn.h"

#include "overlays/area/shared/Area_StartTurn.h"

#include "overlays/area/shared/Area_UpdateTurn.h"

MATCH void func_801F6068(void) {
    u8 count;

    count = SELF(Actor)->unk_0A;
    if (count == 0) {
        SELF(Actor)->pos.x.fixed = g_Game.members[0].pos.x.fixed;
        SELF(Actor)->pos.y.fixed = g_Game.members[0].pos.y.fixed;
        SELF(Actor)->pos.z.fixed = g_Game.members[0].pos.z.fixed + TO_COORD(128);
        Area_DrawRisingGroundQuad(g_Self);
        SELF(Actor)->header.mode += 1;
        return;
    }
    SELF(Actor)->unk_0A = count - 1;
}

#include "overlays/area/shared/Area_DrawRisingGroundQuad.h"

/* func_801F60F4 */
MATCH void Area_DrawRisingGroundQuad(void* actor) {
    AREA_DRAW_RISING_GROUND_QUAD();
}

MATCH void func_801F6390(void) {
    s32      tpage;
    POLY_G4* poly;

    if (g_AreaSceneMode == 0) {
        return;
    }
    if (g_AreaSceneMode >= 3) {
        return;
    }
    if ((g_AreaDrawFlags & AREA_DRAW_CELL_LAYERS) == 0) {
        return;
    }
    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_BACKDROP, tpage);
    poly = (POLY_G4*)g_GfxPrimCursor;
    SetPolyG4(poly);
    SetSemiTrans(poly, 0);
    setXY4(poly, 0, 0, SCREEN_WIDTH, 0, 0, D_801F68B8[g_AreaSceneMode], SCREEN_WIDTH, D_801F68B8[g_AreaSceneMode]);
    poly->r1 = 0x48;
    poly->r0 = 0x48;
    poly->g1 = 0x38;
    poly->g0 = 0x38;
    poly->b1 = 0xFF;
    poly->b0 = 0xFF;
    poly->b3 = 0xFF;
    poly->b2 = 0xFF;
    poly->g3 = 0xFF;
    poly->g2 = 0xFF;
    poly->r3 = 0xFF;
    poly->r2 = 0xFF;
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(POLY_G4));
}
