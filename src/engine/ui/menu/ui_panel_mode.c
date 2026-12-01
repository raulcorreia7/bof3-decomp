/* The panel modes: run, idle, menu slide and cursor. */
#include "engine/game/00/game_00.h"

/* Runs the panel handler of the current task's mode. */
MATCH void UI_PanelRunMode(void) {
    u8 index;

    index = g_UIPanelCurrent->mode;
    g_UIPanelModeHandlers[index]();
}

/* Does nothing: state 0 of every panel step table. */
MATCH void UI_PanelStepIdle(void) {
}

/* Runs the menu panel step of its state, then draws its item list. */
MATCH void UI_PanelRunMenu(void) {
    g_UIPanelStepHandlers[g_UIPanelCurrent->state]();
    func_801999F8(g_UIPanelCurrent);
}

/* Moves the menu panel left by 32 pixels to x -170, then returns it to state 0. */
MATCH void UI_PanelSlideOutMenu(void) {
    MENU_RETREAT_PANEL(pos.vx, MENU_PANEL_STEP_X, MENU_PANEL_FLOOR_X);
}

/* Moves the menu panel right by 32 pixels to x 80, then returns it to state 0. */
MATCH void UI_PanelSlideInMenu(void) {
    MENU_ADVANCE_PANEL(pos.vx, MENU_PANEL_STEP_X, 80);
}

MATCH void UI_CursorDrawPanel(void) {
    UI_CursorDraw(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy, 0);
}
