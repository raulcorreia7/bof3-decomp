/* Shared by 8 units; verify every image after a change. */
/* func_801F35C0 (area033), func_801F35FC (area151), func_801F368C (area016), func_801F3690 (area115), func_801F36A4 (area121), func_801F36C0 (area087), func_801F3750 (area104), func_801F41F0 (area088) */
MATCH static void Area_UpdateSubStepByWork0(void) {
    SYS_DISPATCH_BYTE_CELL(g_AreaSubStepHandlers, SELF(Actor)->vars[0]);
}
