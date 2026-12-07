#include "engine/slus/slus.h"

/* Copies the handler table into the local frame, then runs the entry selected by the shared step byte g_UIMessageWindow.step_id, whose 0x80 base is rebased onto the table's 16 entries. */
/* func_801522F8 */
MATCH void UI_MessageDispatchStep(void) {
    UIMessageStepHandlers table;

    table = g_UIMessageStepHandlers;
    table.steps[g_UIMessageWindow.step_id - 0x80]();
}
