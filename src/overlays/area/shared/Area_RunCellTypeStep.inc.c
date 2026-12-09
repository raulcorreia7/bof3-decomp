/* Sets the step type from the cell under the lead party member's next position (1, 2 or 3 for cell codes 0xA1, 0xA0 or 0xAE, 4 for a walk transition, else 0), then runs the handler of the current mode. */
/* AREA_RUN_CELL_TYPE_STEP (area065 0x801F2F24, area087 0x801F2F20, area088 0x801F3A50, area115 0x801F2EF0, area121
 * 0x801F2F04) */
/* The step stores after the cell test re-read the work cell: the compiler must assume a call may have changed it.
 * A statement macro: the inline form moves bytes. */
#define AREA_RUN_CELL_TYPE_STEP(HANDLERS)                                                                           \
    s32    x;                                                                                                       \
    s32    y;                                                                                                       \
    s32    scaled;                                                                                                  \
    Actor* work;                                                                                                    \
    scaled      = g_Game.members[0].vars[0] * g_Game.members[0].arg.count;                                          \
    x           = FIX_INT(g_Game.members[0].pos.x.fixed + scaled);                                                  \
    y           = FIX_INT(g_Game.members[0].pos.y.fixed + g_Game.members[0].vars[1] * g_Game.members[0].arg.count); \
    work        = SELF(Actor);                                                                                      \
    work->vel.x = x;                                                                                                \
    work->vel.y = y;                                                                                                \
    if ((Area_CellGetCode(x, y) & BYTE_MASK) == 0xA1) {                                                             \
        SELF(Actor)->param.value = 1;                                                                               \
    } else if ((Area_CellGetCode(x, y) & BYTE_MASK) == 0xA0) {                                                      \
        SELF(Actor)->param.value = 2;                                                                               \
    } else if ((Area_CellGetCode(x, y) & BYTE_MASK) == 0xAE) {                                                      \
        SELF(Actor)->param.value = 3;                                                                               \
    } else if (g_Game.walk_flags & AREA_WALK_TRANSITION) {                                                          \
        SELF(Actor)->param.value = 4;                                                                               \
    } else {                                                                                                        \
        SELF(Actor)->param.value = 0;                                                                               \
    }                                                                                                               \
    CALL_GUEST(HANDLERS[SELF(Actor)->header.mode])();
