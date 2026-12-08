/* The climb start: grab, mount, dismount, up, down and jump off. */
#include "engine/game/00/game_00.h"

/* func_801C4D1C */
/* Requests the grab animation of the actor's facing: script 0x3C facing left, 0x3D otherwise. */
/* func_801C4D1C */
MATCH void Area_ClimbStartGrab(void) {
    u32 route;

    route = SELF(Actor)->direction;
    if (route == FACING_LEFT) {
        Script_Request(0x3C);
    } else {
        Script_Request(0x3D);
    }
}

/* func_801C4D58 */
/* Starts the mount approach: sets the walk velocity and the move timer, requests the animation of the facing plus 8 and moves one frame. */
/* func_801C4D58 */
MATCH void Area_ClimbMountApproachBegin(void) {
    Actor* work;
    Actor* state;
    Actor* reload;
    s32    doubled;

    g_Game.current->u.field.counter.value = (SELF(Actor)->voice_flags.raw + 2);
    Area_SetWalkVelocity();
    work           = SELF(Actor);
    doubled        = work->timer * 2;
    work->timer    = (doubled * (work->voice_flags.raw + 1));
    state          = SELF(Actor);
    work->vel.z    = 0;
    state->counter = (state->timer >> 1);
    Script_Request((SELF(Actor)->direction + 8) & BYTE_MASK);
    Actor_Move();
    reload        = SELF(Actor);
    reload->timer = (reload->timer - 1);
}

/* func_801C4E14 */
/* Moves the actor while the approach timer counts down and returns nonzero once it ends, with the facing animation requested. */
/* func_801C4E14 */
MATCH s32 Area_ClimbMountApproach(void) {
    Actor* actor;
    Actor* actor_b;
    u8     frames;
    u8     slot;
    s32    ended;

    actor  = SELF(Actor);
    frames = actor->timer;
    ended  = 0;
    if (frames != 0) {
        actor->timer = (frames - 1);
        Actor_Move();
        actor_b = SELF(Actor);
        if (actor_b->timer == actor_b->counter) {
            slot                                        = actor_b->vars[2];
            g_GfxPalettePending                         = 1;
            GAME_PALETTE_MIRROR_U16[(slot << 5) + 0x1F] = 0;
        }
    } else {
        ended = 1;
        Script_Request(actor->direction);
        SELF(Actor)->counter = 4U;
    }
    Script_AnimStepLoop();
    return ended;
}

/* func_801C4EC4 */
/* Turns the actor to the ladder over four animation requests, then flips its facing and returns true. */
/* func_801C4EC4 */
MATCH bool Area_ClimbMountTurn(void) {
    u8 frames;

    SELF(Actor)->counter = (SELF(Actor)->counter - 1);
    frames               = SELF(Actor)->counter;
    if (frames == 0) {
        Script_Request(SELF(Actor)->direction == FACING_RIGHT ? 0x37 : 0x34);
        SELF(Actor)->direction ^= 4;
        return true;
    }
    if (SELF(Actor)->direction == FACING_RIGHT) {
        Script_Request((7 - frames));
    } else {
        Script_Request((frames + 1));
    }
    SELF(Actor)->timer = 1;
    return false;
}

/* func_801C4F88 */
/* Once the turn animation ends, requests script 0x3E facing left, 0x3F otherwise, and returns true. */
/* func_801C4F88 */
MATCH bool Area_ClimbMountTurnWait(void) {
    if ((Script_AnimStepOnce() & BYTE_MASK) != 0) {
        Script_Request(SELF(Actor)->direction == FACING_LEFT ? 0x3E : 0x3F);
        return true;
    }
    return false;
}

/* func_801C4FE0 */
/* Lowers the actor's z by the character's step toward its hold height on the ladder, then requests the grab animation; returns nonzero when it is reached. */
/* func_801C4FE0 */
MATCH s32 Area_ClimbMountLower(void) {
    Actor* work;
    s32    rise;
    s32    ahead_x;
    s32    ahead_y;
    s32    target_x;
    s32    target_y;
    s16    ground;
    s32    z;
    u8     slot;
    s32    landed;

    work     = SELF(Actor);
    rise     = work->voice_flags.scene_flag + 2;
    ahead_x  = work->pos.x.fixed + g_FacingStepOffsets[work->direction].x * rise;
    target_x = ahead_x;
    ahead_y  = work->pos.y.fixed + g_FacingStepOffsets[work->direction].y * rise;
    target_y = ahead_y;
    z        = COORD_INT(work->pos.z);
    landed   = 0;

    ground = Area_HeightRead(target_x, target_y);
    slot   = g_Game.current->chr.character_id;
    if (ground - g_AreaClimbHeightOffsets[slot] < z) {
        COORD_INT(SELF(Actor)->pos.z) -= g_AreaClimbRiseSteps[slot];
    } else {
        COORD_INT(SELF(Actor)->pos.z) =
            Area_HeightRead(target_x, target_y) - g_AreaClimbHeightOffsets[g_Game.current->chr.character_id];
        if (SELF(Actor)->direction == FACING_LEFT) {
            Script_Request(0x3C);
        } else {
            Script_Request(0x3D);
        }
        landed = 1;
    }

    if (SELF(Actor)->vars[2] == 0 &&
        !((g_Game.flags | g_Game.walk_flags) & (GAME_FLAG_SCROLL_LOCK | AREA_WALK_ENTRY_ACTIVE))) {
        Area_ScrollAdvance((s16)COORD_INT(SELF(Actor)->pos.z));
    }
    if (!(g_FrameCount & 0x3)) {
        Script_AnimStepOnce();
    }
    return landed;
}

/* func_801C51B0 */
/* Starts the dismount: clears the actor's palette row and requests the dismount animation of the facing. */
/* func_801C51B0 */
MATCH void Area_ClimbDismountBegin(void) {
    Actor* actor;
    u8     slot;
    u32    facing;
    s32    animation;

    actor                                       = SELF(Actor);
    slot                                        = actor->vars[2];
    g_GfxPalettePending                         = 1;
    GAME_PALETTE_MIRROR_U16[(slot << 5) + 0x1F] = 0;
    facing                                      = actor->direction;
    /* FAKE: barrier keeps saved ra from sinking below actor load. */
    FAKE_ORDER_FENCE();
    animation = 52;
    if (facing == FACING_LEFT) {
        animation = 55;
    }
    Script_Request(animation);
}

/* func_801C520C */
/* Moves the actor's z up by the character's rise step; at the ground ahead it requests script 0x3E facing left, 0x3F otherwise, and returns nonzero. */
/* func_801C520C */
MATCH s32 Area_ClimbDismountRise(void) {
    Actor* actor;
    s32    step;
    s32    sum_x;
    s32    sum_y;
    s32    target_x;
    s32    target_y;
    s32    done;
    u8     animation;

    actor    = SELF(Actor);
    step     = actor->voice_flags.scene_flag + 2;
    done     = 0;
    sum_x    = actor->pos.x.fixed + (g_FacingStepOffsets[actor->direction].x * step);
    target_x = sum_x;
    sum_y    = actor->pos.y.fixed + (g_FacingStepOffsets[actor->direction].y * step);
    target_y = sum_y;
    if (COORD_INT(actor->pos.z) < Area_HeightRead(sum_x, sum_y)) {
        COORD_INT(SELF(Actor)->pos.z) =
            (s16)((u16)COORD_INT(SELF(Actor)->pos.z) + g_AreaClimbRiseSteps[g_Game.current->chr.character_id]);
    } else {
        COORD_INT(SELF(Actor)->pos.z) = Area_HeightRead(target_x, target_y);
        animation                     = 0x3F;
        if (SELF(Actor)->direction == FACING_LEFT) {
            animation = 0x3E;
        }
        done = 1;
        Script_Request(animation);
    }
    if ((SELF(Actor)->vars[2] == 0) &&
        !((g_Game.flags | g_Game.walk_flags) & (GAME_FLAG_SCROLL_LOCK | AREA_WALK_ENTRY_ACTIVE))) {
        Area_ScrollAdvance(COORD_INT(SELF(Actor)->pos.z));
    }
    if (!(g_FrameCount & 0x3)) {
        Script_AnimStepOnce();
    }
    return done;
}

/* func_801C539C */
/* Once the dismount animation ends, starts the exit approach as the mount does and returns true. */
/* func_801C539C */
MATCH bool Area_ClimbDismountExitBegin(void) {
    Actor* work;
    Actor* state;
    Actor* reload;
    s32    doubled;

    if (!(Script_AnimStepOnce() & BYTE_MASK)) {
        return false;
    }
    g_Game.current->u.field.counter.value = (SELF(Actor)->voice_flags.raw + 2);
    Area_SetWalkVelocity();
    work           = SELF(Actor);
    doubled        = work->timer * 2;
    work->timer    = (doubled * (work->voice_flags.raw + 1));
    state          = SELF(Actor);
    work->vel.z    = 0;
    state->counter = (state->timer >> 1);
    Script_Request((SELF(Actor)->direction + 8) & BYTE_MASK);
    Actor_Move();
    reload        = SELF(Actor);
    reload->timer = (reload->timer - 1);
    return true;
}

/* func_801C5474 */
/* Moves the actor while the exit timer counts down; at zero it returns the member to the walk mode and returns 1. */
/* func_801C5474 */
MATCH s32 Area_ClimbDismountExit(void) {
    Actor* actor;
    Actor* actor_b;
    u8     frames;
    actor  = SELF(Actor);
    frames = actor->timer;
    if (frames == 0) {
        Script_Request(actor->direction);
        Actor_ClearVelocity();
        g_Game.current->u.field.mode.unsigned_value = 0;
        SELF(Actor)->header.mode                    = 1;
        ACTOR_CLEAR_STEP();
        SELF(Actor)->vars[0] = 0;
        SELF(Actor)->vars[1] = 0;
        return 1;
    }
    actor->timer = (frames - 1);
    Actor_Move();
    actor_b = SELF(Actor);
    if (actor_b->timer == actor_b->counter) {
        GFX_PaletteLoad(((actor_b->vars[2] << 6) + GAME_PALETTE_STAGE), 0);
    }
    Script_AnimStepLoop();
    return 0;
}

/* func_801C5558 */
/* Raises the actor 16 units and enters the dismount step once it reaches the hold height of the ground ahead. */
/* func_801C5558 */
MATCH void Area_ClimbUp(void) {
    Actor* work;
    u16    z;
    u8     facing;
    s32    reach;
    s32    ahead_x;
    s32    ahead_y;
    s32    ground;
    s16    hold_offset;

    work                   = SELF(Actor);
    z                      = COORD_INT(work->pos.z) + 16;
    facing                 = work->direction;
    COORD_INT(work->pos.z) = z;

    work    = SELF(Actor);
    reach   = work->voice_flags.scene_flag + 2;
    /* FAKE: non-const view of the facing table on the first read keeps retail's store order. */
    ahead_x = (*(Offset2(*)[8])g_FacingStepOffsets)[facing].x * reach;
    ahead_y = g_FacingStepOffsets[facing].y * reach;
    ground  = Area_HeightRead(work->pos.x.fixed + ahead_x, work->pos.y.fixed + ahead_y);

    hold_offset = g_AreaClimbHeightOffsets[g_Game.current->chr.character_id];

    work = SELF(Actor);
    if ((s16)COORD_INT(work->pos.z) >= ground - hold_offset) {
        work->header.step = 3;
    }

    Script_AnimStepLoop();
}

/* func_801C5620 */
/* Lowers the actor 16 units; at the ground height it returns the member to the walk mode. */
/* func_801C5620 */
MATCH void Area_ClimbDown(void) {
    u16 z;
    s32 pos_x;
    s32 pos_y;
    s16 ground;

    pos_x                         = SELF(Actor)->pos.x.fixed;
    z                             = COORD_INT(SELF(Actor)->pos.z);
    pos_y                         = SELF(Actor)->pos.y.fixed;
    COORD_INT(SELF(Actor)->pos.z) = z - 16;
    ground                        = Area_HeightRead(pos_x, pos_y);

    if ((s16)COORD_INT(SELF(Actor)->pos.z) < ground) {
        COORD_INT(SELF(Actor)->pos.z) = (u16)ground;
        Script_Select(SELF(Actor)->direction);
        GFX_PaletteLoad(GAME_PALETTE_STAGE + SELF(Actor)->vars[2] * 0x40u, 0);
        g_Game.current->u.field.mode.unsigned_value = 0;
        SELF(Actor)->header.mode                    = 1;
        ACTOR_CLEAR_STEP();
    }

    Script_AnimStepLoop();
}

/* func_801C56E4 */
/* Jumps off the ladder: flips the facing, plays the jump animation, sets gravity -8 and enters the jump step at its fall sub-step. */
/* func_801C56E4 */
MATCH void Area_ClimbJumpOff(void) {
    u8     animation;
    Actor* actor;
    Actor* actor_b;

    actor            = SELF(Actor);
    actor->direction = (actor->direction ^ 0x4);
    animation        = 59;
    if (SELF(Actor)->direction == FACING_RIGHT) {
        animation = 58;
    }
    Script_Request(animation);
    GFX_PaletteLoad((SELF(Actor)->vars[2] << 6) + GAME_PALETTE_STAGE, 0);
    Actor_ClearVelocity();
    actor_b                  = SELF(Actor);
    actor_b->gravity         = -8;
    actor_b->header.mode     = 2;
    SELF(Actor)->header.step = PARTY_MOVE_STEP_JUMP;
    SELF(Actor)->vars[0]     = PARTY_JUMP_STEP_FALL;
}
