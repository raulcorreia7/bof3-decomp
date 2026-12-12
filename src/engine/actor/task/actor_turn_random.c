#include "engine/game/00/game_00.h"

/* Turns the current actor to a random odd facing. */
/* func_801A2C10 */
MATCH u8 Actor_TurnRandom(Actor* record) {
    u8  facing;
    s16 next_facing;

    facing      = SELF(Actor)->direction & 0x7;
    /* Retail passes 0x80 to rand. Omitting it drops the s1 save at +0xC. */
    next_facing = (FAKE_CALL_EXTRA_ARG(rand, s32, s32, 0x80) & 0x7) | 0x1;
    if (facing != next_facing) {
        SELF(Actor)->direction = next_facing;
        record->interaction_flags |= 8;
    }
    return SELF(Actor)->direction;
}
