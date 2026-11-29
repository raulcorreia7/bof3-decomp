#include "area151_13.h"

/* func_801F3194 */
MATCH void Area_WidenActor(void) {
    Actor* scratch;
    Actor* scratch2;
    u8     timer;

    Actor_SetScreenOrigin();

    scratch        = SELF(Actor);
    timer          = scratch->timer;
    scratch->timer = timer - 1;
    scratch2       = SELF(Actor);
    scratch->scale.x += 0x2000;

    if (scratch2->timer == 0) {
        scratch2->unk_48         = 0;
        SELF(Actor)->header.mode = 3;
    }

    Area_AddActor();
}
