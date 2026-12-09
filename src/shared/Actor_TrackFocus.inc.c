/* Builds a GTE vertex from the party focus position, projects it with RotTransPers into the ordering-table screen buffer, stores the depth result at the work offset 0x60 and the screen x and y at offsets 0x2E and 0x30, resets the timer at byte 0x09 and advances the handler index at byte 0x01. */
/* func_801F2C48 (area032), func_801F8640 (scena03) */
MATCH void Actor_TrackFocus(void) {
    SVECTOR* vertex;
    u16*     screen;
    s32      depth;
    s32      flag;
    s32      result;
    u16      other;
    Actor*   work;
    Actor*   item;

    vertex                     = g_ScratchPadVectors;
    screen                     = g_ScratchPad.screen;
    vertex->vx                 = (s16)((g_Game.members[0].pos.x.fixed >> 9) - AREA_CELL_ORIGIN);
    g_ScratchPad.vectors[0].vy = (s16)((g_Game.members[0].pos.y.fixed >> 9) - AREA_CELL_ORIGIN);
    g_ScratchPad.vectors[0].vz = (s16)((-COORD_INT(g_Game.members[0].pos.z)) / 2);
    result                     = RotTransPers(vertex, (s32*)screen, &depth, &flag);
    work                       = SELF(Actor);
    work->screen_depth         = result;
    work->screen_x             = screen[0];
    other                      = g_ScratchPad.screen[1];
    work->timer                = 0;
    item                       = SELF(Actor);
    work->screen_y             = other;
    item->header.mode += 1;
}
