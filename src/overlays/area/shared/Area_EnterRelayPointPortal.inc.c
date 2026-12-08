/* Shared by 2 units; verify every image after a change. */
/* func_801F3C10 (area143), func_801F3FD8 (area145) */
MATCH void Area_EnterRelayPointPortal(void) {
    Game_RequestAreaChange(AREA_ID_RELAY_POINT_A_PORTAL, TO_COORD(12) + COORD_HALF, TO_COORD(88),
                           AREA_ENTRY_MAP_LOADING | FACING_UP);
}
