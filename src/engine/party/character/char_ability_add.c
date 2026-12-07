#include "engine/slus/slus.h"
#include "menu/save_data.h"

/* Stores the value in the first empty slot of a byte table. */
/* func_801651DC */
MATCH s32 Char_AbilityAdd(s32 ability_id, s32 character_index, s32 to_stock, s32 mode) {
    u8* table;
    s32 limit;
    s32 index;
    s32 type;

    type = ability_id & BYTE_MASK;
    if (type == 0)
        return 0;
    if ((to_stock & BYTE_MASK) == 0) {
        limit = 10;
        table = Char_GetAbilities(character_index, type, mode);
    } else {
        limit = 128;
        table = g_SaveData.ability_stock;
    }
    index = 0;
    if ((limit & BYTE_MASK) != 0) {
        do {
            if (*table == 0) {
                *table = ability_id;
                return 1;
            }
            table++;
            index++;
        } while ((index & BYTE_MASK) < (u32)(limit & BYTE_MASK));
    }
    return 0;
}
