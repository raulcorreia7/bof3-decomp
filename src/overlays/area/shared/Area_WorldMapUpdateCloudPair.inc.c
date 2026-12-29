#include "hooks/runtime.h"
#include "hooks/viewport.h"

/* Updates and draws the two-layer world map cloud pair (bright ground shadow + drifting cloud quad). */
/* func_801F4238 (area104), func_801F477C (area121) */
#define AREA_WORLDMAP_UPDATE_CLOUD_PAIR()                                                                       \
    POLY_FT4* prim;                                                                                             \
    SVECTOR*  quad;                                                                                             \
    SVECTOR*  q1;                                                                                               \
    SVECTOR*  q2;                                                                                               \
    SVECTOR*  q3;                                                                                               \
    s32       depth;                                                                                            \
    s32       flag;                                                                                             \
    s32       width;                                                                                            \
    s32       base_size;                                                                                        \
    s32       size;                                                                                             \
    s32       x_high;                                                                                           \
    s32       y_high;                                                                                           \
    if (SELF(Actor)->header.step == 0) {                                                                        \
        COORD_INT(SELF(Actor)->pos.y) += g_FrameCount & 0xF;                                                    \
        SELF(Actor)->header.step++;                                                                             \
    }                                                                                                           \
    if ((g_AreaDrawFlags & AREA_DRAW_CELL_LAYERS) == 0) {                                                       \
        return;                                                                                                 \
    }                                                                                                           \
    width = SELF(Actor)->param.cloud_layer - 2;                                                                 \
    SELF(Actor)->pos.y.fixed += WORLD_CLOUD_DRIFT(width);                                                       \
    if (g_AreaMapBundle.height + 8 < COORD_INT(SELF(Actor)->pos.y)) {                                           \
        COORD_INT(SELF(Actor)->pos.y) = -8;                                                                     \
    }                                                                                                           \
    if (abs(COORD_INT(g_AreaCamera.scroll_x) - COORD_INT(SELF(Actor)->pos.x)) >=                                \
            VIEWPORT_WORLDMAP_CLOUD_RANGE(WORLDMAP_CLOUD_DRAW_RANGE) &&                                         \
        abs(COORD_INT(g_AreaCamera.scroll_y) - COORD_INT(SELF(Actor)->pos.y)) >=                                \
            VIEWPORT_WORLDMAP_CLOUD_RANGE(WORLDMAP_CLOUD_DRAW_RANGE)) {                                         \
        return;                                                                                                 \
    }                                                                                                           \
    HOOK_BEGIN_FIELD_MODEL(SELF(Actor));                                                                        \
    prim   = GFX_CURSOR(POLY_FT4);                                                                              \
    x_high = (SELF(Actor)->pos.x.fixed >> 9) - (AREA_CELL_ORIGIN - AREA_CELL_HALF);                             \
    y_high = (SELF(Actor)->pos.y.fixed >> 9) - (AREA_CELL_ORIGIN - AREA_CELL_HALF);                             \
    SetPolyFT4(prim);                                                                                           \
    SetShadeTex(prim, 0);                                                                                       \
    quad      = g_ScratchPadVectors;                                                                            \
    q1        = quad + 1;                                                                                       \
    q2        = quad + 2;                                                                                       \
    q3        = quad + 3;                                                                                       \
    base_size = Shl32(2 - width, 8);                                                                            \
    size      = base_size;                                                                                      \
    setVector(quad, x_high - size, y_high - size, 0);                                                           \
    setVector(q1, x_high + size, y_high - size, 0);                                                             \
    setVector(q2, x_high - size, y_high + size, 0);                                                             \
    setVector(q3, x_high + size, y_high + size, 0);                                                             \
    RotTransPers4(quad, q1, q2, q3, (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &depth, \
                  &flag);                                                                                       \
    Area_ApplyTileToQuad(width | WORLD_CLOUD_BRIGHT_PART_WORD, prim, 1);                                        \
    GFX_AddPrim(GFX_LAYER_SCENE_BACK, sizeof(POLY_FT4));                                                        \
    prim = GFX_CURSOR(POLY_FT4);                                                                                \
    SetPolyFT4(prim);                                                                                           \
    SetShadeTex(prim, 0);                                                                                       \
    size = base_size + abs(0xF - (g_FrameCount & 0x1F));                                                        \
    setVector(quad, x_high - size, y_high - size, WORLD_CLOUD_DEPTH);                                           \
    setVector(q1, x_high + size, y_high - size, WORLD_CLOUD_DEPTH);                                             \
    setVector(q2, x_high - size, y_high + size, WORLD_CLOUD_DEPTH);                                             \
    setVector(q3, x_high + size, y_high + size, WORLD_CLOUD_DEPTH);                                             \
    RotTransPers4(quad, q1, q2, q3, (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &depth, \
                  &flag);                                                                                       \
    Area_ApplyTileToQuad(width | WORLD_CLOUD_DIM_PART_WORD, prim, 1);                                           \
    GFX_AddPrim(4, sizeof(POLY_FT4));                                                                           \
    HOOK_END_FIELD_DRAW()
