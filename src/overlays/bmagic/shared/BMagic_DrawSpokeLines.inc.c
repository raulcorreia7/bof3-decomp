LINE_G2*           line;
s32                tpage;
BMAGIC_SPOKE_IDX_T i;

g_ScratchPad.cells.halves[0] = SELF(PartyMember)->screen_x.value;
g_ScratchPad.cells.halves[1] = SELF(PartyMember)->screen_y.value;
tpage                        = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, tpage);
for (i = start; i < start + BMAGIC_SPOKE_SPAN; i += BMAGIC_SPOKE_STEP) {
    line = GFX_CURSOR(LINE_G2);
    SetLineG2(line);
    PSX_SET_SEMI_TRANSPARENT(line);
    g_ScratchPad.cells.halves[4] = (i & BMAGIC_SPOKE_MASK) << BMAGIC_SPOKE_SHIFT;
    setXY2(line, g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[0] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[4]), radius),
           g_ScratchPad.cells.halves[1] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), radius));
    setRGB0(line, BMAGIC_SPOKE_R, BMAGIC_SPOKE_G, BMAGIC_SPOKE_B);
    setRGB1(line, 1, 1, 1);
    GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(LINE_G2));
}
tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, tpage);

#undef BMAGIC_SPOKE_IDX_T
#undef BMAGIC_SPOKE_SPAN
#undef BMAGIC_SPOKE_STEP
#undef BMAGIC_SPOKE_MASK
#undef BMAGIC_SPOKE_SHIFT
#undef BMAGIC_SPOKE_R
#undef BMAGIC_SPOKE_G
#undef BMAGIC_SPOKE_B
