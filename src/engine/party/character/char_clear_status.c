#include "engine/slus/slus.h"
#include "menu/save_data.h"

/* Clears mask bits in a record's status word, reading either the field records (0x80144968, stride 0xA4) or their battle copies (0x80145F04, stride 0x140). */
/* func_801656EC */
MATCH u32 Char_ClearStatus(u8 index, u16 mask, u8 mode) {
    Character* record;
    u16        status;
    Character* store;
    char       i;

    i = index & BYTE_MASK;
    if ((mode & BYTE_MASK) == 0) {
        record = &g_SaveData.characters[i];
    } else {
        record = &g_Game.members[i].chr;
    }
    status = record->status;
    store  = record;
    if ((status & mask) != 0) {
        store->status = status & ~mask;
        return true;
    }
    return false;
}
