/* Starts the effect row's scene step: seeds the party facing, the panel, the tint and the mode, then spawns four rows of type 0x5C eight frames apart; at the Tidal Caves entrance without the Sea Charts it spawns none. */
/* func_801F578C (area104/14), func_801F5CD0 (area121/14) */
MATCH static void Area_SpawnSpinEffect(void) {
    s32 i;
    u8  slot;

    SELF(Actor)->direction = g_Game.members[0].facing;
    SYS_InitScratchpad(((AreaLoad*)g_AreaLoads[g_GameAreaId])->def_rows + 8);
    SELF(Actor)->tint.steps.delta.r = -0x80;
    SELF(Actor)->tint.steps.delta.g = -0x80;
    SELF(Actor)->tint.steps.delta.b = -0x80;
    SELF(Actor)->header.mode += 1;
    AREA_TURN_SYNC();
    if (g_GameAreaId == AREA_ID_TIDAL_CAVES_ENTRANCE && !Item_VitalHas(VITAL_ITEM_SEA_CHARTS)) {
        return;
    }
    i = 0;
    do {
        slot                               = Actor_FindFreeSpawned();
        g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[slot].type         = 0x5C;
        g_SpawnedActors[slot].header.mode  = 3;
        g_SpawnedActors[slot].unk_0A       = i << 3;
        i++;
    } while (i < 4);
}
