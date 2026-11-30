/* Advances the effect step (work byte 0x02) while the other battler's effect ticker (work byte 0x0B of g_BattleEffectBattler) is under 2. */
/* func_801EFBA8 (magic004), func_801EF5EC (magic088), func_801EF078 (magic126), func_801EF410 (magic167), func_801EF148
   (magic223) */
MATCH static void Effect_StepWhileTickUnderTwo(void) {
    PartyMember* work;

    work = (PartyMember*)g_BattleEffectBattler;
    if (work->param.tick < 2) {
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}
