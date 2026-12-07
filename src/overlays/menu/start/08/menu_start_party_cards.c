#include "start_08.h"

/* Shop panel table: 0x24-byte records owned by this overlay. */
extern s8 D_80148656;

/* func_801D2C7C */
MATCH void Menu_StartCardsHighlight(void) {
    u8 i;

    i = 0;
    while (i < (Party_CountOrder(PARTY_ORDER_FIELD))) {
        if (i == D_80148656) {
            g_UIPanelTasks[i + 4].state                     = 6;
            g_UIPanelTasks[i + MENU_PANEL_CARD_FIRST].state = 4;
        } else {
            g_UIPanelTasks[i + 4].state                     = 8;
            g_UIPanelTasks[i + MENU_PANEL_CARD_FIRST].state = 6;
        }
        i++;
    }
    g_UIPanelTasks[15].state = 1;
    g_BattleChoicePhase      = 1;
    D_80148597               = 1;
}
