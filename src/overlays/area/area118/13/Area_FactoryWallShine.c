#include "area118_13.h"

/* func_801F4278 */
MATCH void Area_FactoryWallShine(void) {
    u8* flags;

    flags = D_80144ED0;
    if (!SYS_TestFlag(flags, D_801F5198[SELF(Actor)->param.unk_0B])) {
        SELF(Actor)->timer = 9;
        SELF(Actor)->header.step++;
    }
    Area_FactoryDrawWall(SELF(Actor)->param.unk_0B + SYS_TestFlag(flags, D_801F5138[SELF(Actor)->param.unk_0B]) * 4 + 1, 0x40);
    Area_FactoryDrawWallLine();
}
