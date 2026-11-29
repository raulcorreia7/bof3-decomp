#include "battle_03.h"

/* func_801E5C1C */
MATCH void Battle_RunBossEffect(void) {
    BattleBossEffectStepRoutines handlers;

    handlers = g_BattleBossEffectStepRoutines;
    handlers.steps[D_801EC2E0->effect_type]();
}
