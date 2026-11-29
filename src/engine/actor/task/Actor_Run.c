#include "engine/slus/slus.h"

/* Dispatch ABI of the reviewed dispatch table this unit owns (0x801821D0, 16 bytes): four handler entries taking the caller's seven arguments and returning a byte result code. */

/* The body reads them through the registered symbol. */
static ActorMovementCallback const s_dispatch[] = {
    Actor_MovementInit,
    (ActorMovementCallback)Actor_MovementStep,
    Actor_StepScroll,
    (ActorMovementCallback)Actor_RiseToGround,
};

/* Forwards the caller's seven arguments to the handler the work area's dispatch byte at +0x04 selects and returns the handler's byte result. */
MATCH s8 Actor_Run(s32 entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script, u8 landing_flags) {
    return ((ActorMovementCallback*)(void*)&D_801821D0)[SELF(Actor)->unk_04](entry, dir_x, dir_y, vz_start, vz_delta, landing_script, landing_flags);
}
