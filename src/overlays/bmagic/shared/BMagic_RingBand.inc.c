/* Runs the ring band step that header.mode selects from g_BMagicRingBandModeHandlers and, once past the first step, draws the band under the actor matrix. */
/* func_801EEF74 (magic055), func_801EEF74 (magic091) */
MATCH static void BMagic_RingBandUpdate(void) {
    SYS_DISPATCH_BYTE(g_BMagicRingBandModeHandlers, SELF(PartyMember)->header.mode);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.mode != 0) {
        Effect_SetActorMatrix();
        BMagic_RingBandDraw();
        PopMatrix();
    }
}

/* Ring band mode 0: counts the start delay (byte 0x09) down; at zero copies the position of the task, sets the radius step to BMAGIC_RING_BAND_RADIUS, clears the wave height and phase and advances header.mode. */
/* func_801EEFFC (magic055), func_801EEFFC (magic091) */
MATCH static void BMagic_RingBandWait(void) {
    u8           delay;
    PartyMember* src;
    PartyMember* work;

    delay                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = delay;
    if (delay == 0) {
        src                            = g_BattleEffectBattler;
        work                           = SELF(PartyMember);
        work->pos.x                    = src->pos.x;
        work->pos.y                    = src->pos.y;
        work->pos.z                    = src->pos.z;
        work->arg.count                = BMAGIC_RING_BAND_RADIUS;
        SELF(PartyMember)->timer       = 0;
        SELF(PartyMember)->param.timer = 0;
        SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode + 1;
    }
}

/* Ring band mode 1: raises the phase (byte 0x0B) by 1 and the wave height (byte 0x0A) by 2 per frame while the radius step falls by 2; at BMAGIC_RING_BAND_SHRINK_LIMIT advances header.mode. */
/* func_801EF09C (magic055), func_801EF09C (magic091) */
MATCH static void BMagic_RingBandShrink(void) {
    u8 counter;

    SELF(PartyMember)->param.timer += 1;
    SELF(PartyMember)->timer += 2;
    counter                      = SELF(PartyMember)->arg.count - 2;
    SELF(PartyMember)->arg.count = counter;
    if ((counter & BYTE_MASK) == BMAGIC_RING_BAND_SHRINK_LIMIT) {
        SELF(PartyMember)->header.mode += 1;
    }
}

/* Ring band mode 2: raises the phase by 1 and lowers the wave height by 3 per frame while the radius step falls by 2. */
/* func_801EF124 (magic055), func_801EF124 (magic091) */
MATCH static void BMagic_RingBandEnd(void) {
    u8 count;

    SELF(PartyMember)->param.timer += 1;
    SELF(PartyMember)->timer -= 3;
    count                        = SELF(PartyMember)->arg.count - 2;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* Ring band mode that no mode reaches. */
/* func_801EF1B8 (magic055), func_801EF1B8 (magic091) */
/* func_801EF1B8 */
MATCH static void BMagic_RingBandFade(void) {
    u8 timer;

    SELF(PartyMember)->arg.count -= 1;
    SELF(PartyMember)->param.timer += 2;
    timer                    = SELF(PartyMember)->timer + 1;
    SELF(PartyMember)->timer = timer;
    if ((timer & BYTE_MASK) == 0x10) {
        g_BattleEffectBattler->param.timer = 0xFF;
        Effect_Reset();
    }
}

/* Draws the ring band: 32 textured quads around the effect cell, each under its own draw mode, the outer edge rising and falling with the phase (byte 0x0B) and the inner edge shaded by it. */
/* func_801EF240 (magic055), func_801EF240 (magic091) */
#define BMAGIC_DRAW_RING_BAND(ABR)                                                                                                                                                                \
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count * 4;                                                                                                                              \
    g_ScratchPad.cells.halves[2] = SELF(PartyMember)->arg.count * 3;                                                                                                                              \
    g_ScratchPad.cells.halves[3] = (SELF(PartyMember)->timer + 16) * 4;                                                                                                                           \
    g_ScratchPad.cells.halves[4] = (SELF(PartyMember)->param.timer & 0xF) << 8;                                                                                                                   \
    g_ScratchPadVectors[1].vx    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);                                                                                                              \
    g_ScratchPadVectors[1].vy    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);                                                                                                              \
    g_ScratchPadVectors[1].vz    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]) - g_ScratchPad.cells.halves[3];                                                    \
    g_ScratchPadVectors[3].vx    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[2]);                                                                                                              \
    g_ScratchPadVectors[3].vy    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[2]);                                                                                                              \
    g_ScratchPadVectors[3].vz    = 0;                                                                                                                                                             \
    for (i = 1; i <= 32; i++) {                                                                                                                                                                   \
        phase                        = SELF(PartyMember)->param.timer;                                                                                                                            \
        g_ScratchPad.cells.halves[4] = ((i + phase) & 0xF) << 8;                                                                                                                                  \
        g_ScratchPadVectors[0].vx    = g_ScratchPadVectors[1].vx;                                                                                                                                 \
        g_ScratchPadVectors[0].vy    = g_ScratchPadVectors[1].vy;                                                                                                                                 \
        g_ScratchPadVectors[0].vz    = g_ScratchPadVectors[1].vz;                                                                                                                                 \
        g_ScratchPadVectors[1].vx    = FIXED_MUL(rcos(i << 7), g_ScratchPad.cells.halves[0]);                                                                                                     \
        g_ScratchPadVectors[1].vy    = FIXED_MUL(rsin(i << 7), g_ScratchPad.cells.halves[0]);                                                                                                     \
        g_ScratchPadVectors[1].vz    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]) - g_ScratchPad.cells.halves[3];                                                \
        g_ScratchPadVectors[2].vx    = g_ScratchPadVectors[3].vx;                                                                                                                                 \
        g_ScratchPadVectors[2].vy    = g_ScratchPadVectors[3].vy;                                                                                                                                 \
        g_ScratchPadVectors[2].vz    = 0;                                                                                                                                                         \
        g_ScratchPadVectors[3].vx    = FIXED_MUL(rcos(i << 7), g_ScratchPad.cells.halves[2]);                                                                                                     \
        g_ScratchPadVectors[3].vy    = FIXED_MUL(rsin(i << 7), g_ScratchPad.cells.halves[2]);                                                                                                     \
        g_ScratchPadVectors[3].vz    = 0;                                                                                                                                                         \
        x                            = (g_ScratchPadVectors[1].vx << 9) + SELF(PartyMember)->pos.x.fixed;                                                                                         \
        y                            = (g_ScratchPadVectors[1].vx << 9) + SELF(PartyMember)->pos.y.fixed;                                                                                         \
        tpage                        = getTPage(TPAGE_DEPTH_4BIT, (ABR), 320, 256);                                                                                                               \
        SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 1, tpage, 0);                                                                                                                                   \
        Area_CellAddPrim(x, y, 2, sizeof(DR_MODE));                                                                                                                                               \
        prim = (POLY_GT4*)g_GfxPrimCursor;                                                                                                                                                        \
        SetPolyGT4(prim);                                                                                                                                                                         \
        SetSemiTrans(prim, 1);                                                                                                                                                                    \
        setTPage(prim, TPAGE_DEPTH_4BIT, (ABR), 832, 256);                                                                                                                                        \
        setClut(prim, 0, 506);                                                                                                                                                                    \
        setUV4(prim, i * 4, SELF(PartyMember)->param.timer * 4 + 32, i * 4 + 4, SELF(PartyMember)->param.timer * 4 + 32, i * 4, SELF(PartyMember)->param.timer * 4 + 48, i * 4 + 4,               \
               SELF(PartyMember)->param.timer * 4 + 48);                                                                                                                                          \
        g_ScratchPad.cells.halves[5] = 104 - SELF(PartyMember)->param.timer * 3;                                                                                                                  \
        setRGB0(prim, 1, 1, 1);                                                                                                                                                                   \
        setRGB1(prim, 1, 1, 1);                                                                                                                                                                   \
        setRGB2(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5]);                                                                                  \
        setRGB3(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5]);                                                                                  \
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3], (long*)&prim->x0, (long*)&prim->x1, (long*)&prim->x2, (long*)&prim->x3, \
                      &depth, &flag);                                                                                                                                                             \
        Area_CellAddPrim(x, y, 2, sizeof(POLY_GT4));                                                                                                                                              \
    }
