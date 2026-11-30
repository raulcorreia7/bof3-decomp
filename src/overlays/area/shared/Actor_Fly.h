/* Flies the flock member across the map by its velocity, then runs the area projection and update; frees it once it has been on screen and leaves. */
/* func_801F4528 (area016), func_801F4528 (area045), func_801F4494 (area151), func_801F4528 (area115),
   func_801F453C (area121), func_801F4558 (area087), func_801F4560 (area065), func_801F5088 (area088),
   func_801F445C (area033), func_801F43E8 (area152) */
MATCH void Actor_Fly(void) {
    Actor* work;
    Actor* scratch;

    scratch = SELF(Actor);
    if (scratch->param.unk_0B != 0) {
        if ((scratch->header.flags & ACTOR_FLAG_OFFSCREEN) != 0) {
            Actor_Clear();
            return;
        }
    } else if ((scratch->header.flags & ACTOR_FLAG_OFFSCREEN) == 0) {
        scratch->param.unk_0B = 1;
    }

    work = SELF(Actor);
    work->pos.x.fixed += work->vel.x;
    work->pos.y.fixed += work->vel.y;
    Script_AnimStepLoop();
    Area_AddGridActor();
}
