#include "engine/slus/slus.h"

/* Otherwise repeat-decoded input moves the choice cursor, wrapping at zero through D_801490C6. */
/* func_80151210 */
MATCH void UI_MessageUpdateChoiceInput(void) {
    s32 action;

    if ((g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) != 0) {
        u8* step;

        g_UIPanelTasks[1].state = 3;
        g_UIPanelTasks[0].state = 1;
        step                    = &g_UIMessageState.step;
        *step                   = *step + 1;
        return;
    }
    if ((g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) != 0) {
        u8* step;

        step  = &g_UIMessageState.step;
        *step = *step + 2;
        return;
    }
    action = INPUT_GetRepeatedButtons(g_PadStates[0].pressed);
    if ((action & PADLup) != 0) {
        u8* index;

        index  = (u8*)&g_UIMessageWindow.selection_index;
        *index = *index - 1;
        if ((s8)*index < 0) {
            *index = g_UIMessageWindow.last_row;
        }
    }
    if ((action & PADLdown) != 0) {
        u8* index;

        index  = (u8*)&g_UIMessageWindow.selection_index;
        *index = *index + 1;
        if (g_UIMessageWindow.last_row < (s8)*index) {
            *index = 0;
        }
    }
}
