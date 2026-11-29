#include "area174_13.h"

/* func_801F2D68 */
MATCH void Area_MyriaRoomParticlesEmitOn(void) {
    s32 result;

    if (!(SELF(Actor)->timer & 0x7)) {
        result = Area_MyriaRoomFindParticle();
        if (result != 0) {
            Area_MyriaRoomInitParticle(result);
        }
    }
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->unk_06 != 0) {
        Area_UpdateShots();
    }
    if (g_PartyActors[0].pos.x.fixed == TO_COORD(64) + COORD_HALF) {
        SELF(Actor)->header.mode += 1;
    }
}
