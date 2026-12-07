/* Advance the work-area timer; once it reaches 8, step the origin counter and keep counting. */
/* func_801F3568 */
MATCH static void Area_ActorAdvanceTimer(void) {
    Actor* work;

    work = SELF(Actor);
    if (work->timer >= 8) {
        work->header.step++;
    }
    work = SELF(Actor);
    work->timer++;
}
