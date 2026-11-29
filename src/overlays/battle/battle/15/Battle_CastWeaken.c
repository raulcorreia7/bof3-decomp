#include "battle_15.h"

/* func_8009F52C */
MATCH void Battle_CastWeaken(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_WEAKEN;
    Battle_ApplyStatChange(1);
}
