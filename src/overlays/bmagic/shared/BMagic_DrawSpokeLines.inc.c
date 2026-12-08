/* Draws additive gradient spoke lines radiating from the actor's screen position. */
#define BMAGIC_DRAW_SPOKE_LINES(index_type, span, step, mask, shift, red, green, blue)                                                                                 \
    LINE_G2*   line;                                                                                                                                                   \
    s32        tpage;                                                                                                                                                  \
    index_type i;                                                                                                                                                      \
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->screen_x.value;                                                                                                  \
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->screen_y.value;                                                                                                  \
    tpage                        = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);                                                                                \
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, tpage);                                                                                                        \
    for (i = start; i < start + (span); i += (step)) {                                                                                                                 \
        line = GFX_CURSOR(LINE_G2);                                                                                                                                    \
        SetLineG2(line);                                                                                                                                               \
        PSX_SET_SEMI_TRANSPARENT(line);                                                                                                                                \
        g_ScratchPad.cells.halves[4] = (i & (mask)) << (shift);                                                                                                        \
        setXY2(line, g_ScratchPad.cells.halves[0], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[0] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[4]), radius), \
               g_ScratchPad.cells.halves[1] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), radius));                                                                  \
        setRGB0(line, (red), (green), (blue));                                                                                                                         \
        setRGB1(line, 1, 1, 1);                                                                                                                                        \
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(LINE_G2));                                                                                                      \
    }                                                                                                                                                                  \
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);                                                                                                      \
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, tpage)
