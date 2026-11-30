#include "shop_00.h"

/* clang-format off */
Callback g_ShopPanelModeHandlers[SHOP_MODE_COUNT] = {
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
    Shop_AbilityStockPanel,
    Shop_SkillListPanel,
    Menu_CharacterPanel,
    Shop_PanelMode14,
    Shop_PanelMode15,
    Shop_CuePanel,
    Shop_PanelMode17,
    Shop_SkillInkCountPanel,
};
