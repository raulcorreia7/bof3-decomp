#include "battle_03.h"

/* advances the local battle state byte after refreshing the local and
 * global battle substates.
 */
MATCH void func_801DF3B8(void) {
    PartyMember* work;

    func_801DEFE4();
    Battle_StepActorAnim();
    work = SELF(PartyMember);
    work->header.mode += 1;
}
