/* Draws the fifteen floor tile quads of the payload at a depth and height. */
/* func_801F2F3C (area095), func_801F2ECC (area096) */
MATCH static void Area_FloorTilesDraw(s32 depth, s32 height) {
    SVECTOR* quad;
    u8*      prim;
    long     p;
    long     flag;
    s32      i;

    i    = 0;
    quad = g_ScratchPadVectors;
    do {
        prim = g_GfxPrimCursor;
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        quad[0].vx = quad[2].vx = (g_AreaFloorTileCells[i].x << 7) - (AREA_CELL_ORIGIN + AREA_CELL_HALF);
        quad[0].vy = quad[1].vy = ((g_AreaFloorTileCells[i].y - 0x80) << 7) - (s16)(height + AREA_CELL_HALF);
        quad[1].vx = quad[3].vx = ((g_AreaFloorTileCells[i].x - 0x80) << 7) | AREA_CELL_HALF;
        quad[2].vy = quad[3].vy = ((g_AreaFloorTileCells[i].y - 0x80) << 7) + (s16)(height - AREA_CELL_HALF);
        quad[0].vz = quad[1].vz = quad[2].vz = quad[3].vz = depth;
        RotTransPers4(&quad[0], &quad[1], &quad[2], &quad[3], (long*)(prim + 8), (long*)(prim + 0x10), (long*)(prim + 0x18), (long*)(prim + 0x20), &p, &flag);
        Area_ApplyTileToQuad(AREA_QUAD_PART_WORD | (height << 16), prim, 1);
        Area_CellAddPrim(TO_COORD(g_AreaFloorTileCells[i].x), TO_COORD(g_AreaFloorTileCells[i].y), g_AreaFloorTileCells[i].z, sizeof(POLY_FT4));
        i++;
    } while (i < AREA_PAYLOAD_QUAD_COUNT);
}

/* Rewinds the script cursor when the spawned actor at (0x41, 0x3A) is in use, or when the first party member is in field mode 0x12B; otherwise calls Scene_SetupParty(0). */
/* func_801F30E8 (area095/13), func_801F3078 (area096/13) */
#define AREA_REWIND_CURSOR_FOR_SPAWNED_ACTOR_BODY()                                                                                                                    \
    u8 i;                                                                                                                                                              \
                                                                                                                                                                       \
    for (i = 0; i < ACTOR_SLOT_COUNT; i++) {                                                                                                                           \
        if ((g_SpawnedActors[i].header.flags & ACTOR_FLAG_IN_USE) && g_SpawnedActors[i].pos.x.part.integer == 0x41 && g_SpawnedActors[i].pos.y.part.integer == 0x3A) { \
            break;                                                                                                                                                     \
        }                                                                                                                                                              \
    }                                                                                                                                                                  \
    if (i != ACTOR_SLOT_COUNT) {                                                                                                                                       \
        g_ScriptState->cursor -= 2;                                                                                                                                    \
    } else if (g_Game.members[0].u.field.mode.unsigned_value != 0) {                                                                                                   \
        g_ScriptState->cursor -= 2;                                                                                                                                    \
        Game_SetScriptActive();                                                                                                                                        \
    } else {                                                                                                                                                           \
        Scene_SetupParty(0);                                                                                                                                           \
    }
