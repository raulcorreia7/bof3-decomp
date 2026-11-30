/* Advances the effect step (work byte 0x02) while the other battler's effect ticker (work byte 0x0B of g_BattleEffectBattler) is under 3. */
/* func_801EF5D8 (magic062), func_801EF680 (magic082), func_801EF8F8 (magic110), func_801EF888 (magic220) */
MATCH static void Effect_StepWhileTickUnderThree(void) {
    PartyMember* work;

    work = (PartyMember*)g_BattleEffectBattler;
    if (work->param.tick < 3) {
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}
