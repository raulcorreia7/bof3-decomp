/* While the actor's slide counter (0x0A) runs, moves it along the diagonal by the current entry of the offset table and lowers the field scroll by 2; at zero it clears the slide flag (0x04). */
/* AREA_SLIDE_ACTOR_STEP (area068 0x801F3B9C, area068 0x801F3CB0, area069 0x801F2C88) */
#define AREA_SLIDE_ACTOR_STEP(OFFSETS)                                  \
    Actor* work;                                                        \
    work = SELF(Actor);                                                 \
    if (work->counter != 0) {                                           \
        work->pos.x.fixed += Shl32((OFFSETS)[work->counter & 0xF], 11); \
        work->pos.y.fixed -= Shl32((OFFSETS)[work->counter & 0xF], 11); \
        work->counter -= 1;                                             \
        g_GameState->u.field.slide_counter -= 2;                        \
    } else {                                                            \
        work->vars[1] = 0;                                              \
    }
