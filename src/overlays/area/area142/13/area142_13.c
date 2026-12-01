/* area142: one source file; the bytes show no boundary inside this image. */
#include "area142_13.h"

static void func_801F2CB0(s32 timer);

MATCH s32 func_801F2C04(void) {
    SYS_DISPATCH_BYTE(D_801F3554, SELF(Actor)->header.step);
    func_801F2CB0(SELF(Actor)->timer);
}

/* Clears the effect timer and advances to the next step. */
/* func_801F2C60 */
MATCH static void Effect_ClearTimerNextStep(void) {
    SELF(Actor)->timer = 0;
    SELF(Actor)->header.step += 1;
}

MATCH void func_801F2C90(void) {
    SELF(Actor)->timer += 2;
}

/* The area's spiral backdrop: sixteen wedge-and-band steps turn with the actor timer, behind the scene. */
MATCH static void func_801F2CB0(s32 timer) {
    typedef struct {
        POLY_G3 wedge;
        POLY_G4 inner_band;
        POLY_G4 outer_band;
    } SpiralSlice;

    register SpiralSlice* slice;
    s32                   mode;
    s32                   i;
    s32                   angle;
    s32                   next_angle;
    /* FAKE: The outer angle needs s1 to preserve the retail loop's saved-register allocation. */
    FAKE_REG(s32, outer_angle, "s1");
    register s32 rim_y;
    s32          shade;
    s32          color;

    if ((g_AreaDrawFlags & AREA_DRAW_CELL_LAYERS) == 0) {
        return;
    }

    mode = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_BACKDROP, mode);

    i = 0;
    do {
        slice = GFX_CURSOR(SpiralSlice);
        SetPolyG3(&slice->wedge);
        SetPolyG4(&slice->inner_band);
        SetPolyG4(&slice->outer_band);

        /* Each rim point is shared: the wedge's corner is the band's, the band's is the outer's. */
        setXY0(&slice->wedge, SCREEN_HALF_WIDTH, SCREEN_HALF_HEIGHT);
        slice->wedge.x1 = slice->inner_band.x0 = SCREEN_HALF_WIDTH + (rcos(i << 8) >> 4) / 3;
        slice->wedge.y1 = slice->inner_band.y0 = SCREEN_HALF_HEIGHT + (rsin(i << 8) >> 5) / 3;
        next_angle                             = (i + 1) << 8;
        slice->wedge.x2 = slice->inner_band.x1 = SCREEN_HALF_WIDTH + (rcos(next_angle) >> 4) / 3;
        slice->wedge.y2 = slice->inner_band.y1 = SCREEN_HALF_HEIGHT + (rsin(next_angle) >> 5) / 3;
        slice->inner_band.x2 = slice->outer_band.x0 = SCREEN_HALF_WIDTH + (rcos(next_angle) >> 3) / 3;
        slice->inner_band.y2 = slice->outer_band.y0 = SCREEN_HALF_HEIGHT + (rsin(next_angle) >> 4) / 3;
        angle                                       = i << 8;
        outer_angle                                 = i + 2;
        outer_angle <<= 8;
        slice->inner_band.x3 = slice->outer_band.x1 = SCREEN_HALF_WIDTH + (rcos(outer_angle) >> 3) / 3;
        slice->inner_band.y3 = slice->outer_band.y1 = SCREEN_HALF_HEIGHT + (rsin(outer_angle) >> 4) / 3;
        slice->outer_band.x2                        = SCREEN_HALF_WIDTH + (rcos(outer_angle) >> 2) / 3;
        slice->outer_band.y2                        = SCREEN_HALF_HEIGHT + (rsin(outer_angle) >> 3) / 3;
        outer_angle                                 = i + 3;
        outer_angle <<= 8;
        i++;
        slice->outer_band.x3 = SCREEN_HALF_WIDTH + (rcos(outer_angle) >> 2) / 3;
        rim_y                = rsin(outer_angle);

        /* A blue wave turns with the timer, a red one half a turn against it; the rim colours go blue first. */
        shade           = (u32)abs(GFX_COLOR_NEUTRAL - timer) >> 1;
        slice->wedge.r0 = slice->wedge.g0 = slice->wedge.b0 = shade;
        slice->outer_band.r3 = slice->outer_band.g3 = slice->outer_band.b3 = shade;
        slice->outer_band.r2 = slice->outer_band.g2 = slice->outer_band.b2 = shade;
        slice->outer_band.y3                                               = SCREEN_HALF_HEIGHT + (rim_y >> 3) / 3;
        color                                                              = (u32)((rcos(angle + (timer << 4)) >> 6) + GFX_COLOR_NEUTRAL) >> 1;
        slice->outer_band.b0                                               = color;
        slice->inner_band.b2                                               = color;
        slice->inner_band.b0                                               = color;
        slice->wedge.b1                                                    = color;
        color                                                              = (u32)((rcos(next_angle + (timer << 4)) >> 6) + GFX_COLOR_NEUTRAL) >> 1;
        slice->outer_band.b1                                               = color;
        slice->inner_band.b3                                               = color;
        slice->inner_band.b1                                               = color;
        slice->wedge.b2                                                    = color;
        angle -= timer << 4;
        color                = (u32)((rcos(angle + ANGLE_180) >> 6) + GFX_COLOR_NEUTRAL) >> 1;
        slice->outer_band.r0 = color;
        slice->inner_band.r2 = color;
        slice->inner_band.r0 = color;
        slice->wedge.r1      = color;
        next_angle -= timer << 4;
        color                = (u32)((rcos(next_angle + ANGLE_180) >> 6) + GFX_COLOR_NEUTRAL) >> 1;
        slice->outer_band.r1 = color;
        slice->inner_band.r3 = color;
        slice->inner_band.r1 = color;
        slice->wedge.r2      = color;
        slice->wedge.g2      = 0;
        slice->wedge.g1      = 0;
        slice->inner_band.g1 = 0;
        slice->inner_band.g0 = 0;
        slice->inner_band.g3 = 0;
        slice->inner_band.g2 = 0;
        slice->outer_band.g1 = 0;
        slice->outer_band.g0 = 0;

        GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(POLY_G3));
        GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(POLY_G4));
        GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(POLY_G4));
    } while (i < 16);

    mode = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_BACKDROP, mode);
}

/* The scroll target's tile ring: a 16 by 16 grid of semi-transparent, shaded tiles. */
MATCH void func_801F3118(void) {
    TILE_1* tile;
    s32     fade;
    s32     i;
    s32     j;
    long    depth;
    long    flag;

    if (abs(g_AreaTargetCellX - COORD_INT(SELF(Actor)->pos.x)) + abs(g_AreaTargetCellY - COORD_INT(SELF(Actor)->pos.y)) >= 0x15) {
        return;
    }

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, (GetGraphType() == 1 || GetGraphType() == 2) ? 0x2A5 : 0xB5, NULL);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(DR_MODE));

    SELF(Actor)->timer += 2;

    for (i = 0; i < 16; i++) {
        fade = ~(SELF(Actor)->timer - (i << 4)) & BYTE_MASK;
        for (j = 0; j < 16; j++) {
            tile = GFX_CURSOR(TILE_1);
            SetTile1(tile);
            PSX_SET_SEMI_TRANSPARENT(tile);
            setRGB0(tile, fade, fade, fade);

            g_ScratchPadVectors[0].vx = (SELF(Actor)->pos.x.fixed >> 9) + (s16)((rsin((j << 8) + (u8)(g_FrameCount << 4) * D_801F355C[i & 1]) >> 6) * 3 - 0x4000);
            g_ScratchPadVectors[0].vy = (SELF(Actor)->pos.y.fixed >> 9) + (s16)((rcos((j << 8) + (u8)(g_FrameCount << 4) * D_801F355C[i & 1]) >> 6) * 3 - 0x4000);
            g_ScratchPadVectors[0].vz = -0x180 - ((u8)(SELF(Actor)->timer - (i << 4)) << 1);
            RotTransPers(g_ScratchPadVectors, (long*)&tile->x0, &depth, &flag);

            Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(TILE_1));
        }
    }

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, (GetGraphType() == 1 || GetGraphType() == 2) ? 0x2A5 : 0xB5, NULL);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(DR_MODE));
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3414 */
MATCH static void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(g_AreaSubStepHandlers, SELF(Actor)->work[1]);
}

MATCH static void func_801F3458(void) {
    if (g_ScriptVars[0] != 1) {
        if (g_GameStateIndex == GAME_REQUEST_BATTLE) {
            SELF(Actor)->header.flags |= ACTOR_FLAG_HIDDEN;
            SELF(Actor)->work[1] = 1;
        }
        g_ScriptState->cursor -= 2;
    }
}

MATCH static void func_801F34D0(void) {
    if (g_GameStateIndex != GAME_REQUEST_BATTLE) {
        SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
        Script_Select(SELF(Actor)->direction);
        SELF(Actor)->work[1] = 0;
    }
    g_ScriptState->cursor -= 2;
}
