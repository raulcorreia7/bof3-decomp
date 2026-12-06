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
