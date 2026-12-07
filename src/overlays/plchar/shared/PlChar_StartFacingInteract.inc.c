/* One route step for a field character that takes the step height at face value. */
/* func_801CE770 */
MATCH void PlChar_StartFacingInteract(void) {
    s16 dist;
    s32 x;
    s32 y;

    if ((SELF(Actor)->direction & 1) == 0) {
        SELF(Actor)->direction = (SELF(Actor)->direction - 1) & 7;
        if ((u8)PlChar_CheckFacingCell() == 0) {
            SELF(Actor)->direction = (SELF(Actor)->direction + 2) & 7;
            if ((u8)PlChar_CheckFacingCell() == 0) {
                SELF(Actor)->direction = (SELF(Actor)->direction - 2) & 7;
            }
        }
    }
    x    = SELF(Actor)->pos.x.fixed + g_FacingStepOffsets[SELF(Actor)->direction].x;
    y    = SELF(Actor)->pos.y.fixed + g_FacingStepOffsets[SELF(Actor)->direction].y;
    dist = Area_HeightReadStep(x, y, SELF(Actor)->direction);
    if (g_ScratchPad.cells.bytes[0] != 0 && dist >= 65) {
        Script_Request((SELF(Actor)->direction - 1) / 2 + 0x46);
        SELF(Actor)->header.step++;
    } else {
        SELF(Actor)->rotation = 1;
        x                     = SELF(Actor)->pos.x.fixed + g_FacingStepOffsets[FACING_RIGHT].x;
        y                     = SELF(Actor)->pos.y.fixed + g_FacingStepOffsets[FACING_RIGHT].y;
        dist                  = Area_HeightReadStep(x, y, FACING_RIGHT);
        if (g_ScratchPad.cells.bytes[0] != 0 && dist >= 65 && COORD_INT(SELF(Actor)->pos.z) < Area_HeightRead(x, y)) {
            SELF(Actor)->rotation = 0;
        }
        x    = SELF(Actor)->pos.x.fixed + g_FacingStepOffsets[FACING_DOWN].x;
        y    = SELF(Actor)->pos.y.fixed + g_FacingStepOffsets[FACING_DOWN].y;
        dist = Area_HeightReadStep(x, y, FACING_DOWN);
        if (g_ScratchPad.cells.bytes[0] != 0 && dist >= 65 && COORD_INT(SELF(Actor)->pos.z) < Area_HeightRead(x, y)) {
            SELF(Actor)->rotation = 0;
        }
        /* FAKE: retail reads SND_SEPlay as void(s32). */
        ((void (*)(s32))SND_SEPlay)(SELF(Actor)->script_section + 0x100);
        Script_Request((SELF(Actor)->direction - 1) / 2 + 0x42);
        SELF(Actor)->counter = 5;
    }
    SELF(Actor)->param.value = 0;
    SELF(Actor)->header.step++;
}
