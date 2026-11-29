#include "area174_13.h"

MATCH void func_801F2C48(void) {
    if (SELF(Actor)->unk_06 != 0) {
        Area_MyriaRoomClearParticles();
    }
    SELF(Actor)->timer = 0;
    SELF(Actor)->header.mode += 1;
}
