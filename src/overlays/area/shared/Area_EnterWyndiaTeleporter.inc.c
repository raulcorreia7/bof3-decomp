/* Shared by 3 units; verify every image after a change. */
/* func_801F2C04 (area036), func_801F2D30 (area059), func_801F2D54 (area116) */
MATCH static void Area_EnterWyndiaTeleporter(void) {
    Game_RequestAreaChange(AREA_ID_WYNDIA_BASEMENT_TELEPORTER, TO_COORD(70), TO_COORD(52),
                           AREA_ENTRY_MAP_LOADING | FACING_UP);
}
