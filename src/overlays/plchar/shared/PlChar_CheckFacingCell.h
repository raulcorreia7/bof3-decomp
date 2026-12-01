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
