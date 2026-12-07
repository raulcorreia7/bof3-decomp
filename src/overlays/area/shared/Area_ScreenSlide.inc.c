/* Advances the world when the party comes near and updates the area.
 */
/* func_801F2DF4, func_801F2E64 */
MATCH void Area_WorldMapAdvanceAreaWhenPartyNear(void) {
    Area_WorldMapAdvanceWhenPartyNear();
    Area_Update(0);
}

/* Slides the actor screen origin by 0x10 and advances the step at 0x80. */
/* func_801F2F34 (area147) */
/* func_801F2F34 (area147), func_801F2FA4 (area148) */
MATCH void Area_SlideScreenToEdge(void) {
    Actor* work;
    u16    screen_y;
    s16    v;

    work           = SELF(Actor);
    screen_y       = work->screen_y + 0x10;
    work->screen_y = screen_y;
    if ((s16)screen_y >= 0x80) {
        SELF(Actor)->header.step += 1;
    }
    v = SELF(Actor)->sort_key;
    if (v != 0) {
        Area_Update(0);
    } else {
        Area_Update(-1);
    }
}
