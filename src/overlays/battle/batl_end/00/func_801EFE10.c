#include "batl_end_00.h"

MATCH void func_801EFE10(void) {
    Callback handlers[2];

    handlers[0] = Battle_DrawLevelUpRows;
    handlers[BATTLE_PANEL_TASK->state]();
}
