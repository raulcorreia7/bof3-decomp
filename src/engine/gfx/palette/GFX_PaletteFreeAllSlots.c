#include "engine/slus/slus.h"

/* Hands every slot index 0..7 of the D_80145DA0 table to GFX_PaletteFreeSlot (refresh-all). */
MATCH void GFX_PaletteFreeAllSlots(void) {
    s32 index;

    for (index = 0; index < 8; index++) {
        GFX_PaletteFreeSlot(index & BYTE_MASK);
    }
}
