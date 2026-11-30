/* The palette upload, copy and slot release. */
#include "engine/slus/slus.h"

/* Refreshes the stage palette to VRAM when the stage serial is set, then clears the serial. */
MATCH void GFX_PaletteUpload(void) {
    RECT rect;

    setRECT(&rect, 0, STAGE_PALETTE_Y, AREA_PALETTE_COLORS, AREA_PALETTE_ROWS);
    if (g_GfxPalettePending != 0) {
        LoadImage(&rect, (u_long*)AREA_PALETTE_WORK);
        g_GfxPalettePending = 0;
    }
}

/* Clears the four 0x200-byte rows 0x1C..0x1F of the 0x80033800 palette work area, then copies all 0x20 rows of that area into the palette destination at g_GraphicsPaletteDest. */
MATCH void GFX_PaletteReset(void) {
    u16  row;
    u16  column;
    u16* row_base;

    for (row = AREA_PALETTE_ROWS - 4; row < AREA_PALETTE_ROWS; row++) {
        column   = 0;
        row_base = (u16*)((u8*)MEM_PTR(const u16, AREA_PALETTE_ARENA) + row * AREA_PALETTE_ROW);
        while (column < AREA_PALETTE_COLORS) {
            row_base[column] = 0;
            column++;
        }
    }

    for (row = 0; row < AREA_PALETTE_ROWS; row++) {
        memcpy((u8*)g_GraphicsPaletteDest + row * AREA_PALETTE_ROW, (u8*)MEM_PTR(const u16, AREA_PALETTE_ARENA) + row * AREA_PALETTE_ROW, AREA_PALETTE_ROW);
    }
}

/* Copies 0x100 halfwords from the 0x80033800 bank into the 0x80037800 bank for the 0x200-stride slot selected by slot, then marks the copy complete. */
MATCH void GFX_PaletteCopy(s32 slot) {
    u32        count;
    u16*       dest;
    const u16* src;
    u16*       base_dest;
    const u16* base_src;
    u32        offset;

    count     = 0u;
    base_dest = MEM_PTR(u16, AREA_PALETTE_WORK);
    base_src  = MEM_PTR(const u16, 0x80033800u);
    offset    = (slot & BYTE_MASK) * 0x100u;
    dest      = base_dest + offset;
    src       = base_src + offset;
    do {
        *dest++ = *src++;
        count++;
    } while (count < 256u);
    g_GfxPalettePending = 1u;
}

/* Resets the palette work area: clears the flag byte of each of the 32 0x0C-byte palette work records, then fills the four 16-byte palette maps with 0xFF. */
MATCH void GFX_PaletteResetFades(void) {
    u8  entry;
    u8  row;
    u8  column;
    u8* map;

    for (entry = 0; entry < PALETTE_FADE_COUNT; entry++) {
        g_PaletteFades[entry].flags = 0;
    }

    for (row = 0; row < PALETTE_MAP_ROWS; row++) {
        column = 0;
        map    = g_PaletteCells[row];
        do {
            map[column] = 0xFF;
            column++;
        } while (column < 16u);
    }
}

/* Clears the 0x10-stride flag byte selected by slot when its bit 0 is set. */
MATCH void GFX_PaletteFreeSlot(s32 slot) {
    if (g_PaletteAnimations[slot & BYTE_MASK].flags & 0x1u) {
        g_PaletteAnimations[slot & BYTE_MASK].flags = 0u;
    }
}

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

/* Hands every slot index 0..7 of the D_80145DA0 table to GFX_PaletteFreeSlot (refresh-all). */
MATCH void GFX_PaletteFreeAllSlots(void) {
    s32 index;

    for (index = 0; index < 8; index++) {
        GFX_PaletteFreeSlot(index & BYTE_MASK);
    }
}
