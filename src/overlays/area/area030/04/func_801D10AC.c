#include "area030_04.h"

/* Grows the three AREA030 scratch bytes by 0x10 and, once the first
 * one reaches -0x40, clears them and the scratch flags before stepping the
 * scratch state, then defers to the AREA030 handler. */
MATCH void func_801D10AC(void) {
    SELF(FishingState)->tint.r += 0x10;
    SELF(FishingState)->tint.g += 0x10;
    SELF(FishingState)->tint.b += 0x10;

    if (SELF(FishingState)->tint.r >= -0x40) {
        SELF(FishingState)->tint.r = 0;
        SELF(FishingState)->tint.g = 0;
        SELF(FishingState)->tint.b = 0;
        SELF(FishingState)->flags &= ~ACTOR_FLAG_SEMI_TRANSPARENT;
        SELF(FishingState)->saved_value_27 = SELF(FishingState)->saved_index;
        SELF(FishingState)->sub_index      = 0;
        SELF(FishingState)->mode_index++;
    }
    func_801D11C0();
}
