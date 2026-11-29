#include "area118_13.h"

/* func_801F4340 */
MATCH void Area_FactoryWallSink(void) {
    SELF(Actor)->timer--;
    if (SELF(Actor)->timer == 0) {
        SELF(Actor)->header.step++;
    }
    Area_FactoryDrawWall(0, 0x40);
    Area_FactoryDrawWall(SELF(Actor)->param.unk_0B + SYS_TestFlag(D_80144ED0, D_801F5138[SELF(Actor)->param.unk_0B]) * 4 + 1, SELF(Actor)->timer << 3);
    Area_FactoryDrawWallLine();
}
