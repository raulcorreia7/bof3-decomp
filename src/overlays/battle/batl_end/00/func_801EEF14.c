#include "batl_end_00.h"

/* Adds the battle's reward experience a step at a time; a held input pays the rest
 * at once, and either branch clears the amount and advances the UI state. */
MATCH void func_801EEF14(void) {
    if (g_PadStates[0].held != 0 && EMI_IsReady()) {
        Battle_GivePartyExp(g_Battle.outcome.reward_exp);
        g_Battle.outcome.reward_exp = 0;
        g_Battle.ui_mode += 1;
    } else if ((s32)g_Battle.outcome.reward_exp - D_801463B0 > 0) {
        Battle_GivePartyExp(D_801463B0);
        g_Battle.outcome.reward_exp -= D_801463B0;
    } else {
        Battle_GivePartyExp(g_Battle.outcome.reward_exp);
        g_Battle.outcome.reward_exp = 0;
        g_Battle.ui_mode += 1;
    }
}
