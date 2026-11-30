/* Places one combustion spark at a random distance from the effect battler. */
/* func_801EFE1C (magic053), func_801EFE74 (magic222) */
MATCH static void BMagic_CombustionSparkPlace(void) {
    s32  r;
    s32  direction;
    s16* angle = &D_1F800004;

    r                              = rand();
    direction                      = SELF(PartyMember)->param.tick;
    SELF(PartyMember)->work[0]     = (r & 0x7) + 8;
    *angle                         = direction << 9;
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + (rsin(*angle) * SELF(PartyMember)->work[0]);
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + (rcos(*angle) * SELF(PartyMember)->work[0]);
    SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
    SELF(PartyMember)->arg.count   = 8;
    SELF(PartyMember)->timer       = 16;
    SELF(PartyMember)->header.step += 1;
}
