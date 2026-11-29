#include "engine/slus/slus.h"

/* Scans the 0x10-stride slot table at D_80145DA0 and hands the index of every entry whose key word equals owner to GFX_PaletteFreeSlot. */
MATCH void GFX_PaletteFreeSlotOwner(void* owner) {
    s32   index;
    s32   offset;
    void* key;

    key    = owner;
    index  = 0;
    offset = 0;
    do {
        if (*(void**)(((u8*)&D_80145DA0) + offset) == key) {
            GFX_PaletteFreeSlot(index & BYTE_MASK);
        }
        index += 1;
        offset += 0x10;
    } while (index < 8);
}
