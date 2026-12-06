/* Finishes the effect on its targets. */
MATCH void Effect_EndRecovery(void) {
    if (SELF(PartyMember)->param.timer == 0) {
        BATTLE_ACTIVE_WORK->param.timer -= 1;
        Battle_MarkDamaged(SELF(PartyMember)->pick.vars);
        Effect_Reset();
    }
}
