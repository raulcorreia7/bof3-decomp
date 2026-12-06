/* Grows the ring radius toward its limit. */
/* func_801F312C (area132), func_801F4400 (area134) */
MATCH void Area_ZubloRingGrow(void) {
    Actor* work;
    s32    limit;
    u8     timer;

    work = SELF(Actor);
    work->args[1] += 0x1000000;
    limit = work->vel.z + 0x8000000;
    if (limit < work->args[1]) {
        work->args[1] = limit;
    }
    LOHU(SELF(Actor)->gravity) -= 0x200;
    Area_ZubloRingDrawColumn();
    ACTOR_COUNT_DOWN(SELF(Actor), timer, timer);
    if (timer == 0) {
        SELF(Actor)->timer = 16;
        SELF(Actor)->header.mode++;
    }
}
