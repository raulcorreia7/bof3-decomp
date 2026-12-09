/* Shared by 12 units; verify every image after a change. */
/* func_801F2D6C (area091), func_801F2D78 (area015), func_801F2E24 (area079), func_801F2EFC (area149), func_801F3284 (area056), func_801F33D0 (area075), func_801F3414 (area142), func_801F36E4 (area032), func_801F3DCC (area145), func_801F3E3C (area041), func_801F3F3C (area197), func_801F4B14 (area108) */
MATCH void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE_CELL(g_AreaSubStepHandlers, SELF(Actor)->vars[1]);
}
