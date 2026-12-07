/* On the Steel Beach map, when running and the actor in the cell ahead faces the same way, queues that actor's
 * interaction and returns; otherwise turns the actor toward a target through PROBE and, when it finds one, runs the
 * field reset calls, lowers the timer, flags field mode 1 and sets step 1. */
#define AREA_STEEL_BEACH_INTERACT_STEP(PROBE)                                            \
    s32 x;                                                                               \
    s32 y;                                                                               \
    s8  slot;                                                                            \
                                                                                         \
    if (g_GameAreaId != AREA_ID_STEEL_BEACH_MAP) {                                       \
        return;                                                                          \
    }                                                                                    \
    x    = SELF(Actor)->pos.x.fixed + g_FacingStepOffsets[SELF(Actor)->direction].x * 2; \
    y    = SELF(Actor)->pos.y.fixed + g_FacingStepOffsets[SELF(Actor)->direction].y * 2; \
    slot = Actor_FindInRange(x, y, 1);                                                   \
    if (g_PadStates[0].held & g_InputMasks[FIELD_INPUT_RUN]) {                           \
        if (SELF(Actor)->direction == (g_Actors[(u8)slot].direction & 0x7)) {            \
            g_Actors[(u8)slot].interaction_flags |= ACTOR_INTERACTION_PENDING;           \
            return;                                                                      \
        }                                                                                \
    }                                                                                    \
    if (PROBE(x, y, (u8)slot) == 0) {                                                    \
        return;                                                                          \
    }                                                                                    \
    Area_RunWalk();                                                                      \
    SELF(Actor)->timer -= 1;                                                             \
    Actor_MovementUpdate();                                                              \
    g_Game.current->u.field.mode.value = 1;                                              \
    SELF(Actor)->header.step           = 1;

/* Shared by 2 units; verify every image after a change. */
/* func_801F4BB0 (area104), func_801F50F4 (area121) */
MATCH static void Area_InteractStep(void) {
    AREA_STEEL_BEACH_INTERACT_STEP(Area_TurnToFreeFacing);
}

/* On the Steel Beach map, when PROBE accepts the actor's cell: runs the field reset calls, lowers the timer, flags field mode 1, sets step 1 and returns 1; otherwise returns 0. */
/* AREA_STEEL_BEACH_PROBE_STEP (area104 0x801F4D24, area121 0x801F5268) */
#define AREA_STEEL_BEACH_PROBE_STEP(PROBE)                                                                                                                                \
    if ((g_GameAreaId != AREA_ID_STEEL_BEACH_MAP) ||                                                                                                                      \
        !(PROBE(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, Actor_FindInRange(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1) & BYTE_MASK) & BYTE_MASK)) { \
        return 0;                                                                                                                                                         \
    }                                                                                                                                                                     \
    Area_RunWalk();                                                                                                                                                       \
    SELF(Actor)->timer -= 1;                                                                                                                                              \
    Actor_MovementUpdate();                                                                                                                                               \
    g_Game.current->u.field.mode.value = 1;                                                                                                                               \
    SELF(Actor)->header.step           = 1;                                                                                                                               \
    return 1;

/* Shared by 2 units; verify every image after a change. */
/* func_801F4D24 (area104), func_801F5268 (area121) */
MATCH static bool Area_TryFreeFacingStep(void) {
    AREA_STEEL_BEACH_PROBE_STEP(Area_TurnToFreeFacing);
}
