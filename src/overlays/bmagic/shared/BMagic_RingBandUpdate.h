/* Runs the ring band step that header.mode selects from g_BMagicRingBandModeRoutines and, once past the first step, draws the band under the actor matrix. */
/* func_801EEF74 (magic055), func_801EEF74 (magic091) */
MATCH static void BMagic_RingBandUpdate(void) {
    SYS_DISPATCH_BYTE(g_BMagicRingBandModeRoutines, SELF(PartyMember)->header.mode);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.mode != 0) {
        Effect_SetActorMatrix();
        BMagic_RingBandDraw();
        PopMatrix();
    }
}
