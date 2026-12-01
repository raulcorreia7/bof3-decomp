/* The actor pace by the party step bits. */
#include "engine/game/00/game_00.h"

/* func_801A225C */
/* Pace of steps 0 to 3: starts every move at once and sets its frame count from the speed. */
MATCH s32 Actor_PaceFree(s32 unused, s32 divisor, s32 flag_bits) {
    Actor* work;

    if (flag_bits & 0x2) {
        work          = SELF(Actor);
        work->timer   = (0x20 / (divisor & BYTE_MASK));
        work          = SELF(Actor);
        work->counter = (work->timer >> 1);
    }
    return 1;
}

/* func_801A22CC */
/* Pace of step 4: adds one move to the move counter when bit 0 of the party step count changed. */
MATCH s32 Actor_PaceByPartyStep(Actor* value_a, s32 value_b, u8 flag_bits) {
    return Game_AddStepByFlag(1u, value_a, value_b, flag_bits);
}

/* func_801A239C */
/* Pace of step 5: adds two moves to the move counter when bit 0 of the party step count changed. */
MATCH s32 Actor_PaceByPartyStepDouble(Actor* value_a, s32 value_b, u8 flag_bits) {
    return Game_AddStepByFlag(2u, value_a, value_b, flag_bits);
}

/* func_801A246C */
/* Pace of step 6: adds one move to the move counter when bit 1 of the party step count changed. */
MATCH s32 Actor_PaceByPartyStepBit1(s32 value_a, s32 value_b, s32 flag_bits) {
    /* FAKE: retail keeps the original flag_bits in a3 across the bit-0 test; the allocator coalesces the copy without the pin. */
    u16 saved;
    /* FAKE: retail computes the merged bit-1 test into v0 so both branch delay slots carry it; the allocator otherwise places it in a3. */
    s32 flags;
    u8  count;
    u8* work;

    saved = flag_bits;
    flag_bits &= 1;
    if (flag_bits != 0) {
        if ((g_ScenarioState.unk_08 & 0x2) != (g_EncounterSteps & 0x2)) {
            count = FIELD(u8, value_a, 0x7Bu);
            if (count < 0xFAu) {
                FIELD(u8, value_a, 0x7Bu) = (count + 1u);
            }
            return 1;
        }
    }
    flags = saved & 0x2;
    if (flags != 0) {
        if (FIELD(u8, value_a, 0x7Bu) != 0u) {
            work      = SELF(u8);
            work[9]   = (0x20 / (value_b & BYTE_MASK));
            work      = SELF(u8);
            work[0xA] = (work[9] >> 1);
        }
    }
    return 0;
}
