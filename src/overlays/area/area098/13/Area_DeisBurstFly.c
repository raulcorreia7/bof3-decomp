#include "area098_13.h"

/* func_801F3BD4 */
MATCH void Area_DeisBurstFly(void) {
    Actor* task;
    u8     frame;
    u8     remaining;

    frame               = SELF(Actor)->unk_06;
    SELF(Actor)->unk_06 = frame + 1;
    if (!(frame & 3)) {
        Area_ClaimSpawnSlot();
    }
    Area_UpdateSpawnSlots();
    Area_DeisBurstDrawShards();
    Area_DrawYellowLine(&SELF(Actor)->unk_18, &SELF(Actor)->pos.x, 0x40);
    task = SELF(Actor);
    task->vel.x -= 0x800;
    task->vel.y -= 0x200;
    task->unk_18 += task->vel.x;
    task->unk_03 -= 4;
    task->unk_1C += task->vel.y;
    ACTOR_COUNT_DOWN(SELF(Actor), remaining, timer);
    if (!(remaining & 0xFF)) {
        SELF(Actor)->timer = 128;
        SELF(Actor)->header.mode += 1;
    }
}
