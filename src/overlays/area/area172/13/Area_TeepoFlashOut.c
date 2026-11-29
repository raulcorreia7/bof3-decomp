#include "area172_13.h"

/* func_801F2D98 */
MATCH void Area_TeepoFlashOut(void) {
    PartyMember* work;

    work         = SELF(Actor);
    work->unk_09 = work->unk_09 - 1;
    if (SELF(Actor)->timer == 0) {
        Actor_Clear();
    }
    Area_TeepoDrawScreenTint(1);
}
