#include "shop_00.h"

/* clang-format off */
Callback g_ShopPanelModeRoutines[SHOP_MODE_COUNT] = {
    Menu_MessagePanel,
    Menu_ZennyPanel,
    Menu_CommandsPanel,
    UI_CursorDrawPanel,
    Menu_CursorFramePanel,
    Menu_EquipStatPanel,
    Menu_EquipmentPanel,
    Menu_ItemsPanel,
    Shop_PanelMode8,
    Menu_InventoryPanel,
    Shop_PanelMode10,
    Shop_PanelMode11,
    Shop_PanelMode12,
    Menu_CharacterPanel,
    Shop_PanelMode14,
    Shop_PanelMode15,
    Shop_PanelMode16,
    Shop_PanelMode17,
    Shop_PanelMode18,
};
