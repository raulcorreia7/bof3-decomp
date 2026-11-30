/* Counts the timer down; at zero queues the selection sound and advances the step. */
/* func_801EEDB0 (magic048), func_801EEE20 (magic222) */
MATCH static void Effect_CountDownTimerQueueEffect(void) {
    PartyMember* work;

    work            = SELF(PartyMember);
    work->arg.count = work->arg.count - 1;
    if (work->arg.count == 0) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
        SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode + 1;
    }
}
