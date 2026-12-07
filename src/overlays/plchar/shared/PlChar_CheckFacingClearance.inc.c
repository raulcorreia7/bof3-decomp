/* Probes facing clearance for the free-direction choice; verify every image after a change. */
/* func_801CF348 (plp678), func_801CF564 (plp467), func_801CF944 (plp567), func_801CFB40 (plp267), func_801D0444 (plp016), func_801D066C (plp056), func_801D0868 (plp026) */
MATCH void PlChar_CheckFacingClearance(void) {
    s16 dist;
    s32 x;
    s32 y;

    CHAR_PROBE_FACING_CLEARANCE(dist, x, y)
}
