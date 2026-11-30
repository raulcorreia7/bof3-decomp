/* Starts the character script named by the work record's cue byte once Script_AnimStepOnce reports ready, then advances the work byte at +0x03. */
MATCH static void PlChar_StartFacingScript(void) {
    if (Script_AnimStepOnce() & BYTE_MASK) {
        Script_Select(SELF(Actor)->direction);
        SELF(Actor)->work[0]++;
    }
}
