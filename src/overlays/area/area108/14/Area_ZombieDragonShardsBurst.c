#include "area108_14.h"

/* func_801F2CC8 */
MATCH void Area_ZombieDragonShardsBurst(void) {
    /* FAKE: unused frame, 16 bytes; pure C compiles a 24-byte frame. */
    FAKE_STACK_PADS(u8, 16);

    Area_ZombieDragonStepPieces();
    if ((Area_ZombieDragonDrawShards() & BYTE_MASK) == 0) {
        SELF(Actor)->header.mode++;
    }
}
