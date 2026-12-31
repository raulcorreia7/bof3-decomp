#include "engine/slus/slus.h"

/* An actor palette goes to GAME_PALETTE_STAGE + slot * 0x40 (arena row 15), so slot n's CLUT is VRAM (32 n mod 256, 495 + 32 n / 256); the second copy is the working copy. */
/* func_80166C48 */
MATCH void GFX_PaletteLoad(u8* dest, s32 field) {
    CharacterSpritesSection* section;
    u8*                      table;
    u8*                      src;
    u8*                      second;
    s32                      index;
    u16                      color;

    ReturnIfNull(dest);
    ReturnIfNull(SELF(Actor));
    section = (CharacterSpritesSection*)SELF(Actor)->sprite_section;
    ReturnIfNull(section);
    table  = (u8*)section + section->palette_offset;
    src    = table + Port_ReadLE32(table + (field & BYTE_MASK) * 4);
    second = PORT_EXPR(dest + 0x4000, MEM_PTR(u8, PSX_ARENA_PALETTE_WORK) + (dest - MEM_PTR(u8, PSX_ARENA_PALETTE)));
    for (index = 0; index < 32; index++) {
        color = Port_ReadLE16(src);
        Port_WriteLE16(dest, color);
        src += 2;
        dest += 2;
        Port_WriteLE16(second, color);
        second += 2;
    }
    g_GfxPalettePending = 1;
}
