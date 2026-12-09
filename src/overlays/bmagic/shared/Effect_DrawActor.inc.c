/* The module entry: runs the task step that header.mode selects from g_BMagicRingModeHandlers, then draws the disc, the actor matrix and the shade behind the battlers. */
/* func_801EEC10 (magic055), func_801EEC10 (magic091) */

/* func_801EEC10 */
MATCH void Effect_DrawActor(void) {
    BMagicRingModeHandlers handlers = g_BMagicRingModeHandlers;

    SYS_DISPATCH_BYTE_CELL(handlers.steps, SELF(PartyMember)->header.mode);
    if (SELF(PartyMember)->header.flags != 0) {
        Battle_ProjectRange();
        SELF(PartyMember)->screen_y.value -= 0x10;
        BMagic_RingDrawDisc();
        Effect_SetActorMatrix();
        BMagic_RingDrawShade();
        PopMatrix();
    }
}
