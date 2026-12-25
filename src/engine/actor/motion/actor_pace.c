/* The actor pace by the party step bits. */
#include "engine/game/00/game_00.h"
#include "platform/seams.h"

/* Adds step moves to the actor's move counter when bit 0 of g_EncounterSteps changed since the last actor update. */
static inline u8 Actor_PaceAddStep(s32 step, Actor* actor, u8 value_b, u8 flag_bits) {
    s32 bit0;
    s32 flags;
    u8  value;
    u8* work;

    bit0 = flag_bits & 1;
    if (bit0 != 0) {
        if ((g_ScenarioState.last_encounter_steps & 0x1) != (g_EncounterSteps & 0x1)) {
            value = actor->move_timer;
            if (value < 0xFAu) {
                actor->move_timer = (u8)(value + step);
            }
            return 1;
        }
    }
    flags = flag_bits & 0x2;
    if (flags != 0) {
        if (actor->move_timer != 0u) {
            work      = SELF(u8);
            work[9]   = (u8)Seam_SafeDiv(0x20, (s32)(value_b & BYTE_MASK));
            work      = SELF(u8);
            work[0xA] = (u8)(work[9] >> 1);
        }
    }
    return 0;
}

/* func_801A225C */
/* Pace of steps 0 to 3: starts every move at once and sets its frame count from the speed. */
/* func_801A225C */
MATCH u8 Actor_PaceFree(Actor* unused, u8 divisor, s32 flag_bits) {
    Actor* work;

    if (flag_bits & 0x2) {
        work          = SELF(Actor);
        work->timer   = Seam_SafeDiv(0x20, divisor & BYTE_MASK);
        work          = SELF(Actor);
        work->counter = (work->timer >> 1);
    }
    return 1;
}

/* func_801A22CC */
/* Pace of step 4: adds one move to the move counter when bit 0 of the party step count changed. */
/* func_801A22CC */
MATCH u8 Actor_PaceByPartyStep(Actor* value_a, u8 value_b, s32 flag_bits) {
    return Actor_PaceAddStep(1u, value_a, value_b, (u8)flag_bits);
}

/* func_801A239C */
/* Pace of step 5: adds two moves to the move counter when bit 0 of the party step count changed. */
/* func_801A239C */
MATCH u8 Actor_PaceByPartyStepDouble(Actor* value_a, u8 value_b, s32 flag_bits) {
    return Actor_PaceAddStep(2u, value_a, value_b, (u8)flag_bits);
}

/* func_801A246C */
/* Pace of step 6: adds one move to the move counter when bit 1 of the party step count changed. */
/* func_801A246C */
MATCH u8 Actor_PaceByPartyStepBit1(Actor* value_a, u8 value_b, s32 flag_bits) {
    /* FAKE: retail keeps the original flag_bits in a3 across the bit-0 test; the allocator coalesces the copy without the pin. */
    u16 saved;
    /* FAKE: retail computes the merged bit-1 test into v0 so both branch delay slots carry it; the allocator otherwise places it in a3. */
    s32 flags;
    u8  count;
    u8* work;

    saved = flag_bits;
    flag_bits &= 1;
    if (flag_bits != 0) {
        if ((g_ScenarioState.last_encounter_steps & 0x2) != (g_EncounterSteps & 0x2)) {
            count = value_a->move_timer;
            if (count < 0xFAu) {
                value_a->move_timer = (count + 1u);
            }
            return 1;
        }
    }
    flags = saved & 0x2;
    if (flags != 0) {
        if (value_a->move_timer != 0u) {
            work      = SELF(u8);
            work[9]   = Seam_SafeDiv(0x20, value_b & BYTE_MASK);
            work      = SELF(u8);
            work[0xA] = (work[9] >> 1);
        }
    }
    return 0;
}
