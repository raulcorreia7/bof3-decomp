#include "engine/slus/slus.h"
#include "menu/save_data.h"

/* Advances the record halfword toward its limit by delta, clamping at the limit. */
/* func_8016534C */
MATCH s32 Char_APRestore(s32 character_index, s32 amount, s32 use_battle_copy) {
    Character* rec;
    s32        current;
    s32        limit;

    if ((use_battle_copy & BYTE_MASK) == 0) {
        rec = &g_SaveData.characters[character_index & BYTE_MASK];
    } else {
        rec = &g_Game.members[character_index & BYTE_MASK].chr;
    }
    current = rec->ap;
    if (current == rec->stats.max_ap) {
        return 0;
    }
    rec->ap = (u16)(current + amount);
    limit   = rec->stats.max_ap;
    if (((u32)limit < (u32)((current + amount) & HALF_MASK)) || ((amount & HALF_MASK) == 0)) {
        rec->ap = limit;
    }
    return 1;
}
