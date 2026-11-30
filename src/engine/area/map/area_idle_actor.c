/* The idle actor timer and update. */
#include "engine/game/00/game_00.h"

#define AREA_SCENE_TIMER_EXPIRED Area_UpdateIdleActor

/* func_801BC3B8 */
/* Tick the scene timer and run Area_UpdateIdleActor when it expires, else the motion update. */
MATCH void Area_StepIdleActorTimer(void) {
    Actor* self;
    u8     timer;

    self  = SELF(Actor);
    timer = self->timer;
    if (timer == 0) {
        AREA_SCENE_TIMER_EXPIRED();
        return;
    }
    self->timer = timer - 1;
    Actor_MovementUpdate();
}

MATCH void Area_UpdateIdleActor(void) {
    Actor* self;

    Party_RegenHPByEquipment();
    Party_TickConfusion();
    func_801C329C();
    Party_FloorDamageUpdate();
    if (!(Party_TestFloorDamageHeavy(0) & BYTE_MASK) && !(Party_TestFloorDamageMedium(0) & BYTE_MASK) && !(Party_StartCellWalk() & BYTE_MASK)) {
        Actor_ClearVelocity();
        g_Game.current->u.field.counter.value = 3;
        Party_FollowerWalk();
        self = SELF(Actor);
        if ((self->vel.x == 0) && (self->vel.y == 0) && (self->header.mode == 1)) {
            self->header.step = 0;
        }
    }
}
