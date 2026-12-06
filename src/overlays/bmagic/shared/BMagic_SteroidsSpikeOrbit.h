/* func_801F00EC (magic062), func_801F0260 (magic082) */
MATCH void BMagic_SteroidsSpikeOrbit(void) {
    s16* angle;
    u16  phase;
    u8   count;

    Battle_ProjectRange();
    BMagic_SteroidsSpikeDrawGlow(RANDOM_MASK(3) | 0x20);
    BMAGIC_DRAW_IN_ACTOR_MATRIX(BMagic_SteroidsSpikeDraw);
    SELF(PartyMember)->vars[1] += 4;
    SELF(PartyMember)->arg.count += SELF(PartyMember)->vars[0];
    phase                          = SELF(PartyMember)->param.timer + 2;
    SELF(PartyMember)->param.timer = phase;
    phase &= 0x1F;
    angle                          = &g_ScratchPad.cells.words[1];
    *angle                         = phase << 7;
    g_ScratchPadHalves             = SELF(PartyMember)->timer * SELF(PartyMember)->vars[1] + 0xB0;
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + ((rsin(phase << 7) * g_ScratchPadHalves) >> 3);
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + ((rcos(*angle) * g_ScratchPadHalves) >> 3);
    count                          = SELF(PartyMember)->timer + 1;
    SELF(PartyMember)->timer       = count;
    if (count == 0x10) {
        g_BattleEffectBattler->param.timer--;
        Effect_Reset();
    }
}
