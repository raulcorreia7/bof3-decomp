/* Draws a 64-sector subtractive Gouraud disc on the given ordering layer. */
#define BMAGIC_DRAW_SUB_DISC(layer, shade_slot)                                                                                                                        \
    POLY_G3* prim;                                                                                                                                                     \
    long     depth;                                                                                                                                                    \
    long     flag;                                                                                                                                                     \
    s32      i;                                                                                                                                                        \
    s32      tpage;                                                                                                                                                    \
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);                                                                                                       \
    GFX_ADD_DITHERED_DRAW_MODE((layer), tpage);                                                                                                                        \
    g_ScratchPad.cells.halves[0]            = SELF(PartyMember)->vars[2];                                                                                              \
    g_ScratchPad.cells.halves[(shade_slot)] = SELF(PartyMember)->arg.count << 2;                                                                                       \
    setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]), FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]), 0);                         \
    g_ScratchPadVectors[1].vz = 0;                                                                                                                                     \
    g_ScratchPadVectors[0].vz = 0;                                                                                                                                     \
    for (i = 1; i <= 64; i++) {                                                                                                                                        \
        prim = GFX_BeginPolyG3(1);                                                                                                                                     \
        GFX_STEP_TRIANGLE_FAN(i << 6, g_ScratchPad.cells.halves[0]);                                                                                                   \
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, &depth, &flag); \
        setRGB0(prim, g_ScratchPad.cells.halves[(shade_slot)], g_ScratchPad.cells.halves[(shade_slot)], g_ScratchPad.cells.halves[(shade_slot)]);                      \
        setRGB1(prim, g_ScratchPad.cells.halves[(shade_slot)], g_ScratchPad.cells.halves[(shade_slot)], g_ScratchPad.cells.halves[(shade_slot)]);                      \
        setRGB2(prim, g_ScratchPad.cells.halves[(shade_slot)], g_ScratchPad.cells.halves[(shade_slot)], g_ScratchPad.cells.halves[(shade_slot)]);                      \
        GFX_AddPrim((layer), sizeof(POLY_G3));                                                                                                                         \
    }
