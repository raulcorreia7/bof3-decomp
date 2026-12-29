/* Moves the effect outward along its angle, raises it, and advances the step when the counter ends; verify every image after a change. */
/* func_801EFBC4 (magic169), func_801EFC30 (magic076) */
MATCH void Effect_RingSpreadRise(void) {
    s32  phase;
    s32  b;
    s16* angle_cell;
    u8   count;

    angle_cell = &g_ScratchPad.cells.halves[2];
    phase      = SELF(PartyMember)->param.timer & 0xF;
    SELF(PartyMember)->vars[0] += 2;
    *angle_cell = Shl32(phase, 8);
    SELF(PartyMember)->pos.x.fixed =
        g_BattleEffectBattler->pos.x.fixed + rsin(*angle_cell) * SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed =
        g_BattleEffectBattler->pos.y.fixed + rcos(*angle_cell) * SELF(PartyMember)->vars[0];
    if (SELF(PartyMember)->vars[5] < SELF(PartyMember)->vars[2]) {
        b                          = SELF(PartyMember)->vars[2] - SELF(PartyMember)->vars[5];
        SELF(PartyMember)->vars[2] = b;
        SELF(PartyMember)->pos.z.fixed += b;
    }
    count                        = SELF(PartyMember)->arg.count + 2;
    SELF(PartyMember)->arg.count = count;
    if (count == 16) {
        SELF(PartyMember)->header.step++;
    }
}

/* Moves the effect outward along its angle, raises it, and clears the actor when the counter ends; verify every image after a change. */
/* func_801EFCF4 (magic169), func_801EFD60 (magic076) */
MATCH void Effect_RingSpreadFade(void) {
    s32  phase;
    s32  b;
    s16* angle_cell;
    u8   count;

    angle_cell = &g_ScratchPad.cells.halves[2];
    phase      = SELF(PartyMember)->param.timer & 0xF;
    SELF(PartyMember)->vars[0] += 1;
    *angle_cell = Shl32(phase, 8);
    SELF(PartyMember)->pos.x.fixed =
        g_BattleEffectBattler->pos.x.fixed + rsin(*angle_cell) * SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed =
        g_BattleEffectBattler->pos.y.fixed + rcos(*angle_cell) * SELF(PartyMember)->vars[0];
    if (SELF(PartyMember)->vars[5] < SELF(PartyMember)->vars[2]) {
        b                          = SELF(PartyMember)->vars[2] - SELF(PartyMember)->vars[5];
        SELF(PartyMember)->vars[2] = b;
        SELF(PartyMember)->pos.z.fixed += b;
    }
    if (g_FrameCount & 0x1) {
        count                        = SELF(PartyMember)->arg.count - 1;
        SELF(PartyMember)->arg.count = count;
        if (count == 0) {
            g_BattleEffectBattler->param.timer -= 1;
            Actor_Clear();
        }
    }
}

/* Draws the ring of eight Gouraud triangles around the effect position, shaded by the work bytes 0x5D to 0x5F. */
/* func_801EFE3C (magic169), func_801EFEA8 (magic076) */
MATCH static void BMagic_DrawRingTriangles(void) {
    POLY_G3* prim;
    s16      i;
    s16      x;
    s16      y;

    x                            = SELF(PartyMember)->screen_x.value;
    y                            = SELF(PartyMember)->screen_y.value;
    g_ScratchPad.cells.halves[0] = 8;
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->arg.count * 12;
    g_ScratchPad.cells.halves[4] = (s8)SELF(PartyMember)->tint.rgb.r * SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[5] = (s8)SELF(PartyMember)->tint.rgb.g * SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[6] = (s8)SELF(PartyMember)->tint.rgb.b * SELF(PartyMember)->arg.count;
    for (i = 0; i < 8; i++) {
        prim = (POLY_G3*)g_GfxPrimCursor;
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY3(prim, x, y, x + FIXED_MUL(rsin(Shl32(i, 9)), g_ScratchPad.cells.halves[0]),
               y + FIXED_MUL(rcos(Shl32(i, 9)), g_ScratchPad.cells.halves[0]),
               x + FIXED_MUL(rsin(Shl32(i + 1, 9)), g_ScratchPad.cells.halves[0]),
               y + FIXED_MUL(rcos(Shl32(i + 1, 9)), g_ScratchPad.cells.halves[0]));
        setRGB0(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        setRGB1(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB2(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G3));
    }
}

/* Draws the ring of eight Gouraud quads around the effect position, shaded by the work bytes 0x5D to 0x5F. */
/* func_801F0090 (magic169), func_801F00FC (magic076) */
MATCH static void BMagic_DrawRingQuads(void) {
    POLY_G4* prim;
    s16      i;
    s16      x;
    s16      y;

    x                            = SELF(PartyMember)->screen_x.value;
    y                            = SELF(PartyMember)->screen_y.value;
    g_ScratchPad.cells.halves[0] = 8;
    g_ScratchPad.cells.halves[1] = 20;
    g_ScratchPad.cells.halves[4] = (s8)SELF(PartyMember)->tint.rgb.r * SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[5] = (s8)SELF(PartyMember)->tint.rgb.g * SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[6] = (s8)SELF(PartyMember)->tint.rgb.b * SELF(PartyMember)->arg.count;
    for (i = 0; i < 8; i++) {
        prim = (POLY_G4*)g_GfxPrimCursor;
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, x + FIXED_MUL(rsin(Shl32(i, 9)), g_ScratchPad.cells.halves[1]),
               y + FIXED_MUL(rcos(Shl32(i, 9)), g_ScratchPad.cells.halves[1]));
        prim->x2 = x + FIXED_MUL(rsin(Shl32(i, 9)), g_ScratchPad.cells.halves[0]);
        prim->y2 = y + FIXED_MUL(rcos(Shl32(i, 9)), g_ScratchPad.cells.halves[0]);
        prim->x1 = x + FIXED_MUL(rsin(Shl32(i + 1, 9)), g_ScratchPad.cells.halves[1]);
        prim->y1 = y + FIXED_MUL(rcos(Shl32(i + 1, 9)), g_ScratchPad.cells.halves[1]);
        prim->x3 = x + FIXED_MUL(rsin(Shl32(i + 1, 9)), g_ScratchPad.cells.halves[0]);
        prim->y3 = y + FIXED_MUL(rcos(Shl32(i + 1, 9)), g_ScratchPad.cells.halves[0]);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB3(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
    }
}
