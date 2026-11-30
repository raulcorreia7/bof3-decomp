/* Ring band mode 2: raises the phase by 1 and lowers the wave height by 3 per frame while the radius step falls by 2. */
/* func_801EF124 (magic055), func_801EF124 (magic091) */
MATCH static void BMagic_RingBandEnd(void) {
    u8 count;

    SELF(PartyMember)->param.tick += 1;
    SELF(PartyMember)->timer -= 3;
    count                     = SELF(PartyMember)->unk_09 - 2;
    SELF(PartyMember)->unk_09 = count;
    if (!(count & BYTE_MASK)) {
        g_BattleEffectBattler->param.tick -= 1;
        Effect_Reset();
    }
}
