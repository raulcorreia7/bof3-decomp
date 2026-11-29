#include "area148_13.h"

/* func_801F44B8 */
MATCH void Area_LiftBeamPause(void) {
    Area_LiftDrawBeam(&SELF(Actor)->pos.x, &SELF(Actor)->unk_18);
    Area_LiftBeamTurnMembers();
    SELF(Actor)->unk_0A -= 1;
    if (SELF(Actor)->unk_0A == 0) {
        SELF(Actor)->timer += 1;
        SELF(Actor)->header.mode = 1;
    }
}
