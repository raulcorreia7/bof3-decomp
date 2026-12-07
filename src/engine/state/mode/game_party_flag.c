/* The party flag test. */
#include "engine/slus/slus.h"
#include "menu/save_data.h"

/* Reports bit 0 of the +0x6F flag of the 0xA4-stride record selected by the byte at *cursor. */
/* func_8015B7F0 */
/* Script condition: the named character has the party flag set. */
/* func_8015B7F0 */
MATCH u8 Game_HasPartyFlag(u8** cursor) {
    s16 flags;

    flags = g_SaveData.characters[**cursor].party_flags;
    if (0x1 & flags) {
        return 1;
    }
    flags = 0;
    return flags;
}

/* Reports bit **cursor of the found-genes mask. */
/* func_8015B83C */
MATCH u8 Game_IsGeneFound(u8** cursor) {
    return SYS_TestFlag((u8*)&g_SaveData.found_genes, **cursor) & BYTE_MASK;
}
