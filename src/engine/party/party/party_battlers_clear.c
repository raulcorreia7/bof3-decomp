/* The battlers clear and reset. */
#include "engine/slus/slus.h"

/* clears the four header bytes of the 0x140-stride record selected by character_index. */
/* func_80166CEC */
MATCH void Party_BattlersClearState(s32 character_index) {
    u32 index;

    index                              = character_index & BYTE_MASK;
    g_Game.members[index].header.mode  = 0;
    g_Game.members[index].header.step  = 0;
    g_Game.members[index].sub.sub_step = 0;
    g_Game.members[index].pick.vars    = 0;
}

/* Clears the mode flag and record fields of the three 0x140-stride slots. */
/* func_80166D34 */
MATCH void Party_BattlersReset(void) {
    s32 index;

    index = 0;
    while ((index & BYTE_MASK) < 3U) {
        g_Game.members[index & BYTE_MASK].header.flags = 0;
        Party_BattlersClearState(index & BYTE_MASK);
        index++;
    }
}

/* Clears the record fields of the three 0x140-stride slots whose mode flag is set. */
/* func_80166D8C */
MATCH void Party_BattlersClearActive(void) {
    s32 index;

    index = 0;
    while ((index & BYTE_MASK) < 3U) {
        if (g_Game.members[index & BYTE_MASK].header.flags != 0) {
            Party_BattlersClearState(index & BYTE_MASK);
        }
        index++;
    }
}
