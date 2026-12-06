/* Moves the effect outward along its angle, raises it, and clears the actor when the counter ends; verify every image after a change. */
MATCH static void Effect_SpreadAlongAngleAndClear(void) {
    s32  phase;
    s32  b;
    s16* angle_cell;
    u8   count;

    angle_cell = &g_ScratchPad.cells.words[1];
    phase      = SELF(PartyMember)->param.timer & 0xF;
    SELF(PartyMember)->vars[0] += 1;
    *angle_cell                    = phase << 8;
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + rsin(*angle_cell) * SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + rcos(*angle_cell) * SELF(PartyMember)->vars[0];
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
