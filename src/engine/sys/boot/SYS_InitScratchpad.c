#include "engine/slus/slus.h"

/* Arms the scratch task for a panel record. */
/* func_8015AC8C */
MATCH void SYS_InitScratchpad(u8* panel) {
    Actor* work;
    s32    value;
    u8     index;

    SELF(Actor)->header.flags = ACTOR_FLAG_IN_USE;
    SELF(Actor)->active_flags = ACTOR_ACTIVE_READY;
    SELF(Actor)->unk_48       = 1;
    work                      = SELF(Actor);
    work->scale.x             = ONE;
    work->scale.y             = ONE;
    value                     = FIELD(s32, panel, 0x4u);
    index                     = work->direction;
    work->range_54.table      = panel;
    work->angle.y             = 0;
    work->angle.x             = 0;
    work->script              = (u8*)value;
    work->angle.z             = g_ActorFacingAngles[index];
}
