/* Shared by 3 units; verify every image after a change. */
MATCH static void Area_EnterWyndiaTeleporter(void) {
    Game_RequestAreaChange(AREA_ID_WYNDIA_BASEMENT_TELEPORTER, TO_COORD(70), TO_COORD(52), AREA_ENTRY_MAP_LOADING | FACING_UP);
}
