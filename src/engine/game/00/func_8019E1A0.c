#include "game_00.h"

MATCH void func_8019E1A0(void) {
    u8     sceneTimer;
    u8     stepTimer;
    Actor* work;
    Actor* record;

    work = SELF(Actor);
    work->pos.x.fixed += work->vel.x;
    work->pos.y.fixed += work->vel.y;
    work->pos.z.fixed += work->vel.z;
    Script_AnimStepLoop();
    record     = SELF(Actor);
    sceneTimer = record->timer;
    if (sceneTimer != 0) {
        record->timer = (u8)(sceneTimer - 1);
        Area_SetDrawMode();
        return;
    }
    stepTimer = record->unk_0A;
    if (stepTimer != 0) {
        record->unk_0A = (u8)(stepTimer - 1);
        if (g_FrameCount & 0x1) {
            Area_SetDrawMode();
        }
    } else {
        Actor_Clear();
    }
}
