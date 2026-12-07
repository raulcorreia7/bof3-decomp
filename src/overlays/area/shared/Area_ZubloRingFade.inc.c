/* Shrinks the Zublo ring until its timer ends, then clears the actor.
 * Members: area103/13 func_801F3860, area132/13 func_801F31EC, area134/13 func_801F44C0; verify all three. */
#define AREA_ZUBLO_RING_FADE(draw_ring)                                                                                 \
    if (--SELF(Actor)->timer == 0) {                                                                                    \
        Actor_Clear();                                                                                                  \
    } else {                                                                                                            \
        /* FAKE: gravity is s32 but asm accesses offset 0x20 as u16; active_flags is u8 but asm accesses 0x24 as s32 */ \
        LOHU(SELF(Actor)->gravity) -= 0x200;                                                                            \
        LOW(SELF(Actor)->active_flags) -= 0x100000;                                                                     \
        draw_ring();                                                                                                    \
    }
