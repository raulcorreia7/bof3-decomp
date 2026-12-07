/* Spawns one field record for the character: claims a free g_SpawnedActors slot, writes the type byte at +0x05, the caller's type at +0x01, the 16.16 position words at +0x34/+0x38, the ground height at +0x3E and clears the link byte at +0x0B. */
MATCH void PlChar_SpawnActor(u8 type, s32 x, s32 y) {
    u8 slot;

    slot = Actor_FindFreeSpawned();
    if (slot != GAME_NONE) {
        g_SpawnedActors[slot].header.flags     = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[slot].type             = 0x34;
        g_SpawnedActors[slot].header.mode      = type;
        g_SpawnedActors[slot].pos.x.fixed      = TO_COORD(x);
        g_SpawnedActors[slot].pos.y.fixed      = TO_COORD(y);
        COORD_INT(g_SpawnedActors[slot].pos.z) = Area_HeightSample(g_SpawnedActors[slot].pos.x.fixed, g_SpawnedActors[slot].pos.y.fixed) + 0x100;
        g_SpawnedActors[slot].link             = 0;
    }
}

/* Probes the route cell the character stands in; returns nonzero when any probe hits. */
MATCH s32 PlChar_CheckFacingCell(void) {
    s32 cx;
    s32 cy;
    u8  hit;

    cx  = SELF(Actor)->pos.x.fixed + g_FacingStepOffsets[SELF(Actor)->direction].x * 2;
    cy  = SELF(Actor)->pos.y.fixed + g_FacingStepOffsets[SELF(Actor)->direction].y * 2;
    hit = Actor_FindInRange(cx, cy, 0) != -1;
    if ((Area_CellGetCode(FIX_INT(cx), FIX_INT(cy)) & BYTE_MASK) == 0xF2) {
        hit = 1;
    }
    if ((cx & HALF_MASK) != 0) {
        if ((Area_CellGetCode((s16)(FIX_INT(cx) + 1), FIX_INT(cy)) & BYTE_MASK) == 0xF2) {
            hit = 1;
        }
    }
    if ((cy & HALF_MASK) != 0) {
        if ((Area_CellGetCode(FIX_INT(cx), (s16)(FIX_INT(cy) + 1)) & BYTE_MASK) == 0xF2) {
            hit = 1;
        }
    }
    return hit;
}
