#include "battle_03.h"

/* func_801E5B8C */
MATCH void Battle_RunMagicEffect(void) {
    BattleMagicEffectStepRoutines table;

    table = g_BattleMagicEffectStepRoutines;
    table.steps[D_801EC2E0->effect_type]();
}
