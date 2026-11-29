#include "shop_00.h"

/* func_801D1D60 */
MATCH void Shop_Step2Sub2Step3(void) {
    s32  stock;
    s8*  toggle;
    u16* pad;

    UI_MessageSetVariable(0, 12, Item_GetRecord(g_ShopItemCategory, g_ShopItemId));
    toggle                    = &D_8014865B;
    pad                       = &g_PadStates[0].pressed;
    D_80148340                = 0x49;
    g_UIPanelTasks[21].active = 1;
    g_UIPanelTasks[21].pos.vx = g_UIPanelTasks[0].pos.vx + ((1 - *toggle) * 32) + 0xDE;
    g_UIPanelTasks[21].pos.vy = g_UIPanelTasks[0].pos.vy + 5;
    if (*pad & (PADLright | PADLleft)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        *toggle ^= 1;
    }
    if (*pad & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if (*toggle != 0) {
            u32* zenny;

            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            zenny = &g_Zenny;
            *zenny -= g_ShopItemPrice * g_ShopItemCount;
            Item_Add(g_ShopItemCategory, g_ShopItemId, g_ShopItemCount, 0);
            stock = Item_GetIcon(g_ShopItemCategory, g_ShopItemId);
            if (D_801E6058 != 0 && g_ShopItemCategory != 0 && ((u32)((stock - 0xA) & BYTE_MASK) >= 2)) {
                *toggle    = 1;
                D_80148652 = D_80148652 + 1;
            } else {
                u8* mode;

                mode  = &D_80148652;
                *mode = *mode - 2;
            }
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        D_80148652 -= 2;
        return;
    }
    if (*pad & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        D_80148652 -= 2;
    }
}
