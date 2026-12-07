/* Advances the effect step when the active effect ticker is one. */
/* func_801EF524 (magic041), func_801F00C0 (magic086), func_801F0644 (magic006) */
MATCH void Effect_NextStepOnLastTick(void) {
    PartyMember* active;
    PartyMember* work;

    active = g_BattleEffectBattler;
    if (active->param.timer == 1) {
        work              = SELF(PartyMember);
        work->header.step = work->header.step + 1;
    }
}
