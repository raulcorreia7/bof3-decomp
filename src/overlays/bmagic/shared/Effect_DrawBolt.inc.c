/* Draws the lightning bolt of the effect as LINE_G2 segments. */
/* func_801F043C (magic099), func_801EF9A4 (magic143) */
MATCH void Effect_DrawBolt(void) {
    LINE_G2* prim;
    s32*     d;
    s32*     cell;
    s16*     vec;
    s16*     point;
    s32      p;
    s32      flag;
    s32      x;
    s32      y;
    s32      page;
    s32      i;

    d                           = &g_ScratchPad.cells.words[0];
    vec                         = g_ScratchPadVectorHalves;
    d[0]                        = BOLT_RADIUS;
    g_ScratchPadWord1           = ((SELF(PartyMember)->param.timer + 2) & 0xF) << 8;
    g_ScratchPad.cells.words[3] = SELF(PartyMember)->timer;
    i                           = 1;
    g_ScratchPadWord2           = RANDOM_MASK(0x3F);
    vec[0]                      = 0;
    g_ScratchPadVectors[0].vy   = FIXED_MUL(rsin(g_ScratchPadWord1), d[0]);
    g_ScratchPadVectors[0].vz   = 0;
    if (i < g_ScratchPad.cells.words[3]) {
        point = vec;
        cell  = d + 1;
        do {
            x = (point[0] >> 3) + SELF(PartyMember)->pos.x.fixed;
            y = (point[1] >> 3) + SELF(PartyMember)->pos.y.fixed;
            SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 1, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256), NULL);
            Area_CellAddPrim(x, y, 2, sizeof(DR_MODE));
            prim = (LINE_G2*)g_GfxPrimCursor;
            SetLineG2(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            RotTransPers(g_ScratchPadVectors, (s32*)&prim->x0, &p, &flag);
            if RANDOM_MASK (1) {
                BOLT_FLICKER_CELL = RANDOM_MASK(BOLT_FLICKER_MASK) + BOLT_FLICKER_BASE;
            } else {
                BOLT_FLICKER_CELL = BOLT_FLICKER_BASE - RANDOM_MASK(BOLT_FLICKER_MASK);
            }
            page     = ((SELF(PartyMember)->param.timer + i + 2) & 0xF) << 8;
            point[0] = 0;
            cell[0]  = page;
            point[1] = FIXED_MUL(rsin(page), cell[-1]);
            point[2] = -(Shl32(i, 6));
            RotTransPers((SVECTOR*)point, (s32*)&prim->x1, &p, &flag);
            setRGB0(prim, cell[1], cell[1], 32);
            cell[1] = (rand() + 0x40) & 0x3F;
            setRGB1(prim, cell[1], cell[1], 32);
            Area_CellAddPrim(x, y, 2, sizeof(LINE_G2));
            i++;
        } while (i < cell[2]);
    }
}
