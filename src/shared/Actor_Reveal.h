/* Keeps the actor slot referenced at the work byte 0x0B hidden while the timer at byte 0x09 counts down; at zero the slot is shown again, the two actor slots referenced at the work bytes 0x03 and 0x04 are cleared and the handler index at byte 0x01 is set to 2. */
/* func_801F3480 (area032), func_801F78E0 (scena03) */
MATCH void Actor_Reveal(void) {
    u8* work;

    work = SELF(u8);
    if (work[9] != 0) {
        g_Actors[work[11]].header.flags |= ACTOR_FLAG_HIDDEN;
        SELF(Actor)->timer -= 1;
    } else {
        g_Actors[work[11]].header.flags &= ~ACTOR_FLAG_HIDDEN;
        g_Actors[SELF(Actor)->vars[0]].header.flags = 0;
        g_Actors[SELF(Actor)->vars[1]].header.flags = 0;
        SELF(Actor)->header.mode                    = 2;
    }
}
