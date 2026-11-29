#include "shop_00.h"

/* func_801D163C */
MATCH void Shop_Step2Sub2Step1(void) {
    u8*            entry;
    u8*            pick;
    s32            input;
    s32            held;
    u8             old;
    u8             i;
    u8             choice;
    MenuPanelTask* panel;
    MenuPanelTask* panels;

    entry                    = D_8018E7CC + g_ShopStockIndex * 2;
    g_ShopItemCategory       = entry[1];
    i                        = 0;
    choice                   = entry[2];
    g_UIPanelTasks[8].unk_0A = 0;
    g_ShopItemId             = choice;
    panels                   = &g_UIPanelTasks[3];
    for (; i < (u8)Party_CountOrder(PARTY_ORDER_FIELD); i++) {
        panel         = (MenuPanelTask*)(i * sizeof(MenuPanelTask) + (u32)panels);
        panel->unk_0B = Item_GetIcon(g_ShopItemCategory, g_ShopItemId);
        panel->unk_0C = g_ShopItemId;
    }
    g_UIPanelTasks[0].u.message.id = Item_GetDescription(g_ShopItemCategory, g_ShopItemId);
    g_UIPanelTasks[9].active       = 0;
    if (g_UIPanelTasks[8].state == 0) {
        /* FAKE: block boundary keeps the panel-task stores base-relative off one la. */
        FAKE_ORDER_FENCE();
        g_UIPanelTasks[21].active = 1;
        g_UIPanelTasks[21].pos.vx = (u16)g_UIPanelTasks[8].pos.vx + 4;
        g_UIPanelTasks[21].pos.vy = (u16)g_UIPanelTasks[8].pos.vy + g_ShopStockIndex * 0xD + 0xA;
        D_80148644                = D_8018E7CC;
    }
    input = INPUT_REPEATED(g_PadStates[0].pressed, (PADLup | PADLdown));
    old   = g_ShopStockIndex;
    if (input & PADLup) {
        if ((g_ShopStockIndex = old - 1) < 0) {
            g_ShopStockIndex = *D_8018E7CC - 1;
        }
    } else if (input & PADLdown) {
        if ((g_ShopStockIndex = old + 1) > (s8)*D_8018E7CC - 1) {
            g_ShopStockIndex = 0;
        }
    }
    if ((s8)old != g_ShopStockIndex) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    g_UIPanelTasks[8].unk_0C = g_ShopStockIndex;
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        pick               = D_8018E7CC + g_ShopStockIndex * 2;
        g_ShopItemCategory = pick[1];
        g_ShopItemId       = pick[2];
        g_ShopItemCount    = 1;
        g_ShopItemPrice    = Shop_ApplyPercent(Item_GetPrice(g_ShopItemCategory, g_ShopItemId), g_ShopPricePercent);
        g_ShopItemCountMax = g_Zenny / (u32)g_ShopItemPrice;
        held               = Item_Count(g_ShopItemCategory, g_ShopItemId, 0) + Item_Count(g_ShopItemCategory, g_ShopItemId, 1);
        if ((u8)held >= 100) {
            g_ShopItemCount    = 0;
            g_ShopItemCountMax = 0;
        } else if ((u8)(99 - held) < (u32)g_ShopItemCountMax) {
            g_ShopItemCountMax = (u8)(99 - held);
            if (g_ShopItemCountMax != 0) {
                g_ShopItemCount = 1;
            } else {
                g_ShopItemCount = 0;
            }
        }
        if (g_Zenny >= (u32)g_ShopItemPrice) {
            D_8014865B = 1;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            D_80148652 += 1;
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
        }
    } else if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        for (i = 0; i < (u8)Party_CountOrder(PARTY_ORDER_FIELD); i++) {
            g_UIPanelTasks[i + 3].state = 1;
        }
        g_UIPanelTasks[8].state = 1;
        D_80148651              = 1;
        D_80148652              = 0;
    }
}
