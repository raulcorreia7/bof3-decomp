#include "engine/game/00/game_00.h"

/* func_801B7DFC */
MATCH void Party_LadderDownTurnWait(void) {
    if (Area_ClimbMountTurnWait() & BYTE_MASK) {
        SELF(Actor)->unk_04 = 4;
    }
}
