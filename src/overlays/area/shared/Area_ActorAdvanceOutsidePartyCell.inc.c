/* Advances the work state when the party position is outside the work cell: the first axis alone decides, and the second axis keeps the work in place when the party stands in either half-cell of it. Unlike Area_ActorAdvanceWhenPartyAway this member returns without the area update. The cell is whole-cell fixed point in the scratch work and the party position is g_Game.members[0].pos.x.fixed/g_Game.members[0].pos.y.fixed. */
/* func_801F2FB0 (area147/13), func_801F3020 (area148/13), func_801F3F84 (area170/13) */
MATCH void Area_ActorAdvanceOutsidePartyCell(void) {
    Actor* work;

    work = SELF(Actor);
    if (work->direction != 0) {
        if (abs(g_Game.members[0].pos.y.fixed - ((((s32)COORD_INT(work->pos.y) + 1) << 16) | 0x8000)) > TO_COORD(2)) {
            goto advance;
        }
        if (abs(g_Game.members[0].pos.x.fixed - TO_COORD((s32)COORD_INT(work->pos.x))) <= TO_COORD(2)) {
            return;
        }
        if (abs(g_Game.members[0].pos.x.fixed - TO_COORD(((s32)COORD_INT(work->pos.x) + 1))) <= TO_COORD(2)) {
            return;
        }
    } else {
        if (abs(g_Game.members[0].pos.x.fixed - ((((s32)COORD_INT(work->pos.x) + 1) << 16) | 0x8000)) > TO_COORD(2)) {
            goto advance;
        }
        if (abs(g_Game.members[0].pos.y.fixed - TO_COORD((s32)COORD_INT(work->pos.y))) <= TO_COORD(2)) {
            return;
        }
        if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(((s32)COORD_INT(work->pos.y) + 1))) <= TO_COORD(2)) {
            return;
        }
    }
advance:
    work->header.step++;
}
