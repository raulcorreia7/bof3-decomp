/* Finishes the effect on its targets. */
MATCH static void Effect_EndRecovery(void) {
    if (SELF(PartyMember)->param.tick == 0) {
        BATTLE_ACTIVE_WORK->param.tick -= 1;
        Battle_MarkDamaged(SELF(PartyMember)->pick.work);
        Effect_Reset();
    }
}
