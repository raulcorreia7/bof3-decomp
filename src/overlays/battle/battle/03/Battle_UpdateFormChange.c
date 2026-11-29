#include "battle_03.h"

/* func_801E7818 */
MATCH void Battle_UpdateFormChange(void) {
    BattleFormChangeStepRoutines table = g_BattleFormChangeStepRoutines;

    table.modes[SELF(PartyMember)->header.mode]();
}
