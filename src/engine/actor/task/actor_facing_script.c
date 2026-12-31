/* The facing script start and the option flags of an actor. */
#include "engine/game/00/game_00.h"

/* func_801A4914 */
/* Selects the animation script for the current actor's facing, mirrored by its option flags when route-locked. */
/* func_801A4914 */
MATCH void Actor_StartFacingScript(void) {
    Actor* work;
    u8     flags;

    SELF(Actor)->script_record = GAME_NONE;
    work                       = SELF(Actor);
    flags                      = work->option_flags;
    if (flags & ACTOR_OPT_ROUTE_LOCKED) {
        work->mirror = (flags >> 4) & 0x1;
        Script_Select(SELF(Actor)->direction);
        return;
    }
    Script_DispatchSelector(work->direction);
}

/* func_801A4990 */
MATCH void Actor_SetOptionFlags(u8* script) {
    u8 mode;

    SELF(Actor)->option_flags = script[0];
    if (script[0] & ACTOR_OPT_HIDDEN_ON_SPAWN) {
        SELF(Actor)->header.flags |= ACTOR_FLAG_HIDDEN;
    }
    if (script[0] & 0x4) {
        g_CurrentActor->interaction_flags &= ~ACTOR_INTERACTION_SCRIPT_PENDING;
    }
    if (script[0] & 0x40) {
        SELF(Actor)->scale_flag = 0;
    } else {
        SELF(Actor)->scale_flag = 1;
    }
    mode = g_CurrentActor->move_mode;
    if (mode != 0) {
        if (PORT_EXPR(0, ReadU8(g_RouteSpeedScale, ROUTE_SPEED_SCALE_COUNT, mode, 0) == 0)) {
            SELF(Actor)->counter = 1;
            return;
        }
        SELF(Actor)->counter = (0x10 / g_RouteSpeedScale[mode]);
    }
}
