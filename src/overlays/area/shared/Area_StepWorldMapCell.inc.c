/* Classifies the party leader's target world-map cell code and dispatches the current mode handler. */
/* func_801F2E20 (area033), func_801F2E5C (area151) */
#define AREA_STEP_WORLDMAP_CELL(handlers)                                                                                       \
    s32 x;                                                                                                                      \
    s32 y;                                                                                                                      \
    s32 scaled;                                                                                                                 \
    u8* scratch;                                                                                                                \
    scaled                  = g_Game.members[0].vars[0] * g_Game.members[0].arg.count;                                          \
    x                       = FIX_INT(g_Game.members[0].pos.x.fixed + scaled);                                                  \
    y                       = FIX_INT(g_Game.members[0].pos.y.fixed + g_Game.members[0].vars[1] * g_Game.members[0].arg.count); \
    scratch                 = SELF(u8);                                                                                         \
    *(s32*)(scratch + 0x0C) = x;                                                                                                \
    *(s32*)(scratch + 0x10) = y;                                                                                                \
    if ((Area_CellGetCode(x, y) & BYTE_MASK) == 0xA1) {                                                                         \
        SELF(Actor)->param.value = 1;                                                                                           \
    } else if ((Area_CellGetCode(x, y) & BYTE_MASK) == 0xA0) {                                                                  \
        SELF(Actor)->param.value = 2;                                                                                           \
    } else if ((Area_CellGetCode(x, y) & BYTE_MASK) == 0xAE) {                                                                  \
        SELF(Actor)->param.value = 3;                                                                                           \
    } else if (g_Game.walk_flags & AREA_WALK_TRANSITION) {                                                                      \
        SELF(Actor)->param.value = 4;                                                                                           \
    } else {                                                                                                                    \
        SELF(Actor)->param.value = 0;                                                                                           \
    }                                                                                                                           \
    (handlers)[SELF(Actor)->header.mode]()
