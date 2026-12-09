/* Shared by 18 units; verify every image after a change. */
/* func_80117A30 (area049/13), func_801F2C04 (area086, area095, area096, area102, area105, area147, area196), func_801F2C18 (area112), func_801F2C48 (area106), func_801F3120 (area027), func_801F31AC (area041), func_801F31EC (area143), func_801F33FC (area033), func_801F3438 (area151), func_801F34C8 (area016), func_801F34CC (area115), func_801F34E0 (area121), func_801F34FC (area087), func_801F358C (area104), func_801F35FC (area042), func_801F3A8C (area139), func_801F3FF8 (area108), func_801F402C (area088), func_801F4F00 (area103) */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE_CELL(g_AreaStepHandlers, SELF(Actor)->header.step);
}
