#include "battle_03.h"

/* func_801DEEB4 */
MATCH void Battle_DispatchPartyMode(void) {
    volatile PartyMember* work = SELF(PartyMember);

    if (ACTOR_IN_USE(*work)) {
        g_BattlePartyModeRoutines[work->header.mode]();
    }
}
