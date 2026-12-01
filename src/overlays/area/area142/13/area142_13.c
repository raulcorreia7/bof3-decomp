/* area142: one source file; the bytes show no boundary inside this image. */
#include "area142_13.h"

static void func_801F2CB0(s32 timer);

MATCH s32 func_801F2C04(void) {
    SYS_DISPATCH_BYTE(D_801F3554, SELF(Actor)->header.step);
    func_801F2CB0(SELF(Actor)->timer);
}

/* Clears the effect timer and advances to the next step. */
/* func_801F2C60 */
MATCH void Effect_ClearTimerNextStep(void) {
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

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256), NULL);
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

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256), NULL);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(DR_MODE));
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3414 */
MATCH static void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(g_AreaSubStepHandlers, SELF(Actor)->work[1]);
}

MATCH void func_801F3458(void) {
    if (g_ScriptVars[0] != 1) {
        if (g_GameStateIndex == GAME_REQUEST_BATTLE) {
            SELF(Actor)->header.flags |= ACTOR_FLAG_HIDDEN;
            SELF(Actor)->work[1] = 1;
        }
        g_ScriptState->cursor -= 2;
    }
}

MATCH void func_801F34D0(void) {
    if (g_GameStateIndex != GAME_REQUEST_BATTLE) {
        SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
        Script_Select(SELF(Actor)->direction);
        SELF(Actor)->work[1] = 0;
    }
    g_ScriptState->cursor -= 2;
}

Callback D_801F3554[2] = {Effect_ClearTimerNextStep, func_801F2C90};

s8 D_801F355C[1568] = {
    1,    -1,   1,    2,    87,   38,  -115, 0,    0,    37,   -128, 50,   0,    4,   3,    0,    87,   39,   -115, 0,    0,    37,   -128, 50,   0,    4,   3,    0,    87,   40,   -115, 0,
    0,    37,   -128, 50,   0,    4,   3,    0,    87,   41,   -115, 0,    0,    37,  -128, 50,   0,    4,    3,    0,    67,   34,   -114, 0,    0,    35,  -128, 23,   0,    4,    3,    0,
    67,   35,   -114, 0,    0,    35,  -128, 23,   0,    4,    3,    0,    67,   36,  -114, 0,    0,    35,   -128, 23,   0,    4,    3,    0,    67,   37,  -114, 0,    0,    35,   -128, 23,
    0,    4,    3,    0,    31,   22,  -114, 0,    0,    71,   -128, 35,   0,    4,   3,    0,    31,   23,   -114, 0,    0,    71,   -128, 35,   0,    4,   3,    0,    31,   24,   -114, 0,
    0,    71,   -128, 35,   0,    4,   3,    0,    31,   25,   -114, 0,    0,    71,  -128, 35,   0,    4,    3,    0,    87,   66,   -114, 0,    0,    18,  -128, 39,   0,    4,    7,    0,
    87,   67,   -114, 0,    0,    18,  -128, 39,   0,    4,    7,    0,    87,   68,  -114, 0,    0,    18,   -128, 39,   0,    4,    7,    0,    87,   69,  -114, 0,    0,    18,   -128, 39,
    0,    4,    7,    0,    19,   38,  -114, 0,    -128, 88,   0,    65,   0,    4,   1,    0,    19,   39,   -114, 0,    -128, 88,   0,    65,   0,    4,   1,    0,    19,   40,   -114, 0,
    -128, 88,   0,    65,   0,    4,   1,    0,    19,   41,   -114, 0,    -128, 88,  0,    65,   0,    4,    1,    0,    15,   66,   -114, 0,    0,    78,  -128, 67,   0,    4,    7,    0,
    15,   67,   -114, 0,    0,    78,  -128, 67,   0,    4,    7,    0,    15,   68,  -114, 0,    0,    78,   -128, 67,   0,    4,    7,    0,    15,   69,  -114, 0,    0,    78,   -128, 67,
    0,    4,    7,    0,    79,   66,  -114, 0,    0,    19,   -128, 67,   0,    4,   3,    0,    79,   67,   -114, 0,    0,    19,   -128, 67,   0,    4,   3,    0,    79,   68,   -114, 0,
    0,    19,   -128, 67,   0,    4,   3,    0,    79,   69,   -114, 0,    0,    19,  -128, 67,   0,    4,    3,    0,    59,   62,   -114, 0,    0,    15,  -128, 19,   0,    4,    3,    0,
    59,   63,   -114, 0,    0,    15,  -128, 19,   0,    4,    3,    0,    59,   64,  -114, 0,    0,    15,   -128, 19,   0,    4,    3,    0,    59,   65,  -114, 0,    0,    15,   -128, 19,
    0,    4,    3,    0,    11,   18,  -114, 0,    0,    58,   -128, 63,   0,    4,   7,    0,    11,   19,   -114, 0,    0,    58,   -128, 63,   0,    4,   7,    0,    11,   20,   -114, 0,
    0,    58,   -128, 63,   0,    4,   7,    0,    11,   21,   -114, 0,    0,    58,  -128, 63,   0,    4,    7,    0,    11,   58,   -114, 0,    -128, 88,  0,    14,   0,    4,    5,    0,
    11,   59,   -114, 0,    -128, 88,  0,    14,   0,    4,    5,    0,    11,   60,  -114, 0,    -128, 88,   0,    14,   0,    4,    5,    0,    11,   61,  -114, 0,    -128, 88,   0,    14,
    0,    4,    5,    0,    87,   10,  -114, 0,    -128, 12,   0,    57,   0,    4,   1,    0,    87,   11,   -114, 0,    -128, 12,   0,    57,   0,    4,   1,    0,    87,   12,   -114, 0,
    -128, 12,   0,    57,   0,    4,   1,    0,    87,   13,   -114, 0,    -128, 12,  0,    57,   0,    4,    1,    0,    79,   10,   -114, 0,    0,    35,  -128, 55,   0,    4,    3,    0,
    79,   11,   -114, 0,    0,    35,  -128, 55,   0,    4,    3,    0,    79,   12,  -114, 0,    0,    35,   -128, 55,   0,    4,    3,    0,    79,   13,  -114, 0,    0,    35,   -128, 55,
    0,    4,    3,    0,    31,   54,  -114, 0,    0,    78,   -128, 11,   0,    4,   7,    0,    31,   55,   -114, 0,    0,    78,   -128, 11,   0,    4,   7,    0,    31,   56,   -114, 0,
    0,    78,   -128, 11,   0,    4,   7,    0,    31,   57,   -114, 0,    0,    78,  -128, 11,   0,    4,    7,    0,    55,   10,   -114, 0,    0,    52,  -128, 39,   0,    4,    7,    0,
    55,   11,   -114, 0,    0,    52,  -128, 39,   0,    4,    7,    0,    55,   12,  -114, 0,    0,    52,   -128, 39,   0,    4,    7,    0,    55,   13,  -114, 0,    0,    52,   -128, 39,
    0,    4,    7,    0,    53,   38,  -114, 0,    0,    59,   -128, 11,   0,    4,   3,    0,    53,   39,   -114, 0,    0,    59,   -128, 11,   0,    4,   3,    0,    53,   40,   -114, 0,
    0,    59,   -128, 11,   0,    4,   3,    0,    53,   41,   -114, 0,    0,    59,  -128, 11,   0,    4,    3,    0,    -16,  0,    14,   -16,  8,    1,   -15,  2,    28,   101,  2,    3,
    3,    5,    20,   5,    25,   4,   2,    0,    64,   0,    0,    1,    1,    -2,  -2,   -16,  8,    2,    -15,  2,    29,   99,   6,    3,    3,    5,   74,   5,    11,   4,    2,    0,
    64,   0,    0,    2,    1,    -2,  -2,   -16,  8,    3,    -15,  2,    30,   99,  7,    3,    3,    5,    49,   5,    39,   4,    2,    0,    -63,  0,   0,    3,    1,    -2,   -15,  2,
    31,   3,    2,    113,  0,    2,   2,    5,    35,   5,    39,   4,    2,    0,   -64,  -1,   -1,   4,    112,  1,    -6,   1,    1,    5,    36,   5,   39,   4,    2,    0,    73,   -1,
    -1,   5,    0,    -2,   -2,   -2,  -32,  24,   0,    0,    0,    0,    33,   -32, 24,   1,    88,   1,    39,   82,   -32,  24,   1,    56,   1,    11,  82,   -1,   -1,   0,    0,    0,
    -96,  0,    -64,  5,    5,    5,   0,    10,   0,    -34,  0,    -29,  1,    95,  14,   103,  0,    0,    -29,  2,    -28,  84,   88,   100,  83,   -28, 83,   99,   83,   -28,  83,   2,
    -8,   2,    -29,  3,    -120, -51, -96,  0,    -26,  0,    0,    0,    -64,  5,   5,    5,    0,    -95,  1,    100,  83,   -28,  83,   99,   83,   -28, 83,   2,    -8,   2,    -29,  5,
    42,   98,   83,   -28,  83,   95,  -29,  6,    -94,  -95,  3,    98,   83,   -28, 83,   -120, -51,  -96,  0,    -26,  -64,  5,    5,    5,    0,    -95, 1,    -121, -108, 5,    35,   -97,
    -95,  2,    -110, 0,    40,   -97, 100,  83,   -28,  83,   99,   83,   -28,  83,  -95,  3,    98,   83,   -28,  83,   -95,  4,    98,   83,   95,   95,  -28,  83,   -29,  10,   42,   -94,
    -95,  6,    14,   17,   0,    0,   -29,  12,   95,   95,   -94,  -95,  8,    82,  -110, 0,    40,   -97,  -94,  -29,  13,   -95,  10,   -111, 0,    40,  -97,  -95,  11,   -56,  7,    -126,
    -120, -51,  -94,  -26,  -64,  5,   5,    5,    0,    -95,  21,   -29,  14,   -94, 80,   44,   44,   -29,  15,   95,   95,   14,   7,    0,    0,    -3,  -29,  16,   14,   8,    0,    0,
    -3,   -29,  17,   -94,  -95,  24,  14,   7,    0,    0,    -3,   -29,  19,   88,  -28,  -94,  -29,  20,   -95,  27,   14,   20,   0,    0,    83,   14,  1,    0,    0,    83,   14,   21,
    0,    0,    83,   14,   1,    0,   0,    83,   2,    -20,  1,    95,   -29,  21,  -94,  -95,  29,   -111, 0,    40,   -95,  30,   14,   5,    0,    1,   74,   40,   -28,  -56,  7,    -126,
    -39,  95,   95,   -69,  0,    3,   100,  32,   14,   19,   1,    0,    -29,  23,  -71,  0,    3,    -94,  -120, -51,  -26,  0,    0,    0,    -95,  31,  -121, -94,  -1,   0,    0,    0,
    -72,  56,   31,   -128, -68,  56,  31,   -128, -24,  56,   31,   -128, 16,   57,  31,   -128, 96,   57,   31,   -128, -44,  57,   31,   -128, 1,    7,   0,    0,    1,    7,    1,    0,
    1,    7,    2,    0,    49,   7,   3,    0,    24,   -94,  -95,  0,    -17,  0,   0,    0,    -96,  0,    13,   0,    0,    0,    0,    -126, 72,   13,  78,   0,    11,   -128, -125, -29,
    4,    -108, 5,    35,   -97,  -94, -95,  2,    -111, 0,    40,   -97,  -94,  -95, 0,    -17,  -96,  0,    13,   0,    0,    0,    0,    -126, 72,   -94, 13,   52,   0,    39,   -128, -125,
    -108, 5,    35,   -97,  95,   95,  -29,  7,    -94,  -110, 0,    40,   -97,  100, 83,   -28,  83,   99,   83,   -28,  83,   -29,  8,    95,   95,   -94, 98,   83,   -28,  83,   -29,  9,
    -94,  98,   83,   95,   95,   -28, 83,   -95,  4,    98,   83,   95,   95,   -28, 83,   -95,  5,    100,  83,   -28,  83,   99,   83,   -28,  83,   2,   -8,   1,    -29,  11,   -107, 0,
    40,   14,   96,   0,    0,    -3,  95,   95,   -94,  -95,  7,    -28,  -95,  9,   100,  83,   -28,  83,   99,   83,   -28,  83,   -39,  76,   -94,  75,  -94,  -95,  12,   14,   86,   0,
    0,    -72,  0,    0,    100,  16,  95,   95,   -28,  98,   83,   -28,  83,   -96, 0,    -17,  72,   -95,  21,   13,   44,   -128, 39,   -128, -95,  23,  100,  83,   -28,  83,   99,   83,
    -28,  83,   95,   95,   -29,  18,  100,  83,   -28,  83,   99,   83,   -28,  83,  2,    -8,   1,    -94,  -95,  25,   100,  83,   -28,  83,   99,   83,  -28,  83,   2,    -8,   3,    -95,
    26,   83,   97,   83,   -94,  -95, 28,   98,   83,   95,   -94,  100,  83,   -28, 83,   99,   83,   -28,  83,   98,   83,   95,   95,   -94,  -29,  22,  -95,  32,   -111, 0,    40,   -97,
    -96,  0,    -1,   0,    -12,  57,  31,   -128, -8,   57,   31,   -128, -4,   57,  31,   -128, 0,    58,   31,   -128, 4,    58,   31,   -128, 12,   58,  31,   -128, 44,   58,   31,   -128,
    -84,  58,   31,   -128, 13,   35,  -128, 39,   0,    -125, -96,  21,   -24,  2,   -95,  22,   47,   44,   -17,  0,    32,   59,   31,   -128, 20,   52,  31,   -128, 48,   56,   31,   -128,
    0,    0,    0,    0,    52,   59,  31,   -128, 0,    0,    0,    0,    -36,  57,  31,   -128, 0,    59,   31,   -128, 16,   59,   31,   -128, 48,   59,  31,   -128, 96,   53,   31,   -128,
    0,    0,    0,    0,    0,    0,   0,    0,    0,    0,    0,    0,    59,   0,   0,    0,    0,    0,    0,    0,    0,    0,    0,    0,    52,   59,  31,   -128, 0,    0,    0,    0};

Callback g_AreaSubStepHandlers[2] = {func_801F3458, func_801F34D0};
