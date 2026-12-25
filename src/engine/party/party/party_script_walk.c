#include "engine/game/00/game_00.h"
#include "platform/seams.h"

/* The party move step and the script walk: align, read, move, message and fades. */

/* func_801B69C0 */
/* Runs the handler of the actor's current step in mode 2. */
/* func_801B69C0 */
MATCH void Party_UpdateMoveStep(void) {
    g_PartyMoveStepHandlers[SELF(Actor)->header.step]();
}

/* func_801B6A04 */
/* Runs the script walk sub-step, then advances the actor's animation. */
/* func_801B6A04 */
MATCH void Party_ScriptWalkUpdate(void) {
    Actor* work;

    g_Game.current->status.field.flags.unsigned_value |= 4;
    g_PartyScriptWalkStepHandlers[SELF(Actor)->vars[0]]();
    work = SELF(Actor);
    if ((work->option_flags & ACTOR_OPT_WAIT_STREAM) == 0) {
        if (work->header.flags & ACTOR_FLAG_STEP_MOVE) {
            Script_AnimStepLoop();
        } else {
            Script_AnimStepOnce();
        }
    }
}

/* func_801B6AB0 */
/* Snaps the actor onto the half-cell grid, then starts reading its script. */
/* func_801B6AB0 */
MATCH void Party_ScriptWalkAlign(void) {
    s32 x;

    x = SELF(Actor)->pos.x.fixed;
    if ((((x & 0x7FFF) != 0) || ((SELF(Actor)->pos.y.fixed & 0x7FFF) != 0)) &&
        ((SELF(Actor)->active_flags & 0x20) == 0)) {
        SELF(Actor)->pos.x.fixed = (x + 0x4800) & ~0x7FFF;
        SELF(Actor)->pos.y.fixed = (SELF(Actor)->pos.y.fixed + 0x4800) & ~0x7FFF;
        COORD_INT(SELF(Actor)->pos.z) =
            Area_HeightReadStep(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, SELF(Actor)->direction);
        Script_Request((SELF(Actor)->direction + 8) & BYTE_MASK);
        if (((SELF(Actor)->pos.x.fixed & 0x7FFF) == 0) && ((SELF(Actor)->pos.y.fixed & 0x7FFF) == 0)) {
            Script_Request(SELF(Actor)->direction);
        }
    } else {
        Actor_ClearVelocity();
        SELF(Actor)->vars[0]++;
        Party_ScriptWalkRead();
    }
}

/* func_801B6BC8 */
/* Reads the next script record and picks the sub-step it asks for. */
/* func_801B6BC8 */
MATCH void Party_ScriptWalkRead(void) {
    Actor* work;
    u8     sel;
    u8     flags;
    u8     delay;

    delay = g_GameState->u.field.countdown;
    if (delay != 0) {
        g_GameState->u.field.countdown = (delay - 1);
        return;
    }
    sel = Script_Run((ScriptState*)&g_GameState->u.field.flags, PSX_UNPACK_ADDR(u8, g_GameState->u.field.index));
    if (sel != GAME_NONE) {
        flags = g_GameState->u.field.flags;
        if (flags & 0x8) {
            g_GameState->u.field.flags = (flags & 0xF7);
            if (!(g_ScenarioState.flags_01 & SCENARIO_STATE_SCRIPT_ACTIVE)) {
                g_GameFlags &= ~GAME_FLAG_SCRIPT_ACTIVE;
            }
            Script_Request(SELF(Actor)->direction);
            g_Game.current->status.field.flags.unsigned_value &= 0xFB;
            Party_SetFieldFlagsByStatus();
            SELF(Actor)->header.mode = 1;
            ACTOR_CLEAR_STEP();
            SELF(Actor)->vars[0]      = PARTY_SCRIPT_WALK_STEP_ALIGN;
            SELF(Actor)->vars[1]      = 0;
            SELF(Actor)->option_flags = 0;
            SELF(Actor)->vars[3]      = 0;
            return;
        }
        if (flags & 0x20) {
            if (!(SELF(Actor)->option_flags & ACTOR_OPT_NO_SCRIPT_START)) {
                if (!(SELF(Actor)->option_flags & ACTOR_OPT_ROUTE_LOCKED)) {
                    SELF(Actor)->direction = sel;
                    Script_Request(SELF(Actor)->direction);
                }
                SELF(Actor)->vars[0] = PARTY_SCRIPT_WALK_STEP_WAIT_MESSAGE;
                return;
            }
        }
        flags = g_GameState->u.field.flags;
        if (flags & 0x2) {
            SELF(Actor)->direction = sel;
            Actor_SetSemiTransparent();
            SELF(Actor)->tint.delta.r   = -0x40;
            SELF(Actor)->tint.delta.g   = -0x40;
            SELF(Actor)->tint.delta.b   = -0x40;
            SELF(Actor)->tint.rgb.flags = 1;
            Script_Request(SELF(Actor)->direction);
            SELF(Actor)->vars[0] = PARTY_SCRIPT_WALK_STEP_FADE_OUT;
            return;
        }
        if (flags & 0x4) {
            SELF(Actor)->direction = sel;
            Actor_SetSemiTransparent();
            SELF(Actor)->tint.rgb.flags = 1;
            Script_Request(SELF(Actor)->direction);
            SELF(Actor)->vars[0] = PARTY_SCRIPT_WALK_STEP_FADE_IN;
            return;
        }
        work = SELF(Actor);
        if (work->timer != 0) {
            delay = g_GameState->u.field.wait;
            if (delay != 0) {
                g_GameState->u.field.wait = (delay - 1);
            }
            SELF(Actor)->direction = sel;
            SELF(Actor)->vars[0]   = PARTY_SCRIPT_WALK_STEP_MOVE;
            sel += 8;
            SELF(Actor)->timer = (SELF(Actor)->timer - 1);
            Actor_MovementUpdate();
        } else {
            work->direction      = sel;
            SELF(Actor)->vars[0] = PARTY_SCRIPT_WALK_STEP_READ;
        }
        if ((g_Game.current->u.field.flags & 0x40) == 0) {
            Script_Request(sel);
        }
    }
}

/* func_801B6F1C */
/* Moves the actor for its remaining step frames, then reads the next record. */
/* func_801B6F1C */
MATCH void Party_ScriptWalkMove(void) {
    u8  count;
    u8  wait;
    u8  flags;
    u32 saved;

    count = SELF(Actor)->timer;
    if (count != 0) {
        SELF(Actor)->timer = (count - 1);
        Actor_MovementUpdate();
        return;
    }
    wait = g_Game.current->u.field.wait;
    if (wait == 0) {
        Party_ScriptWalkRead();
        return;
    }
    saved                        = SELF(Actor)->vel.z;
    g_Game.current->u.field.wait = (wait - 1);
    Area_RunWalk();
    flags = g_Game.current->u.field.flags;
    if (flags & 0x80) {
        SELF(Actor)->vel.z = saved;
    }
    count              = SELF(Actor)->timer;
    SELF(Actor)->timer = (count - 1);
    Actor_MovementUpdate();
}

/* func_801B6FDC */
/* Waits for the message window to close. */
/* func_801B6FDC */
MATCH void Party_ScriptWalkWaitMessage(void) {
    if (g_GameRequest == GAME_REQUEST_MESSAGE) {
        return;
    }
    g_Game.current->u.field.flags &= 0xDFu;
    SELF(Actor)->vars[0] = PARTY_SCRIPT_WALK_STEP_ALIGN;
}

/* func_801B7024 */
/* Fades the actor out until its tint reaches the end value. */
/* func_801B7024 */
MATCH void Party_ScriptWalkFadeOut(void) {
    u8 flags;

    if ((u8)Area_StepFadeOut(4) == 0)
        return;
    flags                         = g_Game.current->u.field.flags;
    g_Game.current->u.field.flags = (flags & 0xFD);
    SELF(Actor)->vars[0]          = PARTY_SCRIPT_WALK_STEP_READ;
}

/* func_801B707C */
/* Fades the actor back in and restores its palette. */
/* func_801B707C */
MATCH void Party_ScriptWalkFadeIn(void) {
    if (Area_StepFadeIn(4) & BYTE_MASK) {
        g_Game.current->u.field.flags &= 0xFB;
        SELF(Actor)->vars[0] = PARTY_SCRIPT_WALK_STEP_READ;
    }
}

/* func_801B70D4 */
/* Places the actor on party actor args[0], offset by row args[1], then runs the script walk. */
/* func_801B70D4 */
MATCH void Party_AttachRun(void) {
    Actor* work;
    s32    delta[VEC3_AXIS_COUNT];

    if (SELF(Actor)->timer == 0) {
        SELF(Actor)->active_flags |= 0x20;
        work = SELF(Actor);
        COORD3_COPY(work->pos, g_PartyActors[Seam_PartyActorSlot(work->args[0], PARTY_ACTOR_COUNT)].pos);
        work->angle.x = g_PartyActors[Seam_PartyActorSlot(work->args[0], PARTY_ACTOR_COUNT)].angle.x;
        work->angle.y = g_PartyActors[Seam_PartyActorSlot(work->args[0], PARTY_ACTOR_COUNT)].angle.y;
        work->angle.z = g_PartyActors[Seam_PartyActorSlot(work->args[0], PARTY_ACTOR_COUNT)].angle.z;
        Area_GetRoutePointOffset(delta, LOBU(SELF(Actor)->args[1]));
        work = SELF(Actor);
        work->pos.x.fixed += delta[0];
        work->pos.y.fixed += delta[1];
        COORD_INT(work->pos.z) += delta[2];
    }
    Party_ScriptWalkUpdate();
}

/* func_801B726C */
/* Runs the fade-in sub-step the actor's unk_03 selects. */
/* func_801B726C */
MATCH void Party_FadeInUpdate(void) {
    g_PartyFadeInStepHandlers[SELF(Actor)->vars[0]]();
}

/* Shows the actor at the faded-out tint and begins fading it in. */
/* func_801B72B0 */
MATCH void Party_FadeInStart(void) {
    ACTOR_BEGIN_FADE_IN();
    g_Game.current->u.field.mode.unsigned_value = 7;
    SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    SELF(Actor)->vars[0] = PARTY_FADE_IN_STEP_WAIT;
}

/* func_801B7344 */
/* Waits for the fade-in to end, then returns the actor to mode 1. */
/* func_801B7344 */
MATCH void Party_FadeInWait(void) {
    if (Area_StepFadeIn(8) & BYTE_MASK) {
        g_Game.current->u.field.mode.unsigned_value = 0;
        SELF(Actor)->header.mode                    = 1;
        ACTOR_CLEAR_STEP();
        SELF(Actor)->vars[0] = PARTY_FADE_IN_STEP_START;
    }
}

/* Merged from party_jump.c */
/* The party jump: run, start, launch, travel, fall and land. */

/* func_801B73B0 */
/* Runs the jump sub-step the actor's unk_03 selects. */
/* func_801B73B0 */
MATCH void Party_JumpUpdate(void) {
    g_PartyJumpStepHandlers[SELF(Actor)->vars[0]]();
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
        SELF(Actor)->timer = Seam_SafeDiv(32, rate);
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

/* Merged from party_ladder.c */
/* The party ladder transit: up and down. */

/* func_801B78B4 */
/* Runs the ladder transit for the actor's climb direction. */
/* func_801B78B4 */
MATCH void Party_LadderTransitUpdate(void) {
    g_Game.current->u.field.mode.unsigned_value = 3;
    g_PartyLadderTransits[SELF(Actor)->vars[0]]();
}

/* func_801B790C */
/* Runs the up-ladder sub-step the actor's unk_04 selects. */
/* func_801B790C */
MATCH void Party_LadderUpRun(void) {
    Callback handler = g_PartyLadderUpStepHandlers[SELF(Actor)->vars[1]];
    handler();
}

/* func_801B7950 */
/* Grabs the ladder and starts the climb. */
/* func_801B7950 */
MATCH void Party_LadderUpGrab(void) {
    Actor* actor;

    Area_ClimbStartGrab();
    actor = SELF(Actor);
    actor->vars[1]++;
}

/* func_801B7988 */
/* Climbs the actor up out of the area and requests the area change. */
/* func_801B7988 */
MATCH void Party_LadderUpLeave(void) {
    u16 next;

    next = COORD_INT(SELF(Actor)->pos.z);
    next += 0x10;
    COORD_INT(SELF(Actor)->pos.z) = next;
    if ((s16)next > Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed) + 0x200)
        g_GameRequest = GAME_REQUEST_AREA_CHANGE;
    Script_AnimStepLoop();
}

/* func_801B79F8 */
/* Places the actor below the ground at the ladder foot, ready to climb up. */
/* func_801B79F8 */
MATCH void Party_LadderUpEnter(void) {
    COORD_INT(SELF(Actor)->pos.z) = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed) - 0x200;
    SELF(Actor)->pos.x.fixed -=
        g_FacingOffsets[SELF(Actor)->direction].x * ((SELF(Actor)->voice_flags.scene_flag + 1) << 5);
    SELF(Actor)->pos.y.fixed -=
        g_FacingOffsets[SELF(Actor)->direction].y * ((SELF(Actor)->voice_flags.scene_flag + 1) << 5);
    if (SELF(Actor)->direction == FACING_LEFT) {
        Script_Request(0x3C);
    } else {
        Script_Request(0x3D);
    }
    if (SELF(Actor)->vars[2] != 0) {
        ACTOR_BEGIN_FADE_IN();
        SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
        SELF(Actor)->vars[1] = PARTY_LADDER_UP_STEP_WAIT_FADE_IN;
    } else {
        SELF(Actor)->vars[1] = PARTY_LADDER_UP_STEP_CLIMB;
    }
}

/* func_801B7B54 */
/* Raises the actor up the ladder to the dismount height. */
/* func_801B7B54 */
MATCH void Party_LadderUpClimb(void) {
    u16 next;

    next = COORD_INT(SELF(Actor)->pos.z);
    next += 0x10;
    LOHU(COORD_INT(SELF(Actor)->pos.z)) = next;
    if ((s16)next >= Area_HeightRead(g_PartyGatherOriginX, g_PartyGatherOriginY) -
                         g_AreaClimbHeightOffsets[g_Game.current->chr.character_id]) {
        Area_ClimbDismountBegin();
        SELF(Actor)->vars[1]++;
    } else {
        Script_AnimStepLoop();
    }
}

/* func_801B7C10 */
MATCH void Party_LadderUpDismount(void) {
    if (Area_ClimbDismountRise() & BYTE_MASK) {
        SELF(Actor)->vars[1]++;
    }
}

/* func_801B7C58 */
/* Begins stepping off the ladder. */
/* func_801B7C58 */
MATCH void Party_LadderUpExitBegin(void) {
    if (Area_ClimbDismountExitBegin() & BYTE_MASK) {
        SELF(Actor)->vars[1]++;
    }
}

/* func_801B7CA0 */
/* Steps off the ladder, then clears the entry flag. */
/* func_801B7CA0 */
MATCH void Party_LadderUpExit(void) {
    if ((Area_ClimbDismountExit() & BYTE_MASK) && (SELF(Actor)->vars[2] == 0)) {
        g_AreaWalkFlags &= ~AREA_WALK_ENTRY_ACTIVE;
    }
}

/* func_801B7D00 */
/* Runs the down-ladder sub-step the actor's unk_04 selects. */
/* func_801B7D00 */
MATCH void Party_LadderDownUpdate(void) {
    g_PartyLadderDownStepHandlers[SELF(Actor)->vars[1]]();
}

/* func_801B7D44 */
/* Starts the approach to the ladder top and marks the area entry active. */
/* func_801B7D44 */
MATCH void Party_LadderDownApproachBegin(void) {
    Area_ClimbMountApproachBegin();
    g_AreaWalkFlags |= AREA_WALK_ENTRY_ACTIVE;
    SELF(Actor)->vars[1] = PARTY_LADDER_DOWN_STEP_APPROACH;
}

/* func_801B7D84 */
/* Walks the actor to the ladder top. */
/* func_801B7D84 */
MATCH void Party_LadderDownApproach(void) {
    if (Area_ClimbMountApproach() & BYTE_MASK) {
        SELF(Actor)->vars[1] = PARTY_LADDER_DOWN_STEP_TURN;
    }
}

/* func_801B7DC0 */
MATCH void Party_LadderDownTurn(void) {
    if (Area_ClimbMountTurn() & BYTE_MASK) {
        SELF(Actor)->vars[1] = PARTY_LADDER_DOWN_STEP_TURN_WAIT;
    }
}

/* func_801B7DFC */
MATCH void Party_LadderDownTurnWait(void) {
    if (Area_ClimbMountTurnWait() & BYTE_MASK) {
        SELF(Actor)->vars[1] = PARTY_LADDER_DOWN_STEP_LOWER;
    }
}

/* func_801B7E38 */
MATCH void Party_LadderDownLower(void) {
    if (Area_ClimbMountLower() & BYTE_MASK) {
        SELF(Actor)->vars[1] = PARTY_LADDER_DOWN_STEP_LEAVE;
    }
}

/* func_801B7E74 */
/* Climbs the actor down out of the area and requests the area change. */
/* func_801B7E74 */
MATCH void Party_LadderDownLeave(void) {
    u16 next;

    next = COORD_INT(SELF(Actor)->pos.z);
    next -= 0x10;
    LOHU(COORD_INT(SELF(Actor)->pos.z)) = next;
    if ((s16)next < Area_HeightRead(g_PartyGatherOriginX, g_PartyGatherOriginY) - 0x200)
        g_GameRequest = GAME_REQUEST_AREA_CHANGE;
    Script_AnimStepLoop();
}

/* func_801B7EF0 */
/* Places the actor above the ground at the ladder top, ready to climb down. */
/* func_801B7EF0 */
MATCH void Party_LadderDownEnter(void) {
    s32 script_id;

    COORD_INT(SELF(Actor)->pos.z) = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed) + 0x200;
    script_id                     = 0x3D;
    if (SELF(Actor)->direction == FACING_RIGHT) {
        script_id = 0x3C;
    }
    Script_Request(script_id);
    if (SELF(Actor)->vars[2] != 0) {
        ACTOR_BEGIN_FADE_IN();
        SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
        SELF(Actor)->vars[1] = PARTY_LADDER_DOWN_STEP_WAIT_FADE_IN;
    } else {
        SELF(Actor)->vars[1] = PARTY_LADDER_DOWN_STEP_DESCEND;
    }
}

/* func_801B7FE0 */
/* Lowers the actor down the ladder to the ground. */
/* func_801B7FE0 */
MATCH void Party_LadderDownDescend(void) {
    Actor* work;
    Actor* store;
    s16    floor_z;
    u8     arg;

    work = SELF(Actor);
    COORD_INT(work->pos.z) -= 16;
    if ((s16)COORD_INT(work->pos.z) < Area_HeightRead(work->pos.x.fixed, work->pos.y.fixed)) {
        floor_z                 = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
        store                   = SELF(Actor);
        store->timer            = 2;
        COORD_INT(store->pos.z) = floor_z;
        SELF(Actor)->counter    = 0;
        Script_Request((SELF(Actor)->direction == FACING_RIGHT) ? 7 : 1);
        SELF(Actor)->vars[1] = PARTY_LADDER_DOWN_STEP_DISMOUNT;
    }
    Script_AnimStepLoop();
}

/* func_801B80B4 */
/* Steps the dismount frames, then returns the actor to mode 1. */
/* func_801B80B4 */
MATCH void Party_LadderDownDismount(void) {
    s32 next_step;

    SELF(Actor)->timer = (SELF(Actor)->timer - 1);
    if (SELF(Actor)->timer != 0) {
        return;
    }
    SELF(Actor)->counter = (SELF(Actor)->counter + 1);
    if (SELF(Actor)->direction == FACING_RIGHT) {
        next_step = 7;
        next_step -= SELF(Actor)->counter;
    } else {
        next_step = SELF(Actor)->counter;
        next_step += 1;
    }
    Script_Request(next_step);
    if (SELF(Actor)->counter == 4) {
        if (SELF(Actor)->vars[2] == 0) {
            g_AreaWalkFlags &= ~AREA_WALK_ENTRY_ACTIVE;
        }
        SELF(Actor)->timer       = 0;
        SELF(Actor)->counter     = 0;
        SELF(Actor)->header.mode = 1;
        ACTOR_CLEAR_STEP();
        SELF(Actor)->vars[0] = 0;
        SELF(Actor)->vars[1] = PARTY_LADDER_DOWN_STEP_APPROACH_BEGIN;
    } else {
        SELF(Actor)->timer = 2;
    }
}

/* func_801B81EC */
/* Waits for the fade-in to end, then advances the ladder sub-step. */
/* func_801B81EC */
MATCH void Party_LadderWaitFadeIn(void) {
    if (Area_StepFadeIn(8) & BYTE_MASK) {
        SELF(Actor)->vars[1]++;
    }
}

/* Merged from party_walk_transit.c */
/* The party walk transit: exit and enter. */

/* func_801B8234 */
/* Runs the walk transit sub-step the actor's unk_03 selects. */
/* func_801B8234 */
MATCH void Party_WalkTransitUpdate(void) {
    g_Game.current->u.field.mode.unsigned_value = 2;
    g_PartyWalkTransitStepHandlers[SELF(Actor)->vars[0]]();
}

/* func_801B828C */
/* Marks the area entry active and starts the walk animation. */
/* func_801B828C */
MATCH void Party_WalkExitBegin(void) {
    g_AreaWalkFlags |= AREA_WALK_ENTRY_ACTIVE;
    Script_Request((SELF(Actor)->direction + 8));
    SELF(Actor)->timer   = 0;
    SELF(Actor)->counter = 0;
    SELF(Actor)->vars[0] = (SELF(Actor)->vars[0] + 1);
}

/* func_801B830C */
/* Walks the actor out and requests the area change on the third step. */
/* func_801B830C */
MATCH void Party_WalkExit(void) {
    u8 step;

    if (SELF(Actor)->timer == 0) {
        step                 = SELF(Actor)->counter + 1;
        SELF(Actor)->counter = step;
        if (step == 3) {
            g_GameRequest = GAME_REQUEST_AREA_CHANGE;
        }
        Area_RunWalk();
    }
    SELF(Actor)->timer = SELF(Actor)->timer - 1;
    Actor_MovementUpdate();
    Script_AnimStepLoop();
}

/* func_801B8394 */
/* Places the actor a few steps back from its spot and starts the walk in. */
/* func_801B8394 */
MATCH void Party_WalkEnterBegin(void) {
    if (SELF(Actor)->voice_flags.scene_flag != 0) {
        SELF(Actor)->pos.x.fixed -= g_FacingOffsets[SELF(Actor)->direction].x * 0x60;
        SELF(Actor)->pos.y.fixed -= g_FacingOffsets[SELF(Actor)->direction].y * 0x60;
        SELF(Actor)->counter = 7;
    } else {
        SELF(Actor)->pos.x.fixed -= g_FacingOffsets[SELF(Actor)->direction].x * 0x40;
        SELF(Actor)->pos.y.fixed -= g_FacingOffsets[SELF(Actor)->direction].y * 0x40;
        SELF(Actor)->counter = 5;
    }
    SELF(Actor)->timer            = 0;
    COORD_INT(SELF(Actor)->pos.z) = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    g_Game.current->u.field.counter.unsigned_value = 2;
    Script_Request(SELF(Actor)->direction + 8);
    if (SELF(Actor)->vars[2] != 0) {
        ACTOR_BEGIN_FADE_IN();
        SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
        SELF(Actor)->vars[0] = PARTY_WALK_TRANSIT_STEP_ENTER_FADE_WAIT;
    } else {
        SELF(Actor)->vars[0] = PARTY_WALK_TRANSIT_STEP_ENTER;
    }
}

/* func_801B8578 */
/* Waits for the fade-in to end, then advances the sub-step. */
/* func_801B8578 */
MATCH void Party_WalkEnterFadeWait(void) {
    if (Area_StepFadeIn(8) & BYTE_MASK) {
        SELF(Actor)->vars[0] = (SELF(Actor)->vars[0] + 1);
    }
}

/* func_801B85C0 */
/* Walks the actor in to its spot, then returns it to mode 1. */
/* func_801B85C0 */
MATCH void Party_WalkEnter(void) {
    u8           delay;
    PartyMember* record;

    if (SELF(Actor)->timer == 0) {
        delay                = SELF(Actor)->counter - 1;
        SELF(Actor)->counter = delay;
        if ((delay & BYTE_MASK) == 0) {
            if (SELF(Actor)->vars[2] == 0) {
                g_AreaWalkFlags &= ~AREA_WALK_ENTRY_ACTIVE;
            }
            g_Game.current->u.field.counter.value = 3;
            record                                = g_Game.current;
            SELF(Actor)->vel.x                    = 0;
            SELF(Actor)->vel.y                    = 0;
            record->u.field.mode.unsigned_value   = 0;
            SELF(Actor)->header.mode              = 1;
            ACTOR_CLEAR_STEP();
            SELF(Actor)->vars[0] = PARTY_WALK_TRANSIT_STEP_EXIT_BEGIN;
            SELF(Actor)->timer   = 0;
            SELF(Actor)->counter = 0;
            Script_Request(SELF(Actor)->direction);
            return;
        }
        Area_RunWalk();
    }
    SELF(Actor)->timer = (SELF(Actor)->timer - 1);
    Actor_MovementUpdate();
    Script_AnimStepLoop();
}

/* Merged from party_cell_walk.c */
/* The party cell walk and the fall through. */

#define FALL_STEP_HEIGHT_SLOTS 2

static void Party_CellWalkEnd(void);

static void Party_PickFallFacing(void);
static bool Party_IsAtLedgeEdge(void);
static bool Party_CanClimbStep(s32 pos_x, s32 pos_y, s16* distance_out, s32 probe_mode);

/* func_801B870C */
/* Runs the cell walk sub-step the actor's unk_03 selects, then advances the animation. */
/* func_801B870C */
MATCH void Party_CellWalkUpdate(void) {
    /* INFERRED: g_Game.current is an untyped work record in this TU. Offset 0x12B is a u8 flag (also written by Area_ClimbDismountExit). Promotion to a named field needs a proven struct owner/layout from callers, strides, and field accesses. */
    g_Game.current->u.field.mode.unsigned_value = 5;
    g_PartyCellWalkStepHandlers[SELF(Actor)->vars[0]]();
    Script_AnimStepLoop();
}

/* func_801B876C */
/* Stores the actor's facing as its walk direction and sets the run speed index. */
/* func_801B876C */
MATCH void Party_CellWalkStart(void) {
    SELF(Actor)->timer                             = 0;
    SELF(Actor)->param.value                       = SELF(Actor)->direction;
    g_Game.current->u.field.counter.unsigned_value = 4;
    SELF(Actor)->vars[0]                           = PARTY_CELL_WALK_STEP_MOVE;
}

/* func_801B87B8 */
/* Walks the actor by the pad direction until its footprint is clear of the cell, or hands over to the jump. */
/* func_801B87B8 */
MATCH void Party_CellWalkMove(void) {
    Actor* work;

    if (SELF(Actor)->timer == 0) {
        if (Area_CellTestCorners(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed,
                                 SELF(Actor)->voice_flags.scene_flag, 0xD0, 0) &
            BYTE_MASK) {
            Party_CellWalkEnd();
            return;
        }
        Party_PickFallFacing();
        if (Party_IsAtLedgeEdge() & BYTE_MASK) {
            Script_Request(SELF(Actor)->direction);
            SELF(Actor)->header.step = PARTY_MOVE_STEP_JUMP;
            SELF(Actor)->vars[0]     = PARTY_CELL_WALK_STEP_START;
            return;
        }
        if ((Party_GetWalkType() & BYTE_MASK) == 0) {
            work            = SELF(Actor);
            work->direction = (work->direction + 1);
            Party_GetWalkType();
        }
        switch (g_PadStates[0].held & INPUT_DIRECTIONAL) {
            case PADLup:
                SELF(Actor)->param.value = 0;
                break;
            case PADLup | PADLright:
                SELF(Actor)->param.value = 1;
                break;
            case PADLright:
                SELF(Actor)->param.value = 2;
                break;
            case PADLright | PADLdown:
                SELF(Actor)->param.value = 3;
                break;
            case PADLdown:
                SELF(Actor)->param.value = 4;
                break;
            case PADLdown | PADLleft:
                SELF(Actor)->param.value = 5;
                break;
            case PADLleft:
                SELF(Actor)->param.value = 6;
                break;
            case PADLleft | PADLup:
                SELF(Actor)->param.value = 7;
                break;
        }
        Script_Request((SELF(Actor)->param.value + 8) & BYTE_MASK);
        Area_RunWalk();
    }
    SELF(Actor)->timer -= 1;
    Actor_MovementUpdate();
    Script_AnimStepLoop();
}

/* func_801B8A0C */
/* Returns the actor to mode 1, facing its stored walk direction. */
/* func_801B8A0C */
MATCH static void Party_CellWalkEnd(void) {
    Actor* work;

    g_Game.current->u.field.counter.value = 3;
    work                                  = SELF(Actor);
    work->direction                       = work->param.value;
    Script_Request(SELF(Actor)->direction);
    g_Game.current->u.field.mode.value = 0;
    SELF(Actor)->header.mode           = 1;
    SELF(Actor)->header.step           = 0;
    SELF(Actor)->vars[0]               = 0;
}

/* func_801B8A9C */
MATCH static void Party_PickFallFacing(void) {
    s16 vals[FALL_STEP_HEIGHT_SLOTS];
    u8  route;
    /* FAKE: retail keeps the direction counter in s2. */
    FAKE_REG(s32, count, "s2");
    /* FAKE: retail keeps the step count in v1. */
    FAKE_REG(s32, steps, "v1");
    s32 word;
    /* FAKE: retail keeps the work-area pointer in a1. */
    FAKE_REG(Actor*, work, "a1");
    s32        pos_x;
    s32        pos_y;
    u8         index_copy;
    const s32* px;
    s32*       py;
    s32        found;
    s32        iter;

    count = 0;
loop_top:
    work  = SELF(Actor);
    route = count;
    route = (work->direction + route) & 0x7;
    word  = work->voice_flags.raw;
    pos_x = work->pos.x.fixed + g_FacingStepOffsets[route].x * (steps = (word & BYTE_MASK) + 1);
    pos_y = work->pos.y.fixed + g_FacingStepOffsets[route].y * steps;
    if ((Game_TestPlacement(pos_x, pos_y, (u8)word, COORD_INT(SELF(Actor)->pos.z)) & BYTE_MASK) != 0u ||
        (Area_CellTestCorners(pos_x, pos_y, SELF(Actor)->voice_flags.scene_flag, 0xD0, 0) & BYTE_MASK) == 0u) {
        count++;
        if (count < 8) {
            goto loop_top;
        }
        found   = 1;
        route   = SELF(Actor)->direction;
        vals[0] = COORD_INT(SELF(Actor)->pos.z);
        for (iter = 0; iter < 4; iter++) {
            index_copy = iter * 2 + 1;
            px         = &g_FacingStepOffsets[(index_copy & BYTE_MASK)].x;
            py         = (s32*)&g_FacingStepY[(index_copy & BYTE_MASK) * 2];
            if ((Party_CanClimbStep(SELF(Actor)->pos.x.fixed + *px, SELF(Actor)->pos.y.fixed + *py, &vals[found], 1) &
                 BYTE_MASK) != 0u) {
                found++;
            }
            if (found == 2) {
                /* FAKE: the block steers regalloc */
                do {
                    found = 1;
                    if (vals[1] < vals[0]) {
                        vals[0] = vals[1];
                        route   = index_copy;
                    }
                } while (0);
            }
        }
    }
    SELF(Actor)->direction = route;
}

/* func_801B8C64 */
MATCH static bool Party_CanClimbStep(s32 pos_x, s32 pos_y, s16* distance_out, s32 probe_mode) {
    s16 climb;

    climb         = Area_HeightReadStep(pos_x, pos_y, probe_mode & BYTE_MASK);
    *distance_out = climb;
    if (g_ScratchPad.cells.bytes[0] != 0 && climb >= 0x41 &&
        COORD_INT(SELF(Actor)->pos.z) < Area_HeightRead(pos_x, pos_y)) {
        return 0;
    }
    *distance_out = Area_HeightRead(pos_x, pos_y);
    return 1;
}

/* Scratch byte 0: nonzero while the current route probe is active. */

/* func_801B8D18 */
MATCH static bool Party_IsAtLedgeEdge(void) {
    s16 value;
    s32 x;
    s32 y;

    if (SELF(Actor)->voice_flags.scene_flag == 0) {
        if (SELF(Actor)->direction == FACING_RIGHT) {
            if (COORD_FRAC(SELF(Actor)->pos.x) != 0) {
                return false;
            }
            x     = SELF(Actor)->pos.x.fixed + COORD_HALF;
            y     = SELF(Actor)->pos.y.fixed & 0xFFFF0000;
            value = Area_HeightReadStep(x, y, FACING_RIGHT);
            if (g_ScratchPad.cells.bytes[0] == 0 || value < 0x41) {
                return false;
            }
            if (COORD_FRAC(SELF(Actor)->pos.y) != 0) {
                value = Area_HeightReadStep(x, y + COORD_HALF, FACING_RIGHT);
                if (g_ScratchPad.cells.bytes[0] == 0 || value < 0x41) {
                    return false;
                }
            }
            return true;
        }
        if (SELF(Actor)->direction == FACING_DOWN) {
            if (COORD_FRAC(SELF(Actor)->pos.y) != 0) {
                return false;
            }
            x     = SELF(Actor)->pos.x.fixed & 0xFFFF0000;
            y     = SELF(Actor)->pos.y.fixed + COORD_HALF;
            value = Area_HeightReadStep(x, y, FACING_DOWN);
            if (g_ScratchPad.cells.bytes[0] == 0 || value < 0x41) {
                return false;
            }
            if (COORD_FRAC(SELF(Actor)->pos.x) != 0) {
                value = Area_HeightReadStep(x + COORD_HALF, y, FACING_DOWN);
                if (g_ScratchPad.cells.bytes[0] == 0 || value < 0x41) {
                    return false;
                }
            }
            return true;
        }
        return false;
    }

    if (SELF(Actor)->direction == FACING_RIGHT) {
        if (COORD_FRAC(SELF(Actor)->pos.x) == 0) {
            return false;
        }
        x     = SELF(Actor)->pos.x.fixed + TO_COORD(1);
        y     = SELF(Actor)->pos.y.fixed & 0xFFFF0000;
        value = Area_HeightReadStep(x, y, FACING_RIGHT);
        if (g_ScratchPad.cells.bytes[0] == 0 || value < 0x41) {
            return false;
        }
        y |= 32768;
        value = Area_HeightReadStep(x, y, FACING_RIGHT);
        if (g_ScratchPad.cells.bytes[0] == 0 || value < 0x41) {
            return false;
        }
        if (COORD_FRAC(SELF(Actor)->pos.y) == 0) {
            value = Area_HeightReadStep(x, y - TO_COORD(1), FACING_RIGHT);
            if (g_ScratchPad.cells.bytes[0] == 0 || value < 0x41) {
                return false;
            }
        }
        return true;
    }
    if (SELF(Actor)->direction == FACING_DOWN) {
        if (COORD_FRAC(SELF(Actor)->pos.y) == 0) {
            return false;
        }
        x     = SELF(Actor)->pos.x.fixed & 0xFFFF0000;
        y     = SELF(Actor)->pos.y.fixed + TO_COORD(1);
        value = Area_HeightReadStep(x, y, FACING_DOWN);
        if (g_ScratchPad.cells.bytes[0] == 0 || value < 0x41) {
            return false;
        }
        x |= 32768;
        value = Area_HeightReadStep(x, y, FACING_DOWN);
        if (g_ScratchPad.cells.bytes[0] == 0 || value < 0x41) {
            return false;
        }
        if (COORD_FRAC(SELF(Actor)->pos.x) == 0) {
            value = Area_HeightReadStep(x - TO_COORD(1), y, FACING_RIGHT);
            if (g_ScratchPad.cells.bytes[0] == 0 || value < 0x41) {
                return false;
            }
        }
        return true;
    }
    return false;
}

/* func_801B9048 */
/* Runs the fall sub-step the actor's unk_03 selects. */
/* func_801B9048 */
MATCH void Party_FallThroughUpdate(void) {
    g_Game.current->u.field.mode.unsigned_value = 6;
    g_PartyFallThroughStepHandlers[SELF(Actor)->vars[0]]();
}

/* func_801B90A0 */
/* Plays the fall sound and requests the area link of the cell. */
/* func_801B90A0 */
MATCH void Party_FallThroughStart(void) {
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
    Area_RequestLinkAtCell(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y));
    SELF(Actor)->vel.z = 0;
    Script_Request(SELF(Actor)->direction);
    SELF(Actor)->vars[0] = PARTY_FALL_THROUGH_STEP_SPIN;
}

/* func_801B9100 */
/* Spins the actor as it sinks and requests the area change once it is far below the ground. */
/* func_801B9100 */
MATCH void Party_FallThroughSpin(void) {
    Actor* work;
    s32    adjustment;
    s16    distance;

    work            = SELF(Actor);
    work->direction = (work->direction + 1) & 0x7;
    adjustment      = work->vel.z - 8;
    COORD_INT(work->pos.z) += adjustment;
    work->vel.z = adjustment;
    Script_Request(SELF(Actor)->direction);
    distance = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    if (distance - (s16)COORD_INT(SELF(Actor)->pos.z) >= 257) {
        u8* state = &g_GameRequest;

        if (*state != GAME_REQUEST_AREA_CHANGE) {
            *state = GAME_REQUEST_AREA_CHANGE;
            g_AreaWalkFlags |= 0x200;
        }
    }
}
