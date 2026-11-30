/* Advances the effect step when the active effect ticker is one. */
/* func_801EF524 (magic041), func_801F0644 (magic006) */
MATCH static void Effect_NextStepOnLastTick(void) {
    PartyMember* active;
    PartyMember* work;

    active = BATTLE_ACTIVE_WORK;
    if (active->param.tick == 1) {
        work              = SELF(PartyMember);
        work->header.step = work->header.step + 1;
    }
}
