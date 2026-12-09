/* The party jump: run, start, launch, travel, fall and land. */
#include "engine/game/00/game_00.h"

/* func_801B73B0 */
/* Runs the jump sub-step the actor's unk_03 selects. */
/* func_801B73B0 */
MATCH void Party_JumpUpdate(void) {
    CALL_GUEST(g_PartyJumpStepHandlers[SELF(Actor)->vars[0]])();
}

/* func_801B73F4 */
/* Starts the jump animation for the actor's facing. */
/* func_801B73F4 */
MATCH void Party_JumpStart(void) {
    u32 route;

    route = SELF(Actor)->direction;
    if (route == FACING_RIGHT) {
        Script_Request(0x38);
    } else {
        Script_Request(0x39);
    }
    g_Game.current->u.field.counter.unsigned_value = 3;
    SELF(Actor)->vars[0]                           = PARTY_JUMP_STEP_LAUNCH;
}

/* func_801B744C */
/* Sets the jump velocity and gravity and plays the jump sound. */
/* func_801B744C */
MATCH void Party_JumpLaunch(void) {
    u8 rate;

    if (Script_AnimStepOnce() & BYTE_MASK) {
        rate               = g_RouteSpeedScale[g_Game.current->u.field.counter.unsigned_value];
        SELF(Actor)->timer = 32 / rate;
        SELF(Actor)->vel.x =
            g_FacingOffsets[SELF(Actor)->direction].x * rate * (SELF(Actor)->voice_flags.scene_flag + 1);
        SELF(Actor)->vel.y =
            g_FacingOffsets[SELF(Actor)->direction].y * rate * (SELF(Actor)->voice_flags.scene_flag + 1);
        SELF(Actor)->vel.z   = (SELF(Actor)->voice_flags.scene_flag + 1) << 6;
        SELF(Actor)->gravity = -((SELF(Actor)->voice_flags.scene_flag + 1) * 8);
        if (SELF(Actor)->vars[2] == 0) {
            s32 dx;
            s32 dy;

            dx                  = SELF(Actor)->vel.x * SELF(Actor)->timer;
            dy                  = SELF(Actor)->vel.y * SELF(Actor)->timer;
            g_AreaScrollTargetX = SELF(Actor)->pos.x.fixed + dx;
            g_AreaScrollTargetY = SELF(Actor)->pos.y.fixed + dy;
            g_AreaCameraSpeed   = rate * 8;
        }
        /* FAKE: retail reloads g_Self after the camera-target stores. */
        FAKE_BARRIER();
        Script_Request((SELF(Actor)->direction == FACING_RIGHT) ? 0x3AU : 0x3BU);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        SELF(Actor)->timer -= 1;
        SELF(Actor)->vel.z += SELF(Actor)->gravity;
        Actor_MovementUpdate();
        SELF(Actor)->vars[0] = PARTY_JUMP_STEP_TRAVEL;
    }
}

/* func_801B7658 */
/* Carries the actor through the air for its remaining travel frames. */
/* func_801B7658 */
MATCH void Party_JumpTravel(void) {
    u8 count;

    count = SELF(Actor)->timer;
    if (count == 0) {
        SELF(Actor)->vel.x   = 0;
        SELF(Actor)->vel.y   = 0;
        SELF(Actor)->vars[0] = PARTY_JUMP_STEP_FALL;
    } else {
        SELF(Actor)->timer = (count - 1);
    }
    SELF(Actor)->vel.z += SELF(Actor)->gravity;
    Actor_MovementUpdate();
    if (SELF(Actor)->vars[2] == 0) {
        Area_ScrollAdvance(COORD_INT(SELF(Actor)->pos.z));
    }
    Script_AnimStepLoop();
}

/* func_801B76F4 */
/* Lets the actor fall until it reaches the ground, then starts the landing animation. */
/* func_801B76F4 */
MATCH void Party_JumpFall(void) {
    s16 dist;

    SELF(Actor)->vel.z += SELF(Actor)->gravity;
    Actor_MovementUpdate();
    dist = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    if ((s16)COORD_INT(SELF(Actor)->pos.z) < dist) {
        COORD_INT(SELF(Actor)->pos.z) = dist;
        if (SELF(Actor)->vel.z < -0x80) {
            Script_Request((SELF(Actor)->direction >> 1) + 0x34);
        } else if (SELF(Actor)->direction == FACING_RIGHT) {
            Script_Request(0x38);
        } else {
            Script_Request(0x39);
        }
        SELF(Actor)->vel.z   = 0;
        SELF(Actor)->gravity = 0;
        SELF(Actor)->vars[0] = PARTY_JUMP_STEP_LAND;
    }
    if ((SELF(Actor)->vars[2] == 0) &&
        (((g_Game.flags | g_Game.walk_flags) & (GAME_FLAG_SCROLL_LOCK | AREA_WALK_ENTRY_ACTIVE)) == 0)) {
        Area_ScrollAdvance((s16)COORD_INT(SELF(Actor)->pos.z));
    }
    Script_AnimStepLoop();
}

/* func_801B781C */
/* Waits for the landing animation to end, then returns the actor to mode 1. */
/* func_801B781C */
MATCH void Party_JumpLand(void) {
    if ((Script_AnimStepOnce() & BYTE_MASK) != 0 && (Party_StartCellWalk() & BYTE_MASK) == 0) {
        Script_Request(SELF(Actor)->direction);
        g_Game.current->u.field.mode.unsigned_value = 0;
        SELF(Actor)->header.mode                    = 1;
        ACTOR_CLEAR_STEP();
        SELF(Actor)->vars[0] = 0;
    }
}
