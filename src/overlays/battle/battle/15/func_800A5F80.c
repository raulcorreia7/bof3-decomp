#include "battle_15.h"

MATCH void func_800A5F80(void) {
    if (!(g_UIPanelTasks[18].active & 0x1)) {
        Battle_OpenChoicePanel();
        g_UIPanelTasks[17].active        = 0;
        g_UIPanelTasks[19].active        = 0;
        g_BattleChoicePanel.items.active = 0;
        g_UIPanelTasks[19].active        = 0;
        EMI_ArchiveLoad(EMI_SLOT_BATL_RE2);
        g_Battle.ui_step = 4;
        g_Battle.ui_mode = 3;
    }
}
