/* Draws an 8-sector additive glow fan around the current buff spike actor. */
#define BMAGIC_BUFF_SPIKE_GLOW_BODY(radius_arg)                                                                                                                                       \
    POLY_G3* prim;                                                                                                                                                                    \
    s32      tpage;                                                                                                                                                                   \
    s32      i;                                                                                                                                                                       \
    g_ScratchPad.cells.halves[0] = (radius_arg);                                                                                                                                      \
    i                            = 0;                                                                                                                                                 \
    do {                                                                                                                                                                              \
        tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);                                                                                                                  \
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);                                                                                                                          \
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));                                                                         \
        prim = GFX_CURSOR(POLY_G3);                                                                                                                                                   \
        SetPolyG3(prim);                                                                                                                                                              \
        PSX_SET_SEMI_TRANSPARENT(prim);                                                                                                                                               \
        setXY3(prim, SELF(PartyMember)->screen_x.value, SELF(PartyMember)->screen_y.value, SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 9), g_ScratchPad.cells.halves[0]), \
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 9), g_ScratchPad.cells.halves[0]),                                                                             \
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin((i + 1) << 9), g_ScratchPad.cells.halves[0]),                                                                       \
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos((i + 1) << 9), g_ScratchPad.cells.halves[0]));                                                                      \
        PSX_SET_NEUTRAL_RGB(prim);                                                                                                                                                    \
        setRGB1(prim, 1, 1, 1);                                                                                                                                                       \
        setRGB2(prim, 1, 1, 1);                                                                                                                                                       \
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G3));                                                                         \
        i++;                                                                                                                                                                          \
    } while (i < 8)
