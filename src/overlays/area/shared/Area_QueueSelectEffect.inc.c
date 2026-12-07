/* Shared by 11 units; verify every image after a change. */
MATCH static void Area_QueueSelectEffect(void) {
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_AREA, 1));
}
