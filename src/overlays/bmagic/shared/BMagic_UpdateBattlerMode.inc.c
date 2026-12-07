/* Runs the handler that header.mode (byte 0x01) selects from the module head's seven-handler table. */
/* BMagic_UpdateBattlerMode (magic088), BMagic_UpdateBattlerMode (magic150) */
/* func_801EEC20 */
MATCH static void BMagic_UpdateBattlerMode(void) {
    Callback handlers[7];

    memcpy(handlers, D_801EEC04, sizeof(handlers));
    SYS_DISPATCH_BYTE(handlers, SELF(PartyMember)->header.mode);
}
