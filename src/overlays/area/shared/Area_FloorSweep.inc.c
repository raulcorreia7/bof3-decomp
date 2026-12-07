/* Draws the floor tiles at the actor depth and counts its timer down; at zero it clears the two floor cell codes and advances the step. */
/* func_801F2DF4 (area095), func_801F2D84 (area096) */
MATCH void Area_FloorTilesCountdown(void) {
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

/* Calls DRAW with the actor's depth and the upper bits of its counter (0x0B), steps the counter down by 2 and the depth up by 1, and clears the actor once the depth reaches -0xBF. */
/* AREA_DEPTH_SWEEP_STEP (area095 0x801F2EC0, area096 0x801F2E50) */
#define AREA_DEPTH_SWEEP_STEP(DRAW)                                  \
    Actor* work;                                                     \
    DRAW(SELF(Actor)->pos.z.fixed, SELF(Actor)->param.value & 0xF8); \
    work = g_Self;                                                   \
    work->param.value -= 2;                                          \
    work->pos.z.fixed += 1;                                          \
    if (SELF(Actor)->pos.z.fixed >= -0xBF) {                         \
        Actor_Clear();                                               \
    }
