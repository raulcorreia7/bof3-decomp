#include "area139_13.h"

/* Sweeps the platform actor two steps from its start cell and raises the scene flag. */
MATCH void func_801F2E68(void) {
    u8 i;

    SELF(Actor)->unk_06             = 0;
    SELF(Actor)->vel.x              = TO_COORD_HALF(61);
    SELF(Actor)->unk_1C             = TO_COORD(68);
    SELF(Actor)->vel.y              = TO_COORD(68);
    SELF(Actor)->pos.z.part.integer = Area_HeightSample((SELF(Actor)->vel.x + SELF(Actor)->unk_18) / 2, SELF(Actor)->vel.y);
    func_801F308C(1);

    for (i = 0; i < 2; i++) {
        SELF(Actor)->unk_18      = SELF(Actor)->vel.x + TO_COORD(2);
        SELF(Actor)->pos.x.fixed = (SELF(Actor)->vel.x + SELF(Actor)->unk_18) / 2;
        SELF(Actor)->pos.y.fixed = SELF(Actor)->vel.y;
        SELF(Actor)->gravity     = TO_COORD(SELF(Actor)->pos.z.part.integer + 256);
        SELF(Actor)->vel.z       = SELF(Actor)->gravity;
        func_801F3288(&SELF(Actor)->vel.x, &SELF(Actor)->unk_18);

        SELF(Actor)->gravity = TO_COORD(SELF(Actor)->pos.z.part.integer + 512);
        SELF(Actor)->vel.z   = SELF(Actor)->gravity;
        func_801F3288(&SELF(Actor)->vel.x, &SELF(Actor)->unk_18);
        func_801F3A7C(&SELF(Actor)->vel.x, &SELF(Actor)->unk_18);

        SELF(Actor)->vel.x = SELF(Actor)->unk_18;
        SELF(Actor)->unk_18 += TO_COORD(2);
    }

    if (SYS_TestFlag(g_SceneEventFlags, 0x5D) == 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
        SELF(Actor)->header.mode = 3;
    }
}
