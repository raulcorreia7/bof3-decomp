#include "engine/slus/slus.h"
#include "hooks/mods.h"
#include "hooks/safety.h"
#include "platform/item.h"

/* Adds value to the matching key slot, capping at 99; inserts a new slot and flags scratch on success. */
/* func_801650B4 */
MATCH bool Item_Add(s32 category, u8 item_id, s32 amount, s32 unused) {
    u8  key;
    u8  count = amount;
    u8  limit;
    u8* keys;
    u8* vals;
    u32 i;
    u8  current;

    HOOK_FUNC(HOOK_FUNC_ITEM_ADD, bool, category, item_id, amount);
    key = (item_id & BYTE_MASK);
    if (key == 0) {
        return false;
    }
    if (count == 0) {
        return false;
    }
    limit                       = HOOK_LIMIT_ITEM_CLAMPED();
    g_ScratchPad.cells.bytes[0] = 0;
    ReturnValueIfOob(category & BYTE_MASK, ITEM_CATEGORY_COUNT, false);
    keys = g_ItemCategoryIds[category & BYTE_MASK];
    vals = g_ItemCategoryCounts[category & BYTE_MASK];
    Seam_GuardVitalItemAdd((category & BYTE_MASK) == ITEM_CATEGORY_VITAL, vals, key, &g_ScratchPad.cells.bytes[0],
                           Item_VitalHas, Item_VitalAdd);
    ReturnValueIfNull(keys, false);
    ReturnValueIfNull(vals, false);
    i = 0;
    do {
        if (*keys == key) {
            current = *vals;
            if ((current + count) <= limit) {
                *vals = (current + count);
                (void)HOOK_EVENT(HOOK_ITEM_GAINED, category & BYTE_MASK, item_id, count);
                return true;
            }
            *vals = limit;
            SAFETY_NOTIFY_ITEM_CLAMPED(category & BYTE_MASK, item_id, current, limit);
            return false;
        }
        keys++;
        i++;
        vals++;
    } while ((i & BYTE_MASK) < INV_SLOTS_PER_CATEGORY);
    i    = 0;
    keys = g_ItemCategoryIds[category & BYTE_MASK];
    vals = g_ItemCategoryCounts[category & BYTE_MASK];
    do {
        if ((*keys == 0) || (*vals == 0)) {
            *keys                       = item_id;
            *vals                       = SEAM_EXPR(count, MinU32(count, limit));
            g_ScratchPad.cells.bytes[0] = 1;
            (void)HOOK_EVENT(HOOK_ITEM_GAINED, category & BYTE_MASK, item_id, SEAM_EXPR(count, *vals));
            return true;
        }
        keys++;
        i++;
        vals++;
    } while ((i & BYTE_MASK) < INV_SLOTS_PER_CATEGORY);
    return false;
}
