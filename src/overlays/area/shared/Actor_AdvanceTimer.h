/* Advance the work-area timer; once it reaches 8, step the origin counter and keep counting. */
MATCH static void Actor_AdvanceTimer(void) {
    Actor* work;

    work = SELF(Actor);
    if (work->timer >= 8) {
        work->header.step++;
    }
    work = SELF(Actor);
    work->timer++;
}
