#include "engine/slus/slus.h"

/* Closes the front-end panel. */
/* func_801515A8 */
MATCH void UI_MessageClosePanel(void) {
    u8 count;

    g_UIMessageWindow.selection_index = 0;
    UI_PanelOpenTask(1, 0);
    count                  = g_UIMessageStep;
    g_UIPanelTasks[1].mode = 2;
    g_UIMessageStep        = count + 1;
}
