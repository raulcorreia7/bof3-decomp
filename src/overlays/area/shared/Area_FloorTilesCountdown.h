/* Draws the floor tiles at the actor depth and counts its timer down; at zero it clears the two floor cell codes and advances the step. */
/* func_801F2DF4 (area095), func_801F2D84 (area096) */
MATCH static void Area_FloorTilesCountdown(void) {
    u8* width;

    Area_FloorTilesDraw(SELF(Actor)->pos.z.fixed, 0x80);
    SELF(Actor)->timer -= 1;
    if (SELF(Actor)->timer == 0) {
        width                               = &AREA_MAP_BUNDLE->width;
        g_AreaCellCodes[*width * 60 + 0x45] = 0;
        g_AreaCellCodes[*width * 60 + 0x46] = 0;
        SELF(Actor)->header.step += 1;
    }
}
