#include "engine/game/00/game_00.h"
#include "common/bounds.h"

#define PARTY_WALK_CELL_3_COUNT 3
#define PARTY_WALK_CELL_5_COUNT 5

static s32  Party_IsStepTooHighRead(s32 x, s32 y);
static s32  Party_GetWalkTypeWide(void);
static s32  Party_GetWalkTypeSingle(void);
static u8   Party_EvalWalkCells3(u8 cell0, u8 cell1, s8 cell2);
static s32  Party_MapSpecialCellAction(s32 selector);
static bool Party_ResolveBlockedFacing(void);
static bool Party_IsLedgeFacingMatch(s32 command);

/* Runs the handler of the actor's current step in mode 2. */
/* func_801B69C0 */
MATCH void Party_UpdateMoveStep(void) {
    g_PartyMoveStepHandlers[SELF(Actor)->header.step]();
}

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

/* Waits for the message window to close. */
/* func_801B6FDC */
MATCH void Party_ScriptWalkWaitMessage(void) {
    if (g_GameRequest == GAME_REQUEST_MESSAGE) {
        return;
    }
    g_Game.current->u.field.flags &= 0xDFu;
    SELF(Actor)->vars[0] = PARTY_SCRIPT_WALK_STEP_ALIGN;
}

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

/* Fades the actor back in and restores its palette. */
/* func_801B707C */
MATCH void Party_ScriptWalkFadeIn(void) {
    if (Area_StepFadeIn(4) & BYTE_MASK) {
        g_Game.current->u.field.flags &= 0xFB;
        SELF(Actor)->vars[0] = PARTY_SCRIPT_WALK_STEP_READ;
    }
}

/* Places the actor on party actor args[0], offset by row args[1], then runs the script walk. */
/* func_801B70D4 */
MATCH void Party_AttachRun(void) {
    Actor* work;
    s32    delta[VEC3_AXIS_COUNT];

    if (SELF(Actor)->timer == 0) {
        SELF(Actor)->active_flags |= 0x20;
        work = SELF(Actor);
        COORD3_COPY(work->pos, g_PartyActors[SafeIndex(work->args[0], PARTY_ACTOR_COUNT, 0u)].pos);
        work->angle.x = g_PartyActors[SafeIndex(work->args[0], PARTY_ACTOR_COUNT, 0u)].angle.x;
        work->angle.y = g_PartyActors[SafeIndex(work->args[0], PARTY_ACTOR_COUNT, 0u)].angle.y;
        work->angle.z = g_PartyActors[SafeIndex(work->args[0], PARTY_ACTOR_COUNT, 0u)].angle.z;
        Area_GetRoutePointOffset(delta, LOBU(SELF(Actor)->args[1]));
        work = SELF(Actor);
        work->pos.x.fixed += delta[0];
        work->pos.y.fixed += delta[1];
        COORD_INT(work->pos.z) += delta[2];
    }
    Party_ScriptWalkUpdate();
}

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

/* Runs the jump sub-step the actor's unk_03 selects. */
/* func_801B73B0 */
MATCH void Party_JumpUpdate(void) {
    g_PartyJumpStepHandlers[SELF(Actor)->vars[0]]();
}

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

/* Sets the jump velocity and gravity and plays the jump sound. */
/* func_801B744C */
MATCH void Party_JumpLaunch(void) {
    u8 rate;

    if (Script_AnimStepOnce() & BYTE_MASK) {
        rate = ReadU8(g_RouteSpeedScale, ROUTE_SPEED_SCALE_COUNT, g_Game.current->u.field.counter.unsigned_value, 0);
        SELF(Actor)->timer = DivSafe(32, rate);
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

/* Runs the ladder transit for the actor's climb direction. */
/* func_801B78B4 */
MATCH void Party_LadderTransitUpdate(void) {
    g_Game.current->u.field.mode.unsigned_value = 3;
    g_PartyLadderTransits[SELF(Actor)->vars[0]]();
}

/* Runs the up-ladder sub-step the actor's unk_04 selects. */
/* func_801B790C */
MATCH void Party_LadderUpRun(void) {
    Callback handler = g_PartyLadderUpStepHandlers[SELF(Actor)->vars[1]];
    handler();
}

/* Grabs the ladder and starts the climb. */
/* func_801B7950 */
MATCH void Party_LadderUpGrab(void) {
    Actor* actor;

    Area_ClimbStartGrab();
    actor = SELF(Actor);
    actor->vars[1]++;
}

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

/* Begins stepping off the ladder. */
/* func_801B7C58 */
MATCH void Party_LadderUpExitBegin(void) {
    if (Area_ClimbDismountExitBegin() & BYTE_MASK) {
        SELF(Actor)->vars[1]++;
    }
}

/* Steps off the ladder, then clears the entry flag. */
/* func_801B7CA0 */
MATCH void Party_LadderUpExit(void) {
    if ((Area_ClimbDismountExit() & BYTE_MASK) && (SELF(Actor)->vars[2] == 0)) {
        g_AreaWalkFlags &= ~AREA_WALK_ENTRY_ACTIVE;
    }
}

/* Runs the down-ladder sub-step the actor's unk_04 selects. */
/* func_801B7D00 */
MATCH void Party_LadderDownUpdate(void) {
    g_PartyLadderDownStepHandlers[SELF(Actor)->vars[1]]();
}

/* Starts the approach to the ladder top and marks the area entry active. */
/* func_801B7D44 */
MATCH void Party_LadderDownApproachBegin(void) {
    Area_ClimbMountApproachBegin();
    g_AreaWalkFlags |= AREA_WALK_ENTRY_ACTIVE;
    SELF(Actor)->vars[1] = PARTY_LADDER_DOWN_STEP_APPROACH;
}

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

/* Waits for the fade-in to end, then advances the ladder sub-step. */
/* func_801B81EC */
MATCH void Party_LadderWaitFadeIn(void) {
    if (Area_StepFadeIn(8) & BYTE_MASK) {
        SELF(Actor)->vars[1]++;
    }
}

/* Merged from party_walk_transit.c */
/* The party walk transit: exit and enter. */

/* Runs the walk transit sub-step the actor's unk_03 selects. */
/* func_801B8234 */
MATCH void Party_WalkTransitUpdate(void) {
    g_Game.current->u.field.mode.unsigned_value = 2;
    g_PartyWalkTransitStepHandlers[SELF(Actor)->vars[0]]();
}

/* Marks the area entry active and starts the walk animation. */
/* func_801B828C */
MATCH void Party_WalkExitBegin(void) {
    g_AreaWalkFlags |= AREA_WALK_ENTRY_ACTIVE;
    Script_Request((SELF(Actor)->direction + 8));
    SELF(Actor)->timer   = 0;
    SELF(Actor)->counter = 0;
    SELF(Actor)->vars[0] = (SELF(Actor)->vars[0] + 1);
}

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

/* Waits for the fade-in to end, then advances the sub-step. */
/* func_801B8578 */
MATCH void Party_WalkEnterFadeWait(void) {
    if (Area_StepFadeIn(8) & BYTE_MASK) {
        SELF(Actor)->vars[0] = (SELF(Actor)->vars[0] + 1);
    }
}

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

/* Runs the cell walk sub-step the actor's unk_03 selects, then advances the animation. */
/* func_801B870C */
MATCH void Party_CellWalkUpdate(void) {
    /* INFERRED: g_Game.current is an untyped work record in this TU. Offset 0x12B is a u8 flag (also written by Area_ClimbDismountExit). Promotion to a named field needs a proven struct owner/layout from callers, strides, and field accesses. */
    g_Game.current->u.field.mode.unsigned_value = 5;
    g_PartyCellWalkStepHandlers[SELF(Actor)->vars[0]]();
    Script_AnimStepLoop();
}

/* Stores the actor's facing as its walk direction and sets the run speed index. */
/* func_801B876C */
MATCH void Party_CellWalkStart(void) {
    SELF(Actor)->timer                             = 0;
    SELF(Actor)->param.value                       = SELF(Actor)->direction;
    g_Game.current->u.field.counter.unsigned_value = 4;
    SELF(Actor)->vars[0]                           = PARTY_CELL_WALK_STEP_MOVE;
}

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

/* Runs the fall sub-step the actor's unk_03 selects. */
/* func_801B9048 */
MATCH void Party_FallThroughUpdate(void) {
    g_Game.current->u.field.mode.unsigned_value = 6;
    g_PartyFallThroughStepHandlers[SELF(Actor)->vars[0]]();
}

/* Plays the fall sound and requests the area link of the cell. */
/* func_801B90A0 */
MATCH void Party_FallThroughStart(void) {
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
    Area_RequestLinkAtCell(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y));
    SELF(Actor)->vel.z = 0;
    Script_Request(SELF(Actor)->direction);
    SELF(Actor)->vars[0] = PARTY_FALL_THROUGH_STEP_SPIN;
}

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

/* Runs the floor damage sub-step the actor's unk_03 selects. */
/* func_801B91CC */
MATCH void Party_FloorDamageRun(void) {
    g_PartyFloorDamageStepHandlers[SELF(Actor)->vars[0]]();
}

/* Applies the floor damage, knocks the actor back a step and starts the blink. */
/* func_801B9210 */
MATCH void Party_FloorDamageStart(void) {
    u8  saved;
    u8  mode;
    s32 v;

    if (SELF(Actor)->tint.rgb.flags != 0) {
        GFX_PaletteLoad((GAME_PALETTE_STAGE + (SELF(Actor)->vars[2] << 6)), 0);
        SELF(Actor)->header.flags &= ~ACTOR_FLAG_SEMI_TRANSPARENT;
        SELF(Actor)->tint.rgb.flags = 0;
        ACTOR_CLEAR_TINT();
    }
    SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    if ((SELF(Actor)->pos.x.fixed & 0x7FFF) != 0 || (SELF(Actor)->pos.y.fixed & 0x7FFF) != 0) {
        SELF(Actor)->pos.x.fixed = (SELF(Actor)->pos.x.fixed + 0x4800) & ~0x7FFF;
        SELF(Actor)->pos.y.fixed = (SELF(Actor)->pos.y.fixed + 0x4800) & ~0x7FFF;
        COORD_INT(SELF(Actor)->pos.z) =
            Area_HeightReadStep(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, SELF(Actor)->direction);
        if (SELF(Actor)->vars[2] == 0) {
            v                           = SELF(Actor)->pos.x.fixed;
            g_AreaCamera.scroll_x.fixed = v;
            v                           = SELF(Actor)->pos.y.fixed;
            g_AreaCamera.scroll_y.fixed = v;
            Area_InitMapRenderer();
        }
    }
    saved                  = SELF(Actor)->direction;
    SELF(Actor)->direction = saved ^ 0x4;
    mode                   = Party_GetWalkType();
    if (mode == 1 || mode == 3) {
        if ((Port_ShlI32(Area_GetActorFacingStepX(), 24)) != 0) {
            SELF(Actor)->timer = 0;
            Actor_ClearVelocity();
        } else {
            Area_RunWalk();
            SELF(Actor)->timer--;
            Actor_Move();
        }
    } else {
        Actor_ClearVelocity();
    }
    Party_FloorDamageApply(SELF(Actor)->param.value);
    SELF(Actor)->direction = saved;
    SELF(Actor)->counter   = 8;
    Script_Request(SELF(Actor)->direction);
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 8));
    SELF(Actor)->vars[0]++;
}

/* Blinks the actor for eight frames, then returns it to mode 1. */
/* func_801B9478 */
MATCH void Party_FloorDamageBlink(void) {
    Actor* work;
    Actor* flag_work;
    u8     countdown;

    if (SELF(Actor)->timer != 0) {
        Actor_Move();
        work        = SELF(Actor);
        work->timer = (work->timer - 1);
        if (SELF(Actor)->timer == 0) {
            Actor_ClearVelocity();
        }
    }
    work      = SELF(Actor);
    countdown = work->counter;
    if (countdown != 0) {
        work->counter = (countdown - 1);
        flag_work     = SELF(Actor);
        if (flag_work->counter & 0x1) {
            flag_work->header.flags = (flag_work->header.flags & ~ACTOR_FLAG_HIDDEN);
            return;
        }
        flag_work->header.flags = (flag_work->header.flags | ACTOR_FLAG_HIDDEN);
        return;
    }
    work->header.flags       = (work->header.flags & ~ACTOR_FLAG_HIDDEN);
    SELF(Actor)->header.mode = 1;
    SELF(Actor)->header.step = 0;
    SELF(Actor)->vars[0]     = PARTY_FLOOR_DAMAGE_STEP_START;
}

/* func_801B9598 */
MATCH s32 Party_GetWalkType(void) {
    s32 result;

    if (SELF(Actor)->voice_flags.scene_flag == 0) {
        result = Party_GetWalkTypeSingle();
    } else {
        result = Party_GetWalkTypeWide();
    }
    return result & BYTE_MASK;
}

#define STEP_TILE_X(n) (Port_ShlI32((s16)COORD_INT(SELF(Actor)->pos.x) + (n), 0x10) >> 1)
#define PAD_FLAG       g_ScratchPad.cells.bytes[0]
#define PAD_A          g_ScratchPad.cells.bytes[8]
#define PAD_B          g_ScratchPad.cells.bytes[9]
#define PAD_C          g_ScratchPad.cells.bytes[10]
#define WDIR           SELF(Actor)->direction

/* func_801B95E0 */
MATCH static s32 Party_GetWalkTypeSingle(void) {
    s16 x;
    s16 y;
    s16 y_arg;
    u8  dir;
    s16 height;
    /* FAKE: retail's frame leaves sp+16..47 unused, between the argument area and the saved registers. */
    FAKE_STACK_PADS(s32, 8);

    if (g_Game.flags & 0x400) {
        return 1;
    }
    dir = WDIR;
    if (COORD_FRAC(SELF(Actor)->pos.x) != 0 && COORD_FRAC(SELF(Actor)->pos.y) != 0) {
        return 1;
    }
    x     = COORD_INT(SELF(Actor)->pos.x) + (s8)g_FacingCellSteps[WDIR].x;
    y_arg = y = COORD_INT(SELF(Actor)->pos.y) + (s8)g_FacingCellSteps[WDIR].y;
    Area_CheckWalkCells(x, y_arg);

    if (!(WDIR & AREA_LOAD_FLAG_WORLD_MAP)) {
        if (COORD_FRAC(SELF(Actor)->pos.x) == 0) {
            if (COORD_FRAC(SELF(Actor)->pos.y) == 0) {
                g_ScratchPad.cells.bytes[8] = Party_EvalWalkCells3(1, 2, 3);
                g_ScratchPad.cells.bytes[9] = Party_EvalWalkCells3(2, 0, 0);
                PAD_C                       = Party_EvalWalkCells3(3, 0, 0);
                if (g_ScratchPad.cells.bytes[8] == AREA_CELL_LADDER) {
                    return 6;
                }
                {
                    if (g_ScratchPad.cells.bytes[8] == AREA_CELL_SOLID ||
                        g_ScratchPad.cells.bytes[8] == AREA_CELL_SPLIT_LAYER) {
                        if ((g_ScratchPad.cells.words[2] & 0xFFFF00) == 0x101000) {
                            return 0;
                        }
                        if (g_ScratchPad.cells.bytes[9] == AREA_CELL_SOLID) {
                            Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
                        } else if (PAD_C == AREA_CELL_SOLID) {
                            Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
                        } else {
                            SELF(Actor)->direction = (WDIR + 1) & 7;
                        }
                    }
                    if (!(g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP)) {
                        if ((PAD_B & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT && (WDIR == 1 || WDIR == 5)) {
                            return Party_MapSpecialCellAction(9) & BYTE_MASK;
                        }
                        if ((PAD_C & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT && (WDIR == 3 || WDIR == 7)) {
                            return Party_MapSpecialCellAction(0xA) & BYTE_MASK;
                        }
                        if ((PAD_B & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
                            WDIR = dir;
                            Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
                            return Party_MapSpecialCellAction(9) & BYTE_MASK;
                        }
                        if ((PAD_C & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
                            WDIR = dir;
                            Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
                            return Party_MapSpecialCellAction(0xA) & BYTE_MASK;
                        }
                    }
                    if (!(WDIR & AREA_LOAD_FLAG_WORLD_MAP)) {
                        height = Area_HeightReadStep(STEP_TILE_X(x), Port_ShlI32(y, 0x10), FACING_RIGHT);
                        if (PAD_FLAG != 0 && height >= 0x41) {
                            Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
                            return 1;
                        }
                        if (!(WDIR & AREA_LOAD_FLAG_WORLD_MAP)) {
                            height = Area_HeightReadStep(Port_ShlI32(x, 0x10),
                                                         Port_ShlI32((s16)COORD_INT(SELF(Actor)->pos.y) + y, 0x10) >> 1,
                                                         FACING_UP);
                            if (PAD_FLAG != 0 && height >= 0x41) {
                                Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
                                return 1;
                            }
                        }
                    }
                    return 3;
                }
            }
        } else if (COORD_FRAC(SELF(Actor)->pos.y) == 0) {
            PAD_A = Party_EvalWalkCells3(2, 4, 0);
            if (PAD_A == AREA_CELL_LEDGE) {
                Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
                return 7;
            }
            if (PAD_A == AREA_CELL_SOLID || PAD_A == AREA_CELL_SPLIT_LAYER) {
                Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
            }
            if ((PAD_A & AREA_CELL_TYPE_MASK) != AREA_CELL_EXIT) {
                return 3;
            }
            if (!(WDIR & AREA_LOAD_FLAG_WORLD_MAP)) {
                Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
            }
            return Party_MapSpecialCellAction(8) & BYTE_MASK;
        }
        PAD_A = Party_EvalWalkCells3(3, 5, 0);
        if (PAD_A == AREA_CELL_LEDGE) {
            Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
            return 7;
        }
        if (PAD_A == AREA_CELL_LADDER) {
            return 6;
        }
        if (PAD_A == AREA_CELL_SOLID || PAD_A == AREA_CELL_SPLIT_LAYER) {
            Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
        }
        if ((PAD_A & AREA_CELL_TYPE_MASK) != AREA_CELL_EXIT) {
            return 3;
        }
        if (!(WDIR & AREA_LOAD_FLAG_WORLD_MAP)) {
            Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
        }
        return Party_MapSpecialCellAction(8) & BYTE_MASK;
    }

    if (COORD_FRAC(SELF(Actor)->pos.x) == 0) {
        if (COORD_FRAC(SELF(Actor)->pos.y) == 0) {
            PAD_A = Party_EvalWalkCells3(1, 0, 0);
            if (PAD_A == AREA_CELL_LADDER) {
                return 6;
            }
            if (PAD_A == AREA_CELL_SOLID) {
                return 0;
            }
            if ((PAD_A & AREA_CELL_TYPE_MASK) != AREA_CELL_EXIT) {
                return 3;
            }
            return Party_MapSpecialCellAction(8) & BYTE_MASK;
        }
    } else if (COORD_FRAC(SELF(Actor)->pos.y) == 0) {
        if (SELF(Actor)->direction & 2) {
            return 3;
        }
        PAD_A = Party_EvalWalkCells3(2, 4, 0);
        if (PAD_A == AREA_CELL_LADDER) {
            return 6;
        }
        if (PAD_A == AREA_CELL_LEDGE) {
            return 7;
        }
        if (PAD_A == AREA_CELL_SPLIT_LAYER) {
            return 0;
        }
        if (PAD_A == AREA_CELL_SOLID) {
            if (Actor_SnapFacingByCells(2, 4, 3, GAME_NONE) & BYTE_MASK) {
                return 0;
            }
            if (Actor_SnapFacingByCells(2, 4, 3, AREA_CELL_LEDGE) & BYTE_MASK) {
                return 0;
            }
            if (Actor_SnapFacingByCells(2, 4, 7, AREA_CELL_EXIT) & BYTE_MASK) {
                return 0;
            }
            if (Actor_SnapFacingByCells(2, 4, 7, 0xA1) & BYTE_MASK) {
                return 0;
            }
            if (Actor_SnapFacingByCells(2, 4, 7, 0xA2) & BYTE_MASK) {
                return 0;
            }
            return (Actor_SnapFacingByCells(2, 4, 7, 0xA3) & BYTE_MASK) == 0;
        }
        if ((PAD_A & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
            return Party_MapSpecialCellAction(8) & BYTE_MASK;
        }
        height = Area_HeightReadStep(Port_ShlI32((s16)COORD_INT(SELF(Actor)->pos.x) * 2 + 1, 0x10) >> 1,
                                     Port_ShlI32(y_arg, 0x10), FACING_UP);
        if (PAD_FLAG != 0 && height >= 0x41) {
            WDIR = 7;
            return 1;
        }
        return 3;
    }
    if (!(WDIR & 2)) {
        return 3;
    }
    PAD_A = Party_EvalWalkCells3(3, 5, 0);
    if (PAD_A == AREA_CELL_LADDER) {
        return 6;
    }
    if (PAD_A == AREA_CELL_LEDGE) {
        return 7;
    }
    if (PAD_A == AREA_CELL_SPLIT_LAYER) {
        return 0;
    }
    if (PAD_A == AREA_CELL_SOLID) {
        if (Actor_SnapFacingByCells(3, 5, 5, GAME_NONE) & BYTE_MASK) {
            return 0;
        }
        if (Actor_SnapFacingByCells(3, 5, 5, AREA_CELL_LEDGE) & BYTE_MASK) {
            return 0;
        }
        if (Actor_SnapFacingByCells(3, 5, 1, AREA_CELL_EXIT) & BYTE_MASK) {
            return 0;
        }
        if (Actor_SnapFacingByCells(3, 5, 1, 0xA1) & BYTE_MASK) {
            return 0;
        }
        if (Actor_SnapFacingByCells(3, 5, 1, 0xA2) & BYTE_MASK) {
            return 0;
        }
        return -((Actor_SnapFacingByCells(3, 5, 1, 0xA3) & BYTE_MASK) == 0) & 3;
    }
    if ((PAD_A & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
        return Party_MapSpecialCellAction(8) & BYTE_MASK;
    }
    height = Area_HeightReadStep(Port_ShlI32(x, 0x10),
                                 Port_ShlI32((s16)COORD_INT(SELF(Actor)->pos.y) * 2 + 1, 0x10) >> 1, FACING_UP);
    if (PAD_FLAG != 0 && height >= 0x41) {
        WDIR = 1;
        return 1;
    }
    return 3;
}

/* func_801B9F08 */
MATCH static u8 Party_EvalWalkCells3(u8 cell0, u8 cell1, s8 cell2) {
    u8  cells[PARTY_WALK_CELL_3_COUNT];
    s32 count;
    u8* pos;
    u8* end;
    s32 index;
    s32 inner;

    cells[0] = cell0;
    cells[1] = cell1;
    cells[2] = cell2;

    count = 0;
    pos   = cells;
    end   = cells + 3;
    do {
        if (*pos == 0) {
            goto done;
        }
        pos++;
        count++;
    } while ((sptr)pos < (sptr)end);
done:

    for (index = 0; index < (count & BYTE_MASK); index++) {
        cells[index] = g_ScratchPad.cells.bytes[cells[index]];
    }

    if ((count & BYTE_MASK) == 2 && cells[0] == AREA_CELL_LEDGE && cells[1] == cells[0]) {
        return AREA_CELL_LEDGE;
    }

    for (index = 0; index < (count & BYTE_MASK); index++) {
        if (cells[index] == AREA_CELL_LEDGE) {
            cells[index] = GAME_NONE;
        }
    }

    for (index = 0; index < (count & BYTE_MASK); index++) {
        if (cells[index] == GAME_NONE) {
            return AREA_CELL_SOLID;
        }
    }

    for (index = 0; index < (count & BYTE_MASK); index++) {
        if (cells[index] != AREA_CELL_LADDER) {
            break;
        }
    }
    if (index == (count & BYTE_MASK)) {
        return AREA_CELL_LADDER;
    }

    if ((count & 1) != 0) {
        for (index = 0; index < (count & BYTE_MASK); index++) {
            if ((SELF(Actor)->direction & 1) == 0 && cells[index] == 0xA2) {
                return AREA_CELL_SOLID;
            }
            if (cells[index] == 0xA3 || cells[index] == AREA_CELL_EXIT) {
                return AREA_CELL_SOLID;
            }
        }
        if ((count & BYTE_MASK) == 1 && (cells[0] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
            return cells[0];
        }
    } else if ((cells[0] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT ||
               (cells[1] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
        if ((cells[0] & BYTE_MASK) == 0xA2 && cells[1] == cells[0]) {
            if ((SELF(Actor)->direction & 1) == 0) {
                return AREA_CELL_SOLID;
            }
            return 0xA2;
        }
        if (cells[0] == 0xA3 && cells[1] == cells[0]) {
            return 0xA3;
        }
        if ((cells[0] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT && (cells[1] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
            return 0xA1;
        }
        return AREA_CELL_SOLID;
    }

    if ((count & BYTE_MASK) >= 2U) {
        for (index = 0; index < (count & BYTE_MASK) - 1; index++) {
            if ((cells[index] & AREA_CELL_TYPE_MASK) == AREA_CELL_SPLIT_LAYER) {
                for (inner = 0; inner < (count & BYTE_MASK); inner++) {
                    if ((cells[inner] & AREA_CELL_TYPE_MASK) == AREA_CELL_SPLIT_LAYER && cells[index] != cells[inner]) {
                        return AREA_CELL_SPLIT_LAYER;
                    }
                }
                index = (count & BYTE_MASK);
            }
        }
    }
    return 0;
}

/* func_801BA278 */
MATCH static s32 Party_EvalWalkCells5(u8 cell0, u8 cell1, u8 cell2, u8 cell3, u8 cell4) {
    u8  cells[PARTY_WALK_CELL_5_COUNT];
    s32 count;
    u8* pos;
    u8* end;
    s32 index;
    s32 inner;

    cells[0] = cell0;
    cells[1] = cell1;
    cells[2] = cell2;
    cells[3] = cell3;
    cells[4] = cell4;

    count = 0;
    pos   = cells;
    end   = cells + 5;
    do {
        if (*pos == 0) {
            goto done;
        }
        pos++;
        count++;
    } while ((sptr)pos < (sptr)end);
done:

    for (index = 0; index < (count & BYTE_MASK); index++) {
        cells[index] = g_ScratchPad.cells.bytes[cells[index]];
    }

    if ((count & BYTE_MASK) == 2 && cells[0] == AREA_CELL_LEDGE && cells[1] == cells[0]) {
        return AREA_CELL_LEDGE;
    }

    for (index = 0; index < (count & BYTE_MASK); index++) {
        if (cells[index] == AREA_CELL_LEDGE) {
            cells[index] = GAME_NONE;
        }
    }

    for (index = 0; index < (count & BYTE_MASK); index++) {
        if (cells[index] == GAME_NONE) {
            return AREA_CELL_SOLID;
        }
    }

    for (index = 0; index < (count & BYTE_MASK); index++) {
        if (cells[index] != AREA_CELL_LADDER) {
            break;
        }
    }
    if (index == (count & BYTE_MASK)) {
        return AREA_CELL_LADDER;
    }

    if ((count & BYTE_MASK) == 2) {
        if (cells[0] == AREA_CELL_EXIT) {
            return AREA_CELL_SOLID;
        }
        if (cells[1] == AREA_CELL_EXIT) {
            return AREA_CELL_SOLID;
        }
        if (cells[0] == 0xA2 || cells[1] == 0xA2) {
            if ((SELF(Actor)->direction & 0x1) == 0) {
                return AREA_CELL_SOLID;
            }
        }
        if (cells[0] == 0xA3) {
            if (cells[1] == cells[0]) {
                return 0xA3;
            }
            return AREA_CELL_SOLID;
        }
        if ((cells[0] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT || (cells[1] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
            if (cells[0] == cells[1]) {
                return cells[0];
            }
            return AREA_CELL_SOLID;
        }
    } else if ((count & BYTE_MASK) == 3) {
        if (cells[0] == 0xA3 || cells[1] == 0xA3 || cells[2] == 0xA3) {
            return AREA_CELL_SOLID;
        }
        if (cells[0] == 0xA2 || cells[1] == 0xA2 || cells[2] == 0xA2) {
            if ((SELF(Actor)->direction & 0x1) == 0) {
                return AREA_CELL_SOLID;
            }
        }
        if ((cells[0] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT || (cells[1] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT ||
            (cells[2] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
            if (cells[0] == AREA_CELL_EXIT) {
                cells[0] = 0xA1;
            }
            if (cells[2] == AREA_CELL_EXIT) {
                cells[2] = 0xA1;
            }
            if (cells[0] == cells[1] && cells[0] == cells[2]) {
                return cells[0];
            }
            return AREA_CELL_SOLID;
        }
    } else {
        for (index = 0; index < (count & BYTE_MASK); index++) {
            if ((cells[index] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
                return AREA_CELL_SOLID;
            }
        }
    }

    for (index = 0; index < (count & BYTE_MASK); index++) {
        if ((cells[index] & AREA_CELL_TYPE_MASK) == AREA_CELL_SPLIT_LAYER) {
            inner = index + 1;
            if (inner >= (count & BYTE_MASK)) {
                return 0;
            }
            for (; inner < (count & BYTE_MASK); inner++) {
                if ((cells[inner] & AREA_CELL_TYPE_MASK) == AREA_CELL_SPLIT_LAYER && cells[index] != cells[inner]) {
                    return AREA_CELL_SPLIT_LAYER;
                }
            }
            return 0;
        }
    }
    return 0;
}

/* func_801BA678 */
MATCH static s32 Party_GetWalkTypeWide(void) {
    s32 cell_x;
    s32 cell_y;
    s32 near_x;
    s32 near_y;
    s32 ahead_x;
    s32 ahead_y;
    s32 dx;
    s32 dy;
    u8  facing;
    u8  dir;
    u8  cell;
    u8  cell_type;
    s16 probe;

    if (g_GameFlags & 0x400) {
        return 1;
    }
    facing = SELF(Actor)->direction;
    if (COORD_FRAC(SELF(Actor)->pos.x) == 0 && COORD_FRAC(SELF(Actor)->pos.y) == 0) {
        return 1;
    }
    switch (g_FacingCellSteps[SELF(Actor)->direction].x) {
        case 1:
            dx = 2;
            break;
        default:
            dx = g_FacingCellSteps[SELF(Actor)->direction].x;
            break;
    }
    switch (g_FacingCellSteps[SELF(Actor)->direction].y) {
        case 1:
            dy = 2;
            break;
        default:
            dy = g_FacingCellSteps[SELF(Actor)->direction].y;
            break;
    }
    ahead_x = (u16)COORD_INT(SELF(Actor)->pos.x) + dx;
    ahead_y = (u16)COORD_INT(SELF(Actor)->pos.y) + dy;
    cell_x  = COORD_INT(SELF(Actor)->pos.x);
    if (g_FacingCellSteps[SELF(Actor)->direction].x != 1) {
        near_x = cell_x;
    } else {
        near_x = cell_x + 1;
    }
    cell_y = COORD_INT(SELF(Actor)->pos.y);
    if (g_FacingCellSteps[SELF(Actor)->direction].y != 1) {
        near_y = cell_y;
    } else {
        near_y = cell_y + 1;
    }
    Area_FillWideWalkCells(ahead_x, ahead_y, near_x, near_y);

    dir = SELF(Actor)->direction;
    if (!(dir & 1)) {
        if (COORD_FRAC(SELF(Actor)->pos.x) != 0) {
            if (COORD_FRAC(SELF(Actor)->pos.y) != 0) {
                g_ScratchPad.cells.bytes[8]  = Party_EvalWalkCells5(1, 2, 3, 4, 5);
                g_ScratchPad.cells.bytes[9]  = Party_EvalWalkCells5(4, 5, 0, 0, 0);
                cell                         = Party_EvalWalkCells5(2, 3, 0, 0, 0);
                g_ScratchPad.cells.bytes[10] = cell;
                if (g_ScratchPad.cells.bytes[8] == AREA_CELL_LADDER) {
                    return 6;
                }
                if (g_ScratchPad.cells.bytes[9] == AREA_CELL_LEDGE) {
                    Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
                    return 7;
                }
                if (cell == AREA_CELL_LEDGE) {
                    Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
                    return 7;
                }
                if (Party_ResolveBlockedFacing() & BYTE_MASK) {
                    return 0;
                }
                if ((g_ScratchPad.cells.bytes[9] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT &&
                    (SELF(Actor)->direction == FACING_UP || SELF(Actor)->direction == FACING_DOWN)) {
                    return (u8)Party_MapSpecialCellAction(9);
                }
                if ((g_ScratchPad.cells.bytes[10] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT &&
                    (SELF(Actor)->direction == FACING_RIGHT || SELF(Actor)->direction == FACING_LEFT)) {
                    return (u8)Party_MapSpecialCellAction(10);
                }
                if ((g_ScratchPad.cells.bytes[9] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
                    SELF(Actor)->direction = facing;
                    Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
                    return (u8)Party_MapSpecialCellAction(9);
                }
                if ((g_ScratchPad.cells.bytes[10] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
                    SELF(Actor)->direction = facing;
                    Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
                    return (u8)Party_MapSpecialCellAction(10);
                }
                Area_WalkTurnFromHighStep(ahead_x, ahead_y);
                return 3;
            }
            cell = g_ScratchPad.cells.bytes[8] = Party_EvalWalkCells5(3, 2, 6, 0, 0);
            if (cell == AREA_CELL_LADDER) {
                return 6;
            }
            if (cell == AREA_CELL_SOLID || cell == AREA_CELL_SPLIT_LAYER) {
                Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
            }
            if ((g_ScratchPad.cells.bytes[8] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
                if (!(SELF(Actor)->direction & 1)) {
                    Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
                }
                return (u8)Party_MapSpecialCellAction(8);
            }
            if (SELF(Actor)->direction & 1) {
                return 3;
            }
            probe = ahead_x;
            if (Area_IsStepTooHigh(probe, probe, COORD_INT(SELF(Actor)->pos.y), COORD_INT(SELF(Actor)->pos.y) + 1, 1) &
                BYTE_MASK) {
                Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
            }
            if (SELF(Actor)->direction & 1) {
                return 3;
            }
            if (Area_IsStepTooHigh(probe, probe, COORD_INT(SELF(Actor)->pos.y), COORD_INT(SELF(Actor)->pos.y) - 1, 1) &
                BYTE_MASK) {
                Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
            }
            return 3;
        }
        cell = g_ScratchPad.cells.bytes[8] = Party_EvalWalkCells5(5, 4, 7, 0, 0);
        if (cell == AREA_CELL_LADDER) {
            return 6;
        }
        if (cell == AREA_CELL_SOLID || cell == AREA_CELL_SPLIT_LAYER) {
            Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
        }
        if ((g_ScratchPad.cells.bytes[8] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
            if (!(SELF(Actor)->direction & 1)) {
                Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
            }
            return (u8)Party_MapSpecialCellAction(8);
        }
        if (SELF(Actor)->direction & 1) {
            return 3;
        }
        probe = ahead_y;
        if (Area_IsStepTooHigh(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.x) + 1, probe, probe, 3) &
            BYTE_MASK) {
            Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
        }
        if (SELF(Actor)->direction & 1) {
            return 3;
        }
        if (Area_IsStepTooHigh(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.x) - 1, probe, probe, 3) &
            BYTE_MASK) {
            Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
        }
        return 3;
    }

    if (COORD_FRAC(SELF(Actor)->pos.x) != 0) {
        if (COORD_FRAC(SELF(Actor)->pos.y) != 0) {
            if (dir & 2) {
                g_ScratchPad.cells.bytes[8] = Party_EvalWalkCells5(2, 3, 0, 0, 0);
            } else {
                g_ScratchPad.cells.bytes[8] = Party_EvalWalkCells5(4, 5, 0, 0, 0);
            }
            cell_type = g_ScratchPad.cells.bytes[8];
            if (cell_type == AREA_CELL_LADDER) {
                return 6;
            }
            if (cell_type == AREA_CELL_LEDGE) {
                return 7;
            }
            if (cell_type == AREA_CELL_SOLID || cell_type == AREA_CELL_SPLIT_LAYER) {
                return 0;
            }
            if ((cell_type & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
                return (u8)Party_MapSpecialCellAction(8);
            }
            if (SELF(Actor)->direction & 2) {
                probe = ahead_x;
                if (Area_IsStepTooHigh(probe, probe, COORD_INT(SELF(Actor)->pos.y), COORD_INT(SELF(Actor)->pos.y) + 1,
                                       1) &
                    BYTE_MASK) {
                    return 0;
                }
            } else {
                probe = ahead_y;
                if (Area_IsStepTooHigh(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.x) + 1, probe, probe,
                                       3) &
                    BYTE_MASK) {
                    return 0;
                }
            }
        } else if (dir & 2) {
            g_ScratchPad.cells.bytes[8]  = Party_EvalWalkCells5(3, 2, 6, 0, 0);
            g_ScratchPad.cells.bytes[9]  = Party_EvalWalkCells3(3, 0, 0);
            g_ScratchPad.cells.bytes[10] = Party_EvalWalkCells3(6, 0, 0);
            g_ScratchPad.cells.bytes[11] = Party_EvalWalkCells3(2, 0, 0);
            cell                         = g_ScratchPad.cells.bytes[8];
            if (cell == AREA_CELL_LADDER) {
                return 6;
            }
            if (cell == AREA_CELL_LEDGE) {
                return 7;
            }
            if (cell == AREA_CELL_SPLIT_LAYER || cell == AREA_CELL_SOLID) {
                if (cell == AREA_CELL_SPLIT_LAYER &&
                    (g_ScratchPad.cells.bytes[2] & AREA_CELL_TYPE_MASK) == AREA_CELL_SPLIT_LAYER) {
                    return 0;
                }
                if (g_ScratchPad.cells.bytes[11] == AREA_CELL_SOLID) {
                    return 0;
                }
                if (Actor_SnapFacingByCells(9, 10, 1, AREA_CELL_SOLID) & BYTE_MASK) {
                    return 0;
                }
                if (g_ScratchPad.cells.bytes[11] == 0xA2) {
                    if (Actor_SnapFacingByCells(9, 10, 5, 0xA2) & BYTE_MASK) {
                        return 0;
                    }
                } else if (Actor_SnapFacingByCells(9, 10, 1, 0xA2) & BYTE_MASK) {
                    return 0;
                }
            }
            if ((g_ScratchPad.cells.bytes[8] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
                return (u8)Party_MapSpecialCellAction(8);
            }
            probe = ahead_x;
            if (Area_IsStepTooHigh(probe, probe, COORD_INT(SELF(Actor)->pos.y), COORD_INT(SELF(Actor)->pos.y) + 1, 1) &
                BYTE_MASK) {
                SELF(Actor)->direction = FACING_UP;
                return 1;
            }
            if (Area_IsStepTooHigh(probe, probe, COORD_INT(SELF(Actor)->pos.y), COORD_INT(SELF(Actor)->pos.y) - 1, 1) &
                BYTE_MASK) {
                SELF(Actor)->direction = FACING_DOWN;
                return 1;
            }
        }
    } else if (!(dir & 2)) {
        g_ScratchPad.cells.bytes[8]  = Party_EvalWalkCells5(5, 4, 7, 0, 0);
        g_ScratchPad.cells.bytes[9]  = Party_EvalWalkCells3(5, 0, 0);
        g_ScratchPad.cells.bytes[10] = Party_EvalWalkCells3(7, 0, 0);
        g_ScratchPad.cells.bytes[11] = Party_EvalWalkCells3(4, 0, 0);
        cell                         = g_ScratchPad.cells.bytes[8];
        if (cell == AREA_CELL_LADDER) {
            return 6;
        }
        if (cell == AREA_CELL_LEDGE) {
            return 7;
        }
        if (cell == AREA_CELL_SPLIT_LAYER || cell == AREA_CELL_SOLID) {
            if (cell == AREA_CELL_SPLIT_LAYER &&
                (g_ScratchPad.cells.bytes[4] & AREA_CELL_TYPE_MASK) == AREA_CELL_SPLIT_LAYER) {
                return 0;
            }
            if (g_ScratchPad.cells.bytes[11] == AREA_CELL_SOLID) {
                return 0;
            }
            if (Actor_SnapFacingByCells(9, 10, 7, AREA_CELL_SOLID) & BYTE_MASK) {
                return 0;
            }
            if (g_ScratchPad.cells.bytes[11] == 0xA2) {
                if (Actor_SnapFacingByCells(9, 10, 3, 0xA2) & BYTE_MASK) {
                    return 0;
                }
            } else if (Actor_SnapFacingByCells(9, 10, 7, 0xA2) & BYTE_MASK) {
                return 0;
            }
        }
        if ((g_ScratchPad.cells.bytes[8] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
            return (u8)Party_MapSpecialCellAction(8);
        }
        probe = ahead_y;
        if (Area_IsStepTooHigh(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.x) + 1, probe, probe, 3) &
            BYTE_MASK) {
            SELF(Actor)->direction = FACING_LEFT;
            return 1;
        }
        if (Area_IsStepTooHigh(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.x) - 1, probe, probe, 3) &
            BYTE_MASK) {
            SELF(Actor)->direction = FACING_RIGHT;
            return 1;
        }
    }
    return 3;
}

/* The retail code never reads $a0; the caller's argument is a leftover register value kept in the prototype. */
/* func_801BB1B8 */
MATCH static bool Party_ResolveBlockedFacing(void) {
    u8 mode;

    mode = g_ScratchPad.cells.bytes[8];
    if (mode == AREA_CELL_SOLID || mode == AREA_CELL_SPLIT_LAYER) {
        if ((g_ScratchPad.cells.bytes[9] == AREA_CELL_SOLID || g_ScratchPad.cells.bytes[9] == AREA_CELL_SPLIT_LAYER) &&
            (g_ScratchPad.cells.bytes[10] == AREA_CELL_SOLID ||
             g_ScratchPad.cells.bytes[10] == AREA_CELL_SPLIT_LAYER)) {
            return 1;
        }
        if (g_ScratchPad.cells.bytes[9] == AREA_CELL_SOLID || g_ScratchPad.cells.bytes[9] == AREA_CELL_SPLIT_LAYER) {
            Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
            return 0;
        }
        if (g_ScratchPad.cells.bytes[10] == AREA_CELL_SOLID || g_ScratchPad.cells.bytes[10] == AREA_CELL_SPLIT_LAYER) {
            Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
            return 0;
        }
        SELF(Actor)->direction = (SELF(Actor)->direction + 1) & 0x7;
    }
    return 0;
}

/* func_801BB2B8 */
MATCH s32 Party_ClassifyStepCell(s32 x0, s32 y0, s32 x1, s32 y1) {
    s32    hx0;
    s32    hy0;
    Coord  to_x;
    Coord  to_y;
    s32    code1;
    s32    code2;
    s32    key;
    s32    bit;
    Actor* actor;
    FAKE_REG(s32, mask, "v0"); /* FAKE: keeps the high-half mask in v0. */

    hx0 = TO_COORD((u32)x0);
    hy0 = TO_COORD((u32)y0);
    /* The retail pack preserves each old fraction until the high-half mask clears it. */
#ifdef AVOID_UB
    COORD_FRAC(to_x) = 0;
    COORD_FRAC(to_y) = 0;
#endif
    COORD_INT(to_x) = 0;
    to_x.fixed |= TO_COORD((u32)x1);
    COORD_INT(to_y) = 0;
    to_y.fixed |= TO_COORD((u32)y1);
    mask  = -COORD_ONE;
    actor = (Actor*)g_ScratchPad.self;
    to_x.fixed &= mask;
    to_y.fixed &= mask;

    if ((COORD_FRAC(actor->pos.x) == 0 && actor->voice_flags.scene_flag == 0) ||
        (COORD_FRAC(actor->pos.x) != 0 && actor->voice_flags.scene_flag != 0)) {
        hx0 = (hx0 + to_x.fixed) / 2;
    }
    if ((COORD_FRAC(SELF(Actor)->pos.y) == 0 && SELF(Actor)->voice_flags.scene_flag == 0) ||
        (COORD_FRAC(SELF(Actor)->pos.y) != 0 && SELF(Actor)->voice_flags.scene_flag != 0)) {
        hy0 = (hy0 + to_y.fixed) / 2;
    }

    code1 = AREA_CELL_CODE_S16(x0, y0);
    code2 = AREA_CELL_CODE_S16(x1, y1);
    key   = code1 & AREA_CELL_TYPE_MASK;
    /* FAKE: weight the X and Y coordinates above the cell codes in the saved-register allocation. */
    do {
        FAKE_USE(hx0);
        FAKE_USE(hx0);
        FAKE_USE(hx0);
    } while (0);
    FAKE_USE(hy0);

    switch (key) {
        case AREA_CELL_HAZARD:
            if (SELF(Actor)->vars[2] != 0)
                return GAME_NONE;
        case AREA_CELL_OPEN:
        case AREA_CELL_WALKABLE_60:
        case 0x90:
        case AREA_CELL_LADDER:
        case AREA_CELL_THRESHOLD:
        case 0xD0:
        case 0xE0:
            if ((u8)Party_IsLedgeFacingMatch(code2 & BYTE_MASK))
                return AREA_CELL_LADDER;
            if ((u8)Party_IsStepTooHighRead(hx0, hy0))
                return GAME_NONE;
            return code1 & BYTE_MASK;
        case AREA_CELL_SOLID:
            if ((code1 & BYTE_MASK) == 0x11) {
                if (g_Self == (void*)&g_Game.indicator)
                    bit = g_Game.indicator.param.value & 1;
                else
                    bit = g_GameState->status.field.flags.unsigned_value & 1;
                if (bit != 0)
                    return 0;
            }
        case AREA_CELL_COUNTER:
        case AREA_CELL_BLOCKED_40:
        case AREA_CELL_EXAMINE:
            if ((code1 & BYTE_MASK) == 0x52 && (u8)Party_IsStepTooHighRead(hx0, hy0) == 0)
                return 0;
            return GAME_NONE;
        case AREA_CELL_LEDGE:
            if ((code2 & BYTE_MASK) == key && (u8)Party_IsStepTooHighRead(hx0, hy0))
                return AREA_CELL_LEDGE;
            break;
        case AREA_CELL_SPLIT_LAYER:
            if ((u8)Party_IsStepTooHighRead(hx0, hy0))
                return GAME_NONE;
            if ((code2 & AREA_CELL_TYPE_MASK) != key)
                return code1 & 0xF1;
            if ((code1 & 0xF1) != (code2 & 0xF1))
                return GAME_NONE;
            return code1 & 0xF1;
        case AREA_CELL_PROP:
            return GAME_NONE;
        default:
            return code1 & BYTE_MASK;
        case AREA_CELL_EXIT:
            if ((code2 & BYTE_MASK) == AREA_CELL_THRESHOLD) {
                if (g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP) {
                    if ((code1 & BYTE_MASK) == key || (code1 & BYTE_MASK) == 0xAE)
                        return 0;
                }
                if ((code1 & BYTE_MASK) == 0xAF)
                    return 0xA1;
                if (SELF(Actor)->vars[2] == 0)
                    return code1 & BYTE_MASK;
                return GAME_NONE;
            }
            if ((code1 & BYTE_MASK) == 0xA2)
                return GAME_NONE;
            if ((code1 & BYTE_MASK) == 0xA3) {
                /* FAKE: keeps this branch pointed at the shared 0xFF return. */
                FAKE_ORDER_FENCE();
                return GAME_NONE;
            }
            break;
    }
    return (u8)Party_IsStepTooHighRead(hx0, hy0) ? GAME_NONE : 0;
}

/* func_801BB6F0 */
MATCH static bool Party_IsLedgeFacingMatch(s32 command) {
    u32 facing_code;
    u8  route;

    if ((command & AREA_CELL_TYPE_MASK) == AREA_CELL_LADDER) {
        facing_code = command & 0xF;
        if (facing_code < 6U) {
            route = SELF(Actor)->direction;
            if (facing_code == route) {
                return 1;
            }
        } else if (facing_code == 8) {
            route = SELF(Actor)->direction;
            if ((route == FACING_RIGHT) || (route == FACING_DOWN)) {
                return 1;
            }
        }
    }
    return 0;
}

/* func_801BB760 */
MATCH static s32 Party_IsStepTooHighRead(s32 x, s32 y) {
    s32 step_height;

    step_height = Area_HeightReadStep(x, y, SELF(Actor)->direction);
    if (g_ScratchPad.cells.bytes[0] != 0 && Port_ShlI32(step_height, 0x10) > 0x400000) {
        return 1;
    }
    return 0;
}

/* func_801BB7B0 */
MATCH static s32 Party_MapSpecialCellAction(s32 selector) {
    s32 cell_code;

    cell_code = g_ScratchPad.cells.bytes[selector & BYTE_MASK] & 0xF;
    switch (cell_code) {
        case 0x0F:
            return 2;
        case 2:
            return 5;
        case 1:
            return 2;
        case 3:
            return 4;
        default:
            return 4;
    }
}

/* func_801BB81C */
MATCH static s32 Party_CellsSplitLayerMismatch(s32 first_slot, s32 second_slot) {
    u8  value_a;
    u8  value_b;
    s32 class_a;

    value_a = g_ScratchPad.cells.bytes[first_slot & BYTE_MASK];
    class_a = value_a & AREA_CELL_TYPE_MASK;
    if (class_a == AREA_CELL_SPLIT_LAYER) {
        value_b = g_ScratchPad.cells.bytes[second_slot & BYTE_MASK];
        if ((value_b & 0xF0) == class_a && value_a != value_b) {
            return 1;
        }
    }
    return 0;
}
