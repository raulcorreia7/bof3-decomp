/* Shared by 11 units; verify every image after a change. */
/* func_801F3328 (area177, area178, area179, area180, area181, area182, area183, area184, area185), func_801F3FBC (area175) */
MATCH void Area_QueueSelectEffect(void) {
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_AREA, 1));
}
