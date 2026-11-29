#include "engine/game/00/game_00.h"

/* func_801B7C10 */
MATCH void Party_LadderUpDismount(void) {
    if (Area_ClimbDismountRise() & BYTE_MASK) {
        SELF(Actor)->unk_04++;
    }
}
