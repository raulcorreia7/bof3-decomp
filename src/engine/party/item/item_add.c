#include "engine/slus/slus.h"
#include "hooks/mods.h"

/* Adds value to the matching key slot, capping at 99; inserts a new slot and flags scratch on success. */
/* func_801650B4 */
MATCH bool Item_Add(s32 category, u8 item_id, s32 amount, s32 unused) {
    u8  key;
    u8  count = amount;
    u8  limit;
    u8* keys;
    u8* vals;
    s32 i;
    u8  current;

    HOOK_FUNC(HOOK_FUNC_ITEM_ADD, bool, category, item_id, amount);
    key = (item_id & BYTE_MASK);
    if (key == 0) {
        return false;
    }
    if (count == 0) {
        return false;
    }
    limit                       = HOOK_VALUE(HOOK_LIMIT_ITEM, 99);
    g_ScratchPad.cells.bytes[0] = 0;
    keys                        = g_ItemCategoryIds[category & BYTE_MASK];
    vals                        = g_ItemCategoryCounts[category & BYTE_MASK];
    i                           = 0;
    do {
        if (*keys == key) {
            current = *vals;
            if ((current + count) <= limit) {
                *vals = (current + count);
                (void)HOOK_EVENT(HOOK_ITEM_GAINED, category & BYTE_MASK, item_id, count);
#if HOOK_PROVIDER_ENABLED
                Item_ApplyAutoSort((u8)(category & BYTE_MASK));
#endif
                return true;
            }
            *vals = limit;
            return false;
        }
        keys++;
        i++;
        vals++;
    } while ((i & BYTE_MASK) < 128U);
    i    = 0;
    keys = g_ItemCategoryIds[category & BYTE_MASK];
    vals = g_ItemCategoryCounts[category & BYTE_MASK];
    do {
        if ((*keys == 0) || (*vals == 0)) {
            *keys                       = item_id;
            *vals                       = count;
            g_ScratchPad.cells.bytes[0] = 1;
            (void)HOOK_EVENT(HOOK_ITEM_GAINED, category & BYTE_MASK, item_id, count);
#if HOOK_PROVIDER_ENABLED
            Item_ApplyAutoSort((u8)(category & BYTE_MASK));
#endif
            return true;
        }
        keys++;
        i++;
        vals++;
    } while ((i & BYTE_MASK) < 128U);
    return false;
}

#if HOOK_PROVIDER_ENABLED
static bool Item_SortOrderValid(u8 category, s32 order) {
    switch (category) {
        case ITEM_CATEGORY_ITEM:
            return order == HOOK_SORT_ORDER_ITEM_NORMAL || order == HOOK_SORT_ORDER_ITEM_COMBAT;
        case ITEM_CATEGORY_WEAPON:
            return order == HOOK_SORT_ORDER_WEAPON_POWER;
        case ITEM_CATEGORY_ARMOR:
            return order == HOOK_SORT_ORDER_ARMOR_DEFENSE || order == HOOK_SORT_ORDER_KIND;
        case ITEM_CATEGORY_ACCESSORY:
            return order == HOOK_SORT_ORDER_KIND;
        default:
            return false;
    }
}

static bool Item_SortShouldSwap(u8 category, s32 order, u8 left, u8 right) {
    switch (order) {
        case HOOK_SORT_ORDER_ITEM_NORMAL:
            return !(g_Items[left].flags & ITEM_TARGET_BOTH) && (g_Items[right].flags & ITEM_TARGET_BOTH);
        case HOOK_SORT_ORDER_ITEM_COMBAT:
            return !(g_Items[left].flags & ITEM_TARGET_SELECTABLE) && (g_Items[right].flags & ITEM_TARGET_SELECTABLE);
        case HOOK_SORT_ORDER_WEAPON_POWER:
            return g_Weapons[left].power < g_Weapons[right].power;
        case HOOK_SORT_ORDER_ARMOR_DEFENSE:
            return g_Armors[left].power < g_Armors[right].power;
        case HOOK_SORT_ORDER_KIND:
            return (u8)Item_GetIcon((ItemCategory)category, left) > (u8)Item_GetIcon((ItemCategory)category, right);
        default:
            return false;
    }
}

void Item_ApplyAutoSort(u8 category) {
    s32 order;
    u8* ids;
    u8* counts;
    u8  i;
    u8  j;
    u8  tmp;

    if (category > ITEM_CATEGORY_ACCESSORY) {
        return;
    }
    order = HOOK_VALUE(HOOK_SORT_ORDER, HOOK_SORT_ORDER_NONE, (s32)category);
    if (!Item_SortOrderValid(category, order)) {
        return;
    }
    ids    = g_ItemCategoryIds[category];
    counts = g_ItemCategoryCounts[category];
    for (i = 0; i < INV_SLOTS_PER_CATEGORY - 1; i++) {
        for (j = 0; j < INV_SLOTS_PER_CATEGORY - 1 - i; j++) {
            if (ids[j] == 0 && ids[j + 1] != 0) {
                tmp           = ids[j];
                ids[j]        = ids[j + 1];
                ids[j + 1]    = tmp;
                tmp           = counts[j];
                counts[j]     = counts[j + 1];
                counts[j + 1] = tmp;
            }
        }
    }
    for (i = 0; i < INV_SLOTS_PER_CATEGORY - 1; i++) {
        for (j = 0; j < INV_SLOTS_PER_CATEGORY - 1 - i; j++) {
            if (ids[j] != 0 && ids[j + 1] != 0 && Item_SortShouldSwap(category, order, ids[j], ids[j + 1])) {
                tmp           = ids[j];
                ids[j]        = ids[j + 1];
                ids[j + 1]    = tmp;
                tmp           = counts[j];
                counts[j]     = counts[j + 1];
                counts[j + 1] = tmp;
            }
        }
    }
}

void Item_ApplyAutoSortAll(void) {
    u8 category;

    for (category = ITEM_CATEGORY_ITEM; category <= ITEM_CATEGORY_ACCESSORY; category++) {
        Item_ApplyAutoSort(category);
    }
}
#endif
