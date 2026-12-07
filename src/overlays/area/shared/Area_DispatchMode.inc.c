/* Dispatch the scratchpad state byte through the overlay's handler table. */
MATCH static void Area_DispatchMode(void) {
    SYS_DISPATCH_BYTE(D_801F5804, SELF(Actor)->header.mode);
}
