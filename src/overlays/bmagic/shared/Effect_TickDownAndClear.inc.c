/* Count the active battler's effect ticker down and clear the effect work record. */
/* Effect_TickDownAndClear (magic012, magic015, magic038, magic045, magic054, magic115, magic138),
   Effect_TickDownAndClear_801EF8A4 (magic045), Effect_TickDownAndClear_801EF888 (magic115) */
#define EFFECT_TICK_DOWN_AND_CLEAR() \
    BMAGIC_TICK_EFFECT_WORK();       \
    Effect_Reset()

/* func_801EF338 (magic058), func_801EF3D8 (magic045), func_801EF5C4 (magic115), func_801EF624 (magic054), func_801EF670 (magic012), func_801EF6F8 (magic138), func_801EF884 (magic038), func_801EFA50 (magic069), func_801F0300 (magic015) */
MATCH void Effect_TickDownAndClear(void) {
    EFFECT_TICK_DOWN_AND_CLEAR();
}
