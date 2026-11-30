/* The flock of birds and the world map clouds shared by the area overlays. */
#include "area121_14.h"

#include "shared/Area_DrawHUDBanner.h"

/* func_801F418C */
MATCH void Area_RunMode_801F418C(void) {
    SYS_DISPATCH_BYTE(D_801F6870, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Actor_SpawnFlock.h"

#include "overlays/area/shared/Actor_StartFlying.h"

#include "overlays/area/shared/Actor_Fly.h"

/* func_801F45E0 */
MATCH void Area_RunMode_801F45E0(void) {
    SYS_DISPATCH_BYTE(D_801F6894, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Area_StartCellActor.h"

MATCH void func_801F4624(void) {
    AREA_START_CELL_ACTOR(D_801F64E8, D_801F64E9);
}

#include "overlays/area/shared/Area_StepStreamSetDrawMode.h"

#include "overlays/area/shared/world_cloud.h"

#define WORLD_CLOUD_BRIGHT_PART_WORD ((0xBB28u << 16) | 0xA100u)
#define WORLD_CLOUD_DIM_PART_WORD    ((0xBB50u << 16) | 0x9100u)

MATCH void func_801F477C(void) {
    POLY_FT4* prim;
    SVECTOR*  quad;
    SVECTOR*  q1;
    SVECTOR*  q2;
    SVECTOR*  q3;
    long      depth;
    long      flag;
    s32       width;
    s32       base_size;
    s32       size;
    s32       x_high;
    s32       y_high;

    if (SELF(Actor)->header.step == 0) {
        COORD_INT(SELF(Actor)->pos.y) += g_FrameCount & 0xF;
        SELF(Actor)->header.step++;
    }
    if ((g_AreaDrawFlags & AREA_DRAW_CELL_LAYERS) == 0) {
        return;
    }

    width = SELF(Actor)->param.cloud_layer - 2;
    SELF(Actor)->pos.y.fixed += 0x800 + (width << 10);
    if (g_AreaMapBundle.height + 8 < COORD_INT(SELF(Actor)->pos.y)) {
        COORD_INT(SELF(Actor)->pos.y) = -8;
    }

    if (abs(g_AreaCamera.scroll_x.part.integer - COORD_INT(SELF(Actor)->pos.x)) >= WORLDMAP_CLOUD_DRAW_RANGE &&
        abs(g_AreaCamera.scroll_y.part.integer - COORD_INT(SELF(Actor)->pos.y)) >= WORLDMAP_CLOUD_DRAW_RANGE) {
        return;
    }

    prim   = (POLY_FT4*)g_GfxPrimCursor;
    x_high = (SELF(Actor)->pos.x.fixed >> 9) - (AREA_CELL_ORIGIN - AREA_CELL_HALF);
    y_high = (SELF(Actor)->pos.y.fixed >> 9) - (AREA_CELL_ORIGIN - AREA_CELL_HALF);
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    quad      = g_ScratchPadVectors;
    q1        = quad + 1;
    q2        = quad + 2;
    q3        = quad + 3;
    base_size = (2 - width) << 8;
    size      = base_size;
    setVector(quad, x_high - size, y_high - size, 0);
    setVector(q1, x_high + size, y_high - size, 0);
    setVector(q2, x_high - size, y_high + size, 0);
    setVector(q3, x_high + size, y_high + size, 0);
    RotTransPers4(quad, q1, q2, q3, (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3, &depth, &flag);
    Area_ApplyTileToQuad(width | WORLD_CLOUD_BRIGHT_PART_WORD, prim, 1);
    GFX_AddPrim(GFX_LAYER_SCENE_BACK, sizeof(POLY_FT4));

    prim = (POLY_FT4*)g_GfxPrimCursor;
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    size = base_size + abs(0xF - (g_FrameCount & 0x1F));
    setVector(quad, x_high - size, y_high - size, WORLD_CLOUD_DEPTH);
    setVector(q1, x_high + size, y_high - size, WORLD_CLOUD_DEPTH);
    setVector(q2, x_high - size, y_high + size, WORLD_CLOUD_DEPTH);
    setVector(q3, x_high + size, y_high + size, WORLD_CLOUD_DEPTH);
    RotTransPers4(quad, q1, q2, q3, (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3, &depth, &flag);
    Area_ApplyTileToQuad(width | WORLD_CLOUD_DIM_PART_WORD, prim, 1);
    GFX_AddPrim(4, sizeof(POLY_FT4));
}
