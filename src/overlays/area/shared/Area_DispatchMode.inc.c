/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3E0C (area134), func_801F45FC (area087) */
MATCH static void Area_DispatchMode(void) {
    SYS_DISPATCH_BYTE_CELL(D_801F5804, SELF(Actor)->header.mode);
}
