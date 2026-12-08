/* Draws a terrain-anchored sliding gate quad at a fixed X plane and screen_y-relative Y span. */
#define AREA_DRAW_SLIDE_GATE(gate_x, gate_y0, gate_y1, gate_tile)                                                                                                                                     \
    POLY_FT4* prim;                                                                                                                                                                                   \
    long      depth;                                                                                                                                                                                  \
    long      flag;                                                                                                                                                                                   \
    s32       y;                                                                                                                                                                                      \
    s32       x;                                                                                                                                                                                      \
    s32       y1;                                                                                                                                                                                     \
    s32       x1;                                                                                                                                                                                     \
    if ((g_AreaDrawFlags & 0x4) == 0) {                                                                                                                                                               \
        return;                                                                                                                                                                                       \
    }                                                                                                                                                                                                 \
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_FIELD_SCENE, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256));                                                                                             \
    prim = GFX_CURSOR(POLY_FT4);                                                                                                                                                                      \
    SetPolyFT4(prim);                                                                                                                                                                                 \
    SetShadeTex(prim, 0);                                                                                                                                                                             \
    g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx = (gate_x);                                                                         \
    g_ScratchPadVectors[0].vy = g_ScratchPadVectors[2].vy = SELF(Actor)->screen_y - (gate_y0);                                                                                                        \
    g_ScratchPadVectors[1].vy = g_ScratchPadVectors[3].vy = SELF(Actor)->screen_y - (gate_y1);                                                                                                        \
    x                                                     = (g_ScratchPadVectors[0].vx + 0x4000) << 9;                                                                                                \
    y                                                     = (g_ScratchPadVectors[0].vy + 0x4000) << 9;                                                                                                \
    g_ScratchPadVectors[0].vz                             = -Area_HeightSample(x, y) / 2 + 0x40;                                                                                                      \
    g_ScratchPadVectors[2].vz                             = -Area_HeightSample(x, y) / 2 + 0x180;                                                                                                     \
    x1                                                    = (g_ScratchPadVectors[1].vx + 0x4000) << 9;                                                                                                \
    y1                                                    = (g_ScratchPadVectors[1].vy + 0x4000) << 9;                                                                                                \
    g_ScratchPadVectors[1].vz                             = -Area_HeightSample(x1, y1) / 2 + 0x40;                                                                                                    \
    g_ScratchPadVectors[3].vz                             = -Area_HeightSample(x1, y1) / 2 + 0x180;                                                                                                   \
    RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3, &depth, \
                  &flag);                                                                                                                                                                             \
    Area_ApplyTileToQuad((gate_tile), prim, 1);                                                                                                                                                       \
    GFX_AddPrim(GFX_LAYER_FIELD_SCENE, sizeof(POLY_FT4))
