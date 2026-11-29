#include "area118_13.h"

/* func_801F43FC */
MATCH void Area_FactoryWallWaitSet(void) {
    if (SYS_TestFlag(D_80144ED0, D_801F5198[SELF(Actor)->param.unk_0B])) {
        SELF(Actor)->timer = 9;
        SELF(Actor)->header.step++;
    }
    Area_FactoryDrawWall(0, 64);
}
