#include "battle_03.h"

/* func_801E6930 */
MATCH void Battle_UpdateScreenFade(void) {
    BattleScreenFadeStepRoutines handlers;

    handlers = g_BattleScreenFadeStepRoutines;
    handlers.steps[((u8*)(D_801EC2E0))[1]]();
}
