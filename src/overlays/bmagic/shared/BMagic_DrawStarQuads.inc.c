/* Draws a 5-point additive star out of flat quads in the actor's local matrix. */
#define BMAGIC_DRAW_STAR_QUADS()                                                                                                                                                                  \
    POLY_F4* prim;                                                                                                                                                                                \
    long     depth;                                                                                                                                                                               \
    long     flag;                                                                                                                                                                                \
    s32      tpage;                                                                                                                                                                               \
    s32      i;                                                                                                                                                                                   \
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);                                                                                                                                  \
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);                                                                                                                                          \
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));                                                                                         \
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count * 2;                                                                                                                              \
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->arg.count * 4;                                                                                                                              \
    g_ScratchPad.cells.halves[3] = (s8)SELF(PartyMember)->tint.rgb.r * SELF(PartyMember)->timer;                                                                                                  \
    g_ScratchPad.cells.halves[4] = (s8)SELF(PartyMember)->tint.rgb.g * SELF(PartyMember)->timer;                                                                                                  \
    g_ScratchPad.cells.halves[5] = (s8)SELF(PartyMember)->tint.rgb.b * SELF(PartyMember)->timer;                                                                                                  \
    for (i = 0; i < 10; i += 2) {                                                                                                                                                                 \
        prim = GFX_CURSOR(POLY_F4);                                                                                                                                                               \
        SetPolyF4(prim);                                                                                                                                                                          \
        PSX_SET_SEMI_TRANSPARENT(prim);                                                                                                                                                           \
        g_ScratchPadVectors[0].vx = FIXED_MUL(rsin((i + 1) * 0x199), g_ScratchPad.cells.halves[1]);                                                                                               \
        g_ScratchPadVectors[0].vy = FIXED_MUL(rcos((i + 1) * 0x199), g_ScratchPad.cells.halves[1]);                                                                                               \
        g_ScratchPadVectors[0].vz = 0;                                                                                                                                                            \
        g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(i * 0x199), g_ScratchPad.cells.halves[0]);                                                                                                     \
        g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(i * 0x199), g_ScratchPad.cells.halves[0]);                                                                                                     \
        g_ScratchPadVectors[1].vz = 0;                                                                                                                                                            \
        if (i == 8) {                                                                                                                                                                             \
            g_ScratchPad.cells.halves[2] = 0;                                                                                                                                                     \
        } else {                                                                                                                                                                                  \
            g_ScratchPad.cells.halves[2] = (i + 2) * 0x199;                                                                                                                                       \
        }                                                                                                                                                                                         \
        g_ScratchPadVectors[2].vx = FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);                                                                                  \
        g_ScratchPadVectors[2].vy = FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);                                                                                  \
        g_ScratchPadVectors[2].vz = 0;                                                                                                                                                            \
        setVector(&g_ScratchPadVectors[3], 0, 0, 0);                                                                                                                                              \
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3, \
                      &depth, &flag);                                                                                                                                                             \
        setRGB0(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5]);                                                                                  \
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_F4));                                                                                     \
    }
