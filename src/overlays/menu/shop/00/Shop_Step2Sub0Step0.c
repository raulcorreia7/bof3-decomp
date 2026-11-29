#include "shop_00.h"

/* func_801D115C */
MATCH void Shop_Step2Sub0Step0(void) {
    u8  index;
    s32 offset;
    s32 result;

    func_801D3710();
    D_80148654 = 6;
    D_801E6058 = 0;
    D_80148652 += 1;
    for (index = 0; index < D_8018E7CC[0]; index++) {
        offset = index * 2;
        result = Item_GetIcon(*(D_8018E7CC + offset + 1), *(D_8018E7CC + offset + 2)) - ITEM_TYPE_FISHING_LURE;
        if ((*(D_8018E7CC + offset + 1) != 0) && ((result & BYTE_MASK) >= ITEM_FISHING_GEAR_COUNT)) {
            D_801E6058 = 1;
            break;
        }
    }
    func_801D3560(&g_ShopPricePercent);
}
