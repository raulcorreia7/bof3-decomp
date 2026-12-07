#include "engine/slus/slus.h"
#include "menu/save_data.h"

/* Advances the record byte toward its limit by delta, clamping upward at the limit, and restoring the limit when delta is empty. */
/* func_801653DC */
MATCH s32 Char_RestoreWillpower(s32 character_index, s32 amount, s32 mode) {
    Character* rec;
    s32        current;
    s32        limit;

    if ((mode & BYTE_MASK) == 0) {
        rec = &g_SaveData.characters[character_index & BYTE_MASK];
    } else {
        rec = &g_Game.members[character_index & BYTE_MASK].chr;
    }
    current = rec->willpower;
    if (current == rec->stats.willpower) {
        return 0;
    }
    rec->willpower = (u8)(current + amount);
    limit          = rec->stats.willpower;
    if (((u32)limit < (u32)((current + amount) & BYTE_MASK)) || ((amount & BYTE_MASK) == 0)) {
        rec->willpower = limit;
    }
    return 1;
}
