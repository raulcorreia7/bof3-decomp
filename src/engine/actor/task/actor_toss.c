#include "engine/game/00/game_00.h"
#include "hooks/mods.h"

/* The toss task of an actor: run, start, launch and fall, and the linked offset run. */

/* func_8019ADA4 */
/* Runs the toss mode of the current type 0x32 actor. */
/* func_8019ADA4 */
MATCH void Actor_TossRun(void) {
    SYS_DISPATCH_BYTE(g_ActorTossModeHandlers, SELF(Actor)->header.mode);
}

/* func_8019ADE8 */
/* Puts the actor on the position of its source actor, faces it like the leader, starts its route move and launches it. */
/* func_8019ADE8 */
MATCH void Actor_TossStart(void) {
    Actor*      actor;
    Actor*      work2;
    s32         z;
    ScriptState request;

    SELF(Actor)->direction = g_Game.members[0].facing & 0x7;
    Area_SceneSelectRecord(0x18);
    SELF(Actor)->scale_flag   = 0;
    SELF(Actor)->active_flags = 0;
    SELF(Actor)->mirror       = 0;
    Script_Select(8);
    actor                 = SELF(Actor);
    actor->pos.x.fixed    = g_Actors[actor->vars[3]].pos.x.fixed;
    actor->pos.y.fixed    = g_Actors[actor->vars[3]].pos.y.fixed;
    z                     = g_Actors[actor->vars[3]].pos.z.fixed;
    actor->tint.rgb.flags = 0;
    work2                 = SELF(Actor);
    actor->pos.z.fixed    = z;
    work2->tint.rgb.b     = 0;
    work2->tint.rgb.g     = 0;
    work2->tint.rgb.r     = 0;
    request.move_mode     = 3;
    request.flags         = 0;
    Area_MoveActorRoute(&request, SELF(Actor)->direction);
    Actor_TossLaunch();
}

/* func_8019AF1C */
/* Loads the rise speed and gravity of its toss arc when on the ground, then moves by its speeds under gravity. */
/* func_8019AF1C */
MATCH void Actor_TossLaunch(void) {
    Actor* work;
    s16    dist;

    dist = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    work = SELF(Actor);
    if (dist >= COORD_INT(work->pos.z) || (work->header.flags & ACTOR_FLAG_OFFSCREEN) || work->header.mode == 0) {
        work->vel.z   = s_ActorTossArcs[work->header.step].vz;
        work->gravity = s_ActorTossArcs[work->header.step].gravity;
        work->header.mode++;
    }
    SELF(Actor)->pos.x.fixed += SELF(Actor)->vel.x;
    SELF(Actor)->pos.y.fixed += SELF(Actor)->vel.y;
    SELF(Actor)->pos.z.fixed += SELF(Actor)->vel.z;
    SELF(Actor)->vel.z -= SELF(Actor)->gravity;
    Script_AnimStepLoop();
    Area_SetDrawMode();
}

/* func_8019B024 */
/* Moves the actor up by its vertical speed under gravity until it is 0x80 above the ground or below it, with a sound. */
/* func_8019B024 */
MATCH void Actor_TossFall(void) {
    Actor* work;
    s16    dist;
    s16    counter;
    s32    diff;

    dist    = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    counter = COORD_INT(SELF(Actor)->pos.z);
    if ((counter >= dist + 0x80) || (counter < dist) || (SELF(Actor)->header.flags & ACTOR_FLAG_OFFSCREEN)) {
        work = SELF(Actor);
        work->header.mode++;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
    }
    SELF(Actor)->pos.z.fixed += SELF(Actor)->vel.z;
    diff               = SELF(Actor)->vel.z - SELF(Actor)->gravity;
    SELF(Actor)->vel.z = diff;
    Script_AnimStepLoop();
    Area_SetDrawMode();
}

/* func_8019B0EC */
/* Frees the current actor. */
/* func_8019B0EC */
MATCH void Actor_ClearSelf(void) {
    Actor_Clear();
}

/* func_8019B10C */
MATCH void Actor_AnimOnceUpdate(void) {
    SYS_DISPATCH_BYTE(g_ActorAnimOnceModeHandlers, SELF(Actor)->header.mode);
}

/* func_8019B150 */
MATCH void Actor_AnimOnceStart(void) {
    Actor* actor;
    s32    flag;

    flag = 1;
    Area_SceneSelectRecord(SELF(Actor)->script_section);

    SELF(Actor)->scale_flag = flag;

    SELF(Actor)->active_flags = 0;

    actor         = SELF(Actor);
    actor->mirror = (actor->vars[3] >> 7);

    Script_Select((SELF(Actor)->vars[3] & 0x7F));
    SELF(Actor)->header.mode = flag;
}

/* func_8019B1E8 */
MATCH void Actor_AnimOncePlay(void) {
    Actor* work;
    s32    count;
    u8     flag;

    if (Script_AnimStepOnce() & BYTE_MASK) {
        ACTOR_COUNT_DOWN(SELF(Actor), count, timer);
        if ((count & BYTE_MASK) == 0) {
            SELF(Actor)->header.mode = 2;
        }
    }
    work = SELF(Actor);
    flag = work->option_flags;
    if ((flag != 0) && (flag == LOBU(work->script_pc))) {
        work->header.mode = 2;
    }
    Area_AddGridActor();
}

/* Per-slot column views over the 0x98-byte work records: the trailing padding carries the record stride so each column keeps its own field base. */
/* Column bases: +0x2E, +0x30 and +0x29 of every work record. */

/* func_8019B284 */
MATCH void Actor_ApplyLinkedOffset(void) {
    Actor* work;
    u8     index;

    work  = SELF(Actor);
    index = work->param.value;
    if ((work->header.flags & ACTOR_FLAG_HIDDEN) == 0) {
        g_Actors[index].screen_x += work->screen_x;
        g_Actors[index].screen_y += work->screen_y;
        g_Actors[index].draw_layer = work->draw_layer;
    }
    if (!ACTOR_IN_USE(g_Actors[index])) {
        Actor_Clear();
    }
}

/* Merged from actor_rock.c */
/* The pushed rock task: run, wait, settle, hit and the blocked tests. */

static void Actor_RockSetTarget(s32 step_byte);

static void Actor_RockReleaseCamera(void);

static s32 Actor_RockIsPointBlocked(s32 x, s32 y);

static s32 Actor_RockIsBlockedAhead(void);

static bool Actor_RockHit(void);

static void Actor_RockClaimCell(void);

static u8 Actor_ProjectileTestHit(void);

typedef enum ActorRockBlockState {
    ACTOR_ROCK_BLOCK_NONE     = 0,
    ACTOR_ROCK_BLOCK_AHEAD    = 1,
    ACTOR_ROCK_BLOCK_AT_POINT = 2,
} ActorRockBlockState;

/* Runs the mode of the current type 0x17 rock actor. */
/* func_8019B364 */
MATCH void Actor_RockUpdate(void) {
    SYS_DISPATCH_BYTE(g_ActorRockModeHandlers, SELF(Actor)->header.mode);
}

/* func_8019B3A8 */
/* Starts a rock: blocks its cell, selects its sprite and clears its motion. */
/* func_8019B3A8 */
MATCH void Actor_RockStart(void) {
    Actor* work;

    Area_SceneSelectRecord(SELF(Actor)->param.scene_id);
    Actor_RockClaimCell();
    SELF(Actor)->draw_layer   = 6;
    SELF(Actor)->scale_flag   = 1;
    SELF(Actor)->active_flags = 0;
    SELF(Actor)->mirror       = 0;
    ACTOR_CLEAR_TINT();
    work                 = SELF(Actor);
    work->option_flags   = 0;
    work->vel.x          = 0;
    work->vel.y          = 0;
    work->vel.z          = 0;
    work->args[0]        = 0;
    work->args[1]        = 0;
    work->gravity        = 0;
    SELF(Actor)->counter = 0;
    Script_Select(0);
    SELF(Actor)->header.mode++;
}

/* func_8019B4A0 */
/* Waits for a kick; sets the roll velocity from its strength and facing, or ends the rock when the way ahead is blocked. */
/* func_8019B4A0 */
MATCH void Actor_RockWait(void) {
    u16* state;
    s32  vx;
    s32  vy;
    s32  span;

    /* Non-volatile view of the shared state word (see Game_LoadCampMenu). */
    state = (u16*)&g_SysThreads[0].tail.game_entry.state;
    if (*state != 1) {
        if (SELF(Actor)->counter != 0) {
            if ((Actor_RockIsBlockedAhead() & BYTE_MASK) == 0) {
                Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y),
                                 SELF(Actor)->param.value);
                SELF(Actor)->counter = (u8)((SELF(Actor)->counter + 1) >> 1);
                vx                   = g_FacingOffsets[SELF(Actor)->direction].x;
                span                 = (SELF(Actor)->counter - 1) * 0xC00;
                SELF(Actor)->vel.x   = vx * 4;
                if ((vx * 4) > 0) {
                    SELF(Actor)->vel.x = vx * 4 + span;
                } else if ((vx * 4) < 0) {
                    SELF(Actor)->vel.x = vx * 4 - span;
                }
                vy                 = g_FacingOffsets[SELF(Actor)->direction].y;
                SELF(Actor)->vel.y = vy * 4;
                if ((vy * 4) > 0) {
                    SELF(Actor)->vel.y = vy * 4 + span;
                } else if ((vy * 4) < 0) {
                    SELF(Actor)->vel.y = vy * 4 - span;
                }
                SELF(Actor)->gravity = 0;
                SELF(Actor)->vel.z   = 0;
                if (SELF(Actor)->vel.x > 0) {
                    SELF(Actor)->args[0] = -0x400;
                } else if (SELF(Actor)->vel.x < 0) {
                    SELF(Actor)->args[0] = 0x400;
                } else {
                    SELF(Actor)->args[0] = 0;
                }
                if (SELF(Actor)->vel.y > 0) {
                    SELF(Actor)->args[1] = -0x400;
                } else if (SELF(Actor)->vel.y < 0) {
                    SELF(Actor)->args[1] = 0x400;
                } else {
                    SELF(Actor)->args[1] = 0;
                }
                SELF(Actor)->gravity = 0;
                Script_Select(1);
                SELF(Actor)->timer       = 0;
                SELF(Actor)->header.mode = SELF(Actor)->header.mode + 1;
            } else {
                Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y),
                                 SELF(Actor)->param.value);
                SELF(Actor)->timer       = 0;
                SELF(Actor)->header.mode = ACTOR_ROCK_MODE_END;
            }
        } else if (g_SysThreads[0].tail.game_entry.request == GAME_REQUEST_AREA_CHANGE) {
            Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y), SELF(Actor)->param.value);
        }
    }
    Area_SetDrawMode();
}

/* Steps a sliding rock: moves it along its push axis, settles it on the ground and stops it when blocked. */
/* func_8019B704 */
MATCH void Actor_RockRoll(void) {
    s32    saved;
    s32    acc;
    s32    gap;
    s16    dist;
    s16    temp;
    Actor* self;

    SELF(Actor)->vars[3]      = 0;
    SELF(Actor)->option_flags = 0;
    if (SELF(Actor)->vel.x != 0) {
        s32 sum;

        saved              = SELF(Actor)->vel.x;
        acc                = saved + SELF(Actor)->args[0];
        SELF(Actor)->vel.x = acc;
        acc                = ABS(acc);
        if (acc < ONE) {
            SELF(Actor)->vel.x   = saved;
            SELF(Actor)->args[0] = 0;
        }
        self  = SELF(Actor);
        sum   = self->pos.x.fixed;
        saved = self->vel.x;
        sum += saved;
        self->pos.x.fixed = sum;
        gap               = abs(sum - g_Game.members[0].pos.x.fixed);
    } else {
        s32 sum;

        saved              = SELF(Actor)->vel.y;
        acc                = saved + SELF(Actor)->args[1];
        SELF(Actor)->vel.y = acc;
        acc                = ABS(acc);
        if (acc < ONE) {
            SELF(Actor)->vel.y   = saved;
            SELF(Actor)->args[1] = 0;
        }
        self  = SELF(Actor);
        sum   = self->pos.y.fixed;
        saved = self->vel.y;
        sum += saved;
        self->pos.y.fixed = sum;
        gap               = abs(sum - g_Game.members[0].pos.y.fixed);
    }
    if ((SELF(Actor)->args[0] == 0) && (SELF(Actor)->args[1] == 0)) {
        SELF(Actor)->vars[3]      = 1;
        SELF(Actor)->option_flags = 0;
    }
    SELF(Actor)->vel.z += SELF(Actor)->gravity;
    COORD_INT(SELF(Actor)->pos.z) += SELF(Actor)->vel.z;
    if ((g_AreaCameraMoving == 0) && (gap > TO_COORD(4)) && (g_AreaScrollTargetX == g_Game.members[0].pos.x.fixed) &&
        (g_AreaScrollTargetY == g_Game.members[0].pos.y.fixed)) {
        if (SELF(Actor)->vel.x > 0) {
            g_AreaTargetCellX = (s16)(g_AreaTargetCellX + 5);
        } else if (SELF(Actor)->vel.x < 0) {
            g_AreaTargetCellX = (s16)(g_AreaTargetCellX - 5);
        } else if (SELF(Actor)->vel.y > 0) {
            g_AreaTargetCellY = (s16)(g_AreaTargetCellY + 5);
        } else if (SELF(Actor)->vel.y < 0) {
            g_AreaTargetCellY = (s16)(g_AreaTargetCellY - 5);
        }
        temp                    = Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY);
        g_AreaCameraHeightDelta = 0;
        if (temp < (s16)g_AreaCameraHeight) {
            g_AreaCameraHeightDelta = (s16)((temp - (s16)g_AreaCameraHeight) / 20);
        }
        g_AreaCameraSpeed  = 0x40;
        SELF(Actor)->timer = 20;
    }
    dist = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    if (dist < (s16)COORD_INT(SELF(Actor)->pos.z)) {
        SELF(Actor)->gravity = -8;
    } else {
        SELF(Actor)->vel.z            = 0;
        SELF(Actor)->gravity          = 0;
        COORD_INT(SELF(Actor)->pos.z) = (u16)dist;
    }
    if ((Actor_RockHit() & BYTE_MASK) == 0) {
        if ((Actor_RockIsPointBlocked(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed) & BYTE_MASK) != 0) {
            SELF(Actor)->vars[3]      = 1;
            SELF(Actor)->option_flags = ACTOR_ROCK_BLOCK_AT_POINT;
        } else if ((Actor_RockIsBlockedAhead() & BYTE_MASK) != 0) {
            SELF(Actor)->vars[3]      = 1;
            SELF(Actor)->option_flags = ACTOR_ROCK_BLOCK_AHEAD;
        }
        if (SELF(Actor)->vars[3] != 0) {
            switch (SELF(Actor)->option_flags) {
                case ACTOR_ROCK_BLOCK_NONE:
                    if ((COORD_FRAC(SELF(Actor)->pos.x) == 0) && (COORD_FRAC(SELF(Actor)->pos.y) == 0)) {
                        SELF(Actor)->option_flags = ACTOR_ROCK_BLOCK_NONE;
                        SELF(Actor)->counter      = 0;
                        Script_Select(0);
                        SELF(Actor)->header.mode = ACTOR_ROCK_MODE_REST;
                    } else {
                        Actor_RockSetTarget(0);
                    }
                    break;
                case ACTOR_ROCK_BLOCK_AHEAD:
                    Actor_RockSetTarget(0);
                    break;
                case ACTOR_ROCK_BLOCK_AT_POINT:
                    Actor_RockSetTarget(1);
                    break;
            }
        }
        Script_AnimStepLoop();
        Area_SetDrawMode();
    }
}

/* func_8019BBA4 */
/* Moves the rock on to its target cell edge, drops it to the ground and rests it; ends it when it lands blocked or too fast. */
/* func_8019BBA4 */
MATCH void Actor_RockSettle(void) {
    s32 x;
    s32 y;
    s32 limit;
    s32 dist;

    x = SELF(Actor)->pos.x.fixed;
    y = SELF(Actor)->pos.y.fixed;
    if (SELF(Actor)->args[0] != 0) {
        if (SELF(Actor)->vel.x != 0) {
            SELF(Actor)->pos.x.fixed = x + SELF(Actor)->vel.x;
            if (SELF(Actor)->vel.x > 0) {
                if (SELF(Actor)->args[0] < SELF(Actor)->pos.x.fixed) {
                    SELF(Actor)->pos.x.fixed = SELF(Actor)->args[0];
                    SELF(Actor)->args[0]     = 0;
                }
            } else {
                if (SELF(Actor)->pos.x.fixed < SELF(Actor)->args[0]) {
                    SELF(Actor)->pos.x.fixed = SELF(Actor)->args[0];
                    SELF(Actor)->args[0]     = 0;
                }
            }
        } else {
            SELF(Actor)->pos.y.fixed = y + SELF(Actor)->vel.y;
            if (SELF(Actor)->vel.y > 0) {
                if (SELF(Actor)->args[0] < SELF(Actor)->pos.y.fixed) {
                    SELF(Actor)->pos.y.fixed = SELF(Actor)->args[0];
                    SELF(Actor)->args[0]     = 0;
                }
            } else {
                if (SELF(Actor)->pos.y.fixed < SELF(Actor)->args[0]) {
                    SELF(Actor)->pos.y.fixed = SELF(Actor)->args[0];
                    SELF(Actor)->args[0]     = 0;
                }
            }
        }
    }
    dist = (s16)Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    if (dist < (s16)COORD_INT(SELF(Actor)->pos.z)) {
        SELF(Actor)->gravity = -8;
    } else {
        SELF(Actor)->gravity = 0;
        SELF(Actor)->vel.z   = 0;
    }
    SELF(Actor)->vel.z += SELF(Actor)->gravity;
    COORD_INT(SELF(Actor)->pos.z) += SELF(Actor)->vel.z;
    if ((Actor_RockHit() & BYTE_MASK) == 0) {
        if ((s16)COORD_INT(SELF(Actor)->pos.z) < dist) {
            COORD_INT(SELF(Actor)->pos.z) = (u16)Area_HeightSample(x, y);
            SELF(Actor)->vel.z            = 0;
            SELF(Actor)->gravity          = 0;
        }
        if ((SELF(Actor)->args[0] == 0) && (SELF(Actor)->vel.z == 0)) {
            limit = SELF(Actor)->vel.x;
            limit = ABS(limit);
            if (limit >= 16385) {
                SELF(Actor)->header.mode = ACTOR_ROCK_MODE_END;
            } else {
                limit = SELF(Actor)->vel.y;
                limit = ABS(limit);
                if (limit >= 16385) {
                    SELF(Actor)->header.mode = ACTOR_ROCK_MODE_END;
                } else if ((Actor_RockIsCellBlocked(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y)) &
                            BYTE_MASK) != 0) {
                    SELF(Actor)->header.mode = ACTOR_ROCK_MODE_END;
                } else {
                    SELF(Actor)->option_flags = 0;
                    SELF(Actor)->counter      = 0;
                    Actor_RockClaimCell();
                    Script_Select(0);
                    SELF(Actor)->header.mode = ACTOR_ROCK_MODE_REST;
                }
            }
        }
        Script_AnimStepLoop();
        Area_SetDrawMode();
    }
}

/* func_8019BE28 */
/* Scales the rock up each frame and removes it once it has doubled and the camera is still. */
/* func_8019BE28 */
MATCH void Actor_RockEnd(void) {
    Actor* work;

    SELF(Actor)->scale_flag = 2;
    work                    = SELF(Actor);
    work->scale.x += 0x4000;
    work->scale.y += 0x4000;
    if (work->timer != 0) {
        if (g_AreaCameraMoving == 0) {
            work->timer = (work->timer - 1);
        }
    }
    if (SELF(Actor)->scale.x > 131071) {
        if ((g_AreaCameraMoving == 0) && (SELF(Actor)->timer == 0)) {
            Actor_RockReleaseCamera();
            Actor_Clear();
        }
    } else {
        Area_SetDrawMode();
    }
}

/* func_8019BEFC */
/* Counts the rest timer down and returns the camera and the rock to waiting. */
/* func_8019BEFC */
MATCH void Actor_RockRest(void) {
    Actor* work;
    u8     count;
    work  = SELF(Actor);
    count = work->timer;
    if (count != 0) {
        work->timer = (count - 1);
    }
    if (g_AreaCameraMoving == 0) {
        work = SELF(Actor);
        if (work->timer == 0) {
            work->header.mode = ACTOR_ROCK_MODE_WAIT;
            Actor_RockReleaseCamera();
        }
    }
    Script_AnimStepLoop();
    Area_SetDrawMode();
}

/* func_8019BF78 */
/* Saves the cell code under the rock and marks the cell 0x10. */
/* func_8019BF78 */
MATCH static void Actor_RockClaimCell(void) {
    SELF(Actor)->param.value = (u8)Area_CellGetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y));
    Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y), 0x10);
}

/* func_8019BFD4 */
/* Sends the camera back to the leader and reverses its height delta. */
/* func_8019BFD4 */
MATCH static void Actor_RockReleaseCamera(void) {
    s32 neg;

    g_AreaCameraSpeed           = 0x40;
    g_AreaCameraMoving          = 1;
    g_AreaCamera.scroll_x.fixed = g_Game.members[0].pos.x.fixed;
    g_AreaCamera.scroll_y.fixed = g_Game.members[0].pos.y.fixed;
    neg                         = -g_AreaCameraHeightDelta;
    g_AreaCameraHeightDelta     = neg;
}

/* func_8019C028 */
/* Returns true when an actor or party member stands at the rock: flags it and ends the rock. */
/* func_8019C028 */
MATCH static bool Actor_RockHit(void) {
    s8 slot;
    s8 other;

    slot = Actor_FindInRange(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 0);
    if (slot != -1) {
        g_Actors[slot].interaction_flags |= ACTOR_INTERACTION_PENDING;
    } else {
        other = Game_FindPartyMemberAt(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 0);
        if (other == slot) {
            goto fail;
        }
        if (other != 0) {
            g_Game.members[other].header.step = 1;
        }
    }
    SELF(Actor)->header.mode = ACTOR_ROCK_MODE_END;
    Script_AnimStepLoop();
    Area_SetDrawMode();
    return 1;
fail:
    return 0;
}

/* func_8019C124 */
/* Sets the cell edge the rock rolls on to along its velocity and enters the settle mode. */
/* func_8019C124 */
MATCH static void Actor_RockSetTarget(s32 step_byte) {
    Actor* work;
    s32    vel;

    work = SELF(Actor);
    if (COORD_FRAC(work->pos.x) != 0) {
        vel = work->vel.x;
        if (vel > 0) {
            if ((step_byte & BYTE_MASK) == 0) {
                work->args[0] = (work->pos.x.fixed + TO_COORD(1)) & 0xFFFF0000;
                goto set_state;
            }
        } else if (vel < 0) {
            /* keep the current tile */
        } else {
            goto set_state;
        }
        work->args[0] = work->pos.x.fixed & 0xFFFF0000;
    } else if (COORD_FRAC(work->pos.y) != 0) {
        vel = work->vel.y;
        if (vel > 0) {
            if ((step_byte & BYTE_MASK) == 0) {
                work->args[0] = (work->pos.y.fixed + TO_COORD(1)) & 0xFFFF0000;
                goto set_state;
            }
        } else if (vel < 0) {
            /* keep the current tile */
        } else {
            goto set_state;
        }
        work->args[0] = work->pos.y.fixed & 0xFFFF0000;
    } else {
        return;
    }
set_state:
    SELF(Actor)->header.mode = ACTOR_ROCK_MODE_SETTLE;
}

/* func_8019C1E4 */
/* Returns whether the cell two steps ahead of the rock blocks it. */
/* func_8019C1E4 */
MATCH static s32 Actor_RockIsBlockedAhead(void) {
    Actor* work;
    s32    x;
    s32    y;

    work = SELF(Actor);
    x    = work->pos.x.fixed + g_FacingStepOffsets[work->direction].x * 2;
    y    = work->pos.y.fixed + g_FacingStepOffsets[work->direction].y * 2;
    return Actor_RockIsPointBlocked(x, y) & BYTE_MASK;
}

/* func_8019C244 */
/* Returns whether the cell at the rock's leading edge blocks it. */
/* func_8019C244 */
MATCH s32 Actor_RockIsBlockedAtEdge(void) {
    Actor* work;
    s32    x;
    s32    y;
    s32    hi;

    work = SELF(Actor);
    x    = work->pos.x.fixed;
    y    = work->pos.y.fixed;
    switch (work->direction) {
        case FACING_UP:
            if ((((u32)y >> 15) & 0x1) == 0) {
                hi = FIX_INT(y);
                y &= HALF_MASK;
                hi -= 1;
                y |= Shl32(hi, 0x10);
            }
            break;
        case FACING_RIGHT:
            if ((((u32)x >> 15) & 0x1) != 0) {
                hi = FIX_INT(x);
                x &= HALF_MASK;
                hi += 1;
                x |= Shl32(hi, 0x10);
            }
            break;
        case FACING_DOWN:
            if ((((u32)y >> 15) & 0x1) != 0) {
                hi = FIX_INT(y);
                y &= HALF_MASK;
                hi += 1;
                y |= Shl32(hi, 0x10);
            }
            break;
        case FACING_LEFT:
            if ((((u32)x >> 15) & 0x1) == 0) {
                hi = FIX_INT(x);
                x &= HALF_MASK;
                hi -= 1;
                x |= Shl32(hi, 0x10);
            }
            break;
    }
    return Actor_RockIsPointBlocked(x, y) & BYTE_MASK;
}

/* func_8019C344 */
/* Returns whether the point blocks the rock: its own cell, the half cell it enters and any ground above the rock. */
/* func_8019C344 */
MATCH static s32 Actor_RockIsPointBlocked(s32 x, s32 y) {
    /* FAKE: retail homes the x high half in $s4. */
    FAKE_REG(s32, xh, "s4");
    /* FAKE: retail homes the y high half in $s1. */
    FAKE_REG(s32, yh, "s1");
    /* FAKE: retail homes the packed probe position in $s0. */
    FAKE_REG(s32, pos, "s0");
    /* FAKE: retail homes the x probe argument in $a0. */
    FAKE_REG(s32, next_x, "a0");
    /* FAKE: retail homes the y probe argument in $a1. */
    FAKE_REG(s32, next_y, "a1");

    xh = FIX_INT(x);
    yh = FIX_INT(y);
    if (Actor_RockIsCellBlocked(xh, yh) & BYTE_MASK) {
        return 1;
    }
    if (SELF(Actor)->vel.x != 0) {
        if ((x & HALF_MASK) == 0) {
            goto fail;
        }
        pos = TO_COORD(xh) | COORD_HALF;
        Area_HeightGet(pos, y, SELF(Actor)->direction);
        if (g_ScratchPad.cells.bytes[0] != 0) {
            if (COORD_INT(SELF(Actor)->pos.z) < Area_HeightSample(pos, y)) {
                return 1;
            }
        }
        if (SELF(Actor)->vel.x <= 0) {
            goto fail;
        }
        next_x = (s16)(FIX_INT(x) + 1);
        next_y = FIX_INT(y);
    } else {
        if ((y & HALF_MASK) == 0) {
            goto fail;
        }
        pos = TO_COORD(yh) | COORD_HALF;
        Area_HeightGet(x, pos, SELF(Actor)->direction);
        if (g_ScratchPad.cells.bytes[0] != 0) {
            if (COORD_INT(SELF(Actor)->pos.z) < Area_HeightSample(x, pos)) {
                return 1;
            }
        }
        if (SELF(Actor)->vel.y <= 0) {
            goto fail;
        }
        next_x = FIX_INT(x);
        next_y = (s16)(FIX_INT(y) + 1);
    }
    if (Actor_RockIsCellBlocked(next_x, next_y) & BYTE_MASK) {
        return 1;
    }
fail:
    return 0;
}

/* Callers pass words and the function narrows them on entry; stale_a3 arrives as the packed probe word whose high half takes the tile y. */
/* func_8019C4F0 */
/* Returns whether one map cell stops the rock: off the map, a cliff, a drop or a solid cell code. */
/* func_8019C4F0 */
MATCH s32 Actor_RockIsCellBlocked(s32 raw_x, s32 raw_y HOOK_ROCK_CELL_BLOCKED_EXTRA_PARAMS) {
    s16   x = raw_x;
    s16   y = raw_y;
    Coord org;
    s16   ix;
    s16   iy;
    s16   dist;
    s32   tile;
    s16   counter;

    iy = y;
    ix = x;
    if (HOOK_ROCK_CELL_EMPTY(ix, iy)) {
        return 1;
    }
    COORD_FRAC(org) = 0;
    COORD_INT(org)  = x;
    dist            = Area_HeightSample(org.fixed, HOOK_ROCK_CELL_BLOCKED_Y(y, stale_a3));
    tile            = Area_CellGetCode(ix, iy);
    counter         = COORD_INT(SELF(Actor)->pos.z);
    if (counter - dist < 257 && (tile & 0xF0) == 0xF0) {
        return 1;
    }
    counter = COORD_INT(SELF(Actor)->pos.z);
    if (counter == dist) {
        if ((tile & BYTE_MASK) == 0x10 || (tile & 0xF0) == 0x20 || (tile & 0xF0) == 0xA0) {
        found:
            return 1;
        }
        return 0;
    }
    if (counter < dist) {
        goto found;
    }
    return 0;
}

/* func_8019C620 */
MATCH void Actor_ProjectileUpdate(void) {
    SYS_DISPATCH_BYTE(g_ActorProjectileModeHandlers, SELF(Actor)->header.mode);
}

/* func_8019C664 */
MATCH void Actor_ProjectileStart(void) {
    Actor* work;
    void*  flags;
    Actor* state;

    SELF(Actor)->direction = (u8)g_Game.members[0].facing;
    Actor_CopyLeaderSprite();
    SELF(Actor)->clut_select = 0x7B;
    Script_Select(((u8)SELF(Actor)->direction >> 1) + 0x4A);
    GFX_PaletteLoad(GAME_PALETTE_STAGE + 0xC0, 1);
    work                   = SELF(Actor);
    work->pos.x.fixed      = g_Game.members[0].pos.x.fixed;
    work->pos.y.fixed      = g_Game.members[0].pos.y.fixed;
    COORD_INT(work->pos.z) = (s16)((u16)COORD_INT(g_Game.members[0].pos.z) + 0xC0);
    work->vel.x            = (s32)(g_FacingOffsets[work->direction].x * 0x10);
    work->vel.y            = (s32)(g_FacingOffsets[work->direction].y * 0x10);
    if (g_Game.members[0].chr.character_id == CHAR_ID_NINA_YOUNG) {
        work->counter = 0xA;
    } else {
        work->counter = 0x12;
    }
    flags              = SELF(void);
    *(u8*)(flags)      = (u8)(*(u8*)(flags) | ACTOR_FLAG_SKIP_PALETTE_STAGE);
    state              = SELF(Actor);
    state->header.mode = (u8)(state->header.mode + 1);
}

/* func_8019C794 */
MATCH void Actor_ProjectileFly(void) {
    Actor* work;
    u8     code;
    u8     index;

    work = SELF(Actor);
    work->pos.x.fixed += work->vel.x;
    work->counter -= 1;
    work->pos.y.fixed += work->vel.y;
    if (SELF(Actor)->counter == 0 ||
        Port_MapGridCell(AREA_MAP_GRID, COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y),
                         AREA_MAP_BUNDLE->width, AREA_MAP_BUNDLE->height) == 0) {
        code = 0x4E;
        goto report;
    }
    if (Actor_ProjectileTestHit() != 0) {
        code = 0x4F;
    report:
        Script_Select(code);
        SELF(Actor)->header.mode += 1;
    } else if ((SELF(Actor)->counter & 0x1) == 0) {
        index = Actor_FindFreeSpawned();
        if (index != GAME_NONE) {
            g_SpawnedActors[index].header.flags = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[index].type         = 0x1B;
            g_SpawnedActors[index].header.mode  = 3;
        }
    }
    Script_AnimStepLoop();
    Area_SetDrawMode();
}

/* func_8019C910 */
MATCH void Actor_ProjectileEnd(void) {
    if (Script_AnimStepOnce() != 0u) {
        Actor_Clear();
        return;
    }
    Area_AddGridActor();
}

/* func_8019C954 */
MATCH void Actor_ProjectileTrailStart(void) {
    Actor* record;
    s32    index;
    s16    counter;

    index = g_Game.members[0].param.vars;
    SELF(Actor)->header.flags |= ACTOR_FLAG_SKIP_PALETTE_STAGE;
    SELF(Actor)->active_flags   = 1;
    record                      = (Actor*)&g_SpawnedActors[index];
    SELF(Actor)->script_section = record->script_section;
    SELF(Actor)->clut_select    = 0x7B;
    SELF(Actor)->palette_8bit   = PALETTE_TYPE_CELLS_2;
    SELF(Actor)->sheet_page     = 0x1D;
    SELF(Actor)->sheet_row      = 0;
    SELF(Actor)->sprite_section = record->sprite_section;
    SELF(Actor)->rotation       = 1;
    SELF(Actor)->draw_layer     = record->draw_layer;
    SELF(Actor)->scale_flag     = 0;
    {
        Actor* work;
        Actor* next;

        work                   = SELF(Actor);
        work->pos.x.fixed      = record->pos.x.fixed;
        work->pos.y.fixed      = record->pos.y.fixed;
        counter                = COORD_INT(record->pos.z);
        work->tint.rgb.r       = 0;
        next                   = SELF(Actor);
        COORD_INT(work->pos.z) = counter;
        next->tint.rgb.g       = 0;
    }
    SELF(Actor)->tint.rgb.b     = 0;
    SELF(Actor)->tint.rgb.flags = 0;
    Script_Select(0x4E);
    SELF(Actor)->header.mode = 2;
}

/* func_8019CAB4 */
MATCH static u8 Actor_ProjectileTestHit(void) {
    Actor* work;
    s8     id;
    u8     walkable;

    work = SELF(Actor);
    id   = Actor_FindInRange(work->pos.x.fixed, work->pos.y.fixed, 0);
    if (id != -1) {
        g_Actors[id].interaction_flags |= ACTOR_INTERACTION_PENDING;
        return 1;
    }
    if (COORD_INT(g_Game.members[0].pos.z) + 64 <
        Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed)) {
        walkable = 1;
    } else {
        work     = SELF(Actor);
        walkable = (Area_CellGetCode(COORD_INT(work->pos.x), COORD_INT(work->pos.y)) & BYTE_MASK) == 0x11;
    }
    return walkable;
}

/* Merged from actor_block.c */
/* The block task: run, wait, slide, shatter and the blocked tests. */

static void Actor_BlockReleaseCells(void);

static bool Actor_BlockIsPathBlocked(s32 point_x, s32 point_y);

static s32 Actor_BlockIsCellSolid(s16 map_x, s16 map_y);

static void Actor_BlockClaimCells(void);

/* func_8019CB94 */
/* Runs the mode of the current block actor. */
/* func_8019CB94 */
MATCH void Actor_BlockUpdate(void) {
    SYS_DISPATCH_BYTE(g_ActorBlockModeHandlers, SELF(Actor)->header.mode);
}

/* func_8019CBD8 */
/* Starts a block: claims its cells and waits for a push. */
/* func_8019CBD8 */
MATCH void Actor_BlockStart(void) {
    Actor* other;
    Actor* record;
    Actor* work;
    Actor* counter;

    SELF(Actor)->direction = FACING_UP;
    SYS_InitScratchpad((u8*)((AreaLoad*)g_AreaLoads[g_GameArea.area_id])->def_rows +
                       (SELF(Actor)->param.value * sizeof(AreaDefRow)));
    record                    = SELF(Actor);
    record->tint.delta.r      = -0x80;
    other                     = SELF(Actor);
    record->voice_flags.raw   = 1;
    other->tint.delta.g       = -0x80;
    SELF(Actor)->tint.delta.b = -0x80;
    work                      = SELF(Actor);
    work->vel.x               = 0;
    work->vel.y               = 0;
    work->vel.z               = 0;
    work->timer               = 0;
    Actor_BlockClaimCells();
    SELF(Actor)->param.value = 0U;
    counter                  = SELF(Actor);
    counter->header.mode     = (counter->header.mode + 1);
    Actor_ProjectForDraw();
}

/* func_8019CCB8 */
/* Waits for Garr's push; slides one step ahead, or shatters when the way ahead is blocked. */
/* func_8019CCB8 */
MATCH void Actor_BlockWait(void) {
    /* FAKE: retail frame is 0x28; the 8 bytes below the saved registers are unexplained by this draft's locals. */
    FAKE_STACK_PADS(u8, 8);
    s32 copy_count;
    s32 copy_index;
    s32 move_x;
    s32 move_y;
    u8* copy_dest;
    u8  step;

    if (g_SysThreads[0].tail.game_entry.state != GAME_MODE_AREA_LOAD) {
        if (g_SysThreads[0].tail.game_entry.request == GAME_REQUEST_AREA_CHANGE) {
            Actor_BlockReleaseCells();
            goto next_step;
        }
        if (SELF(Actor)->param.value != 0) {
            SELF(Actor)->direction = g_Game.members[0].facing;
            SELF(Actor)->vel.x     = g_FacingOffsets[SELF(Actor)->direction].x * 2;
            SELF(Actor)->vel.y     = g_FacingOffsets[SELF(Actor)->direction].y * 2;
            SELF(Actor)->timer     = 16;
            step                   = SELF(Actor)->timer;
            move_x                 = SELF(Actor)->pos.x.fixed;
            move_y                 = SELF(Actor)->pos.y.fixed;
            move_x += SELF(Actor)->vel.x * step;
            move_y += SELF(Actor)->vel.y * step;
            Actor_BlockReleaseCells();
            if (Actor_BlockIsPathBlocked(move_x, move_y) & BYTE_MASK) {
                copy_dest  = MEM_PTR(u8, BATTLE_SCRIPT_TABLE);
                copy_count = *SELF(Actor)->range_54.table * 0x28;
                copy_index = 0;
                if (copy_count > 0) {
                    do {
                        *copy_dest = *SELF(Actor)->script;
                        copy_index += 1;
                        SELF(Actor)->script = (u8*)SELF(Actor)->script + 1;
                        copy_dest += 1;
                    } while (copy_index < copy_count);
                }
                SELF(Actor)->script = MEM_PTR(u8, BATTLE_SCRIPT_TABLE);
                Actor_ShatterBuildShards();
                Actor_ShatterStartDust();
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 14));
                SELF(Actor)->header.mode = ACTOR_BLOCK_MODE_SHATTER;
            } else {
                Actor_BlockSlide();
                SELF(Actor)->header.mode += 1;
                return;
            }
        } else {
        }
    }
next_step:
    if (g_GameRequest != GAME_REQUEST_BATTLE) {
        Actor_ProjectForDraw();
    }
}

/* func_8019CEDC */
/* Moves the block on by its velocity each frame and claims its new cells when it stops. */
/* func_8019CEDC */
MATCH void Actor_BlockSlide(void) {
    Actor* work;
    s32    moved;

    SELF(Actor)->timer = (SELF(Actor)->timer - 1);
    work               = SELF(Actor);
    work->pos.x.fixed += work->vel.x;
    moved             = work->pos.y.fixed + work->vel.y;
    work->pos.y.fixed = moved;
    if (work->timer == 0) {
        if (LOHU(g_GameArea.area_id) == AREA_ID_ANGEL_TOWER_LOWER) {
            if ((work->pos.x.fixed == TO_COORD(17) + COORD_HALF) && (moved == TO_COORD(74) + COORD_HALF)) {
                SYS_SetFlag(g_SaveData.scene_event_flags, 54);
            } else {
                SYS_ClearFlag(g_SaveData.scene_event_flags, 54);
            }
        }
        Actor_BlockClaimCells();
        SELF(Actor)->param.value = 0;
        SELF(Actor)->header.mode = ACTOR_BLOCK_MODE_WAIT;
    }
    Actor_ProjectForDraw();
}

/* func_8019CFCC */
/* Spins the shards and puffs of a broken block until the timer ends, then clears the actor. */
/* func_8019CFCC */
MATCH void Actor_BlockShatter(void) {
    u8 timer_left;

    ACTOR_COUNT_DOWN(SELF(Actor), timer_left, timer);
    if ((timer_left & BYTE_MASK) == 0) {
        if (LOHU(g_GameArea.area_id) == AREA_ID_CONTAINER_YARD) {
            SYS_SetFlag(g_SaveData.scene_event_flags, 68);
        }
        Actor_Clear();
        return;
    }
    Actor_ShatterSpinShards();
    Actor_ShatterRunDust();
    Actor_ProjectForDraw();
}

/* func_8019D054 */
/* Returns whether the cells at a point stop the block: a solid cell or uneven ground; flags an actor there. */
/* func_8019D054 */
MATCH static bool Actor_BlockIsPathBlocked(s32 point_x, s32 point_y) {
    s16 dist[QUAD_VERTEX_COUNT];
    s16 xi;
    s16 yi;
    s16 xp;
    s16 yp;
    s32 x;
    s32 y;
    s32 y2;
    s32 i;
    s32 index;

    x     = point_x;
    y     = point_y;
    index = Actor_FindInRange(x, y, 1) & BYTE_MASK;
    if (index != GAME_NONE) {
        g_Actors[index].interaction_flags |= ACTOR_INTERACTION_PENDING;
    }
    x &= 0xFFFF0000;
    y &= 0xFFFF0000;
    xi = (s16)FIX_INT(x);
    yi = FIX_INT(y);
    if (Actor_BlockIsCellSolid(xi, yi) & BYTE_MASK) {
        return true;
    }
    dist[0] = Area_HeightSample(x, y);
    xp      = (xi + 1);
    if (Actor_BlockIsCellSolid(xp, yi) & BYTE_MASK) {
        return true;
    }
    dist[1] = Area_HeightSample(x + TO_COORD(1), y);
    yp      = (yi + 1);
    if (Actor_BlockIsCellSolid(xi, yp) & BYTE_MASK) {
        return true;
    }
    y2      = y + TO_COORD(1);
    dist[2] = Area_HeightSample(x, y2);
    if (Actor_BlockIsCellSolid(xp, yp) & BYTE_MASK) {
        return true;
    }
    dist[3] = Area_HeightSample(x + TO_COORD(1), y2);
    for (i = 1; i < 4; i++) {
        if (dist[0] != dist[i]) {
            return true;
        }
    }
    return false;
}

/* func_8019D20C */
/* Returns whether one map cell code stops the block. */
/* func_8019D20C */
MATCH static s32 Actor_BlockIsCellSolid(s16 map_x, s16 map_y) {
    s32 code     = Area_CellGetCode(map_x, map_y);
    s32 low_code = code & BYTE_MASK;

    if (low_code != 0 && low_code != 0xC0 && (code & 0xF0) != 0x80 && (code & 0xF0) != 0xA0 && low_code != 0x20) {
        return 1;
    }
    return 0;
}

/* func_8019D270 */
/* Saves the codes of the cells under the block and marks them 0x11. */
/* func_8019D270 */
MATCH static void Actor_BlockClaimCells(void) {
    Area_HeightSet((s32)COORD_INT(SELF(Actor)->pos.x), (s32)COORD_INT(SELF(Actor)->pos.y), 0x10U);
    SELF(Actor)->vel.z =
        (s32)(Area_CellGetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y)) & BYTE_MASK);
    Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y), 0x11);
    if (COORD_FRAC(SELF(Actor)->pos.x) != 0) {
        Area_HeightSet((s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1), (s32)COORD_INT(SELF(Actor)->pos.y), 0x10U);
        SELF(Actor)->vel.z =
            (s32)(SELF(Actor)->vel.z |
                  ((Area_CellGetCode((s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1), COORD_INT(SELF(Actor)->pos.y)) &
                    BYTE_MASK)
                   << 8));
        Area_CellSetCode((s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1), COORD_INT(SELF(Actor)->pos.y), 0x11);
    }
    if (COORD_FRAC(SELF(Actor)->pos.y) != 0) {
        Area_HeightSet((s32)COORD_INT(SELF(Actor)->pos.x), (s32)(s16)(*(u16*)&COORD_INT(SELF(Actor)->pos.y) + 1),
                       0x10U);
        SELF(Actor)->vel.z =
            (s32)(SELF(Actor)->vel.z |
                  ((Area_CellGetCode(COORD_INT(SELF(Actor)->pos.x), (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1)) &
                    BYTE_MASK)
                   << 0x10));
        Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1), 0x11);
    }
    if ((COORD_FRAC(SELF(Actor)->pos.x) != 0) && (COORD_FRAC(SELF(Actor)->pos.y) != 0)) {
        Area_HeightSet((s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1),
                       (s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1), 0x10U);
        SELF(Actor)->vel.z =
            (s32)(SELF(Actor)->vel.z | (Shl32(Area_CellGetCode((s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1),
                                                               (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1)),
                                              0x18)));
        Area_CellSetCode((s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1), (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1),
                         0x11);
    }
}

#define BLOCK_SAVED_CELLS_PAD_SIZE 0x14

typedef struct BlockSavedCells {
    u8 pad_00[BLOCK_SAVED_CELLS_PAD_SIZE];
    u8 cells[QUAD_VERTEX_COUNT];
} BlockSavedCells;

ASSERT_SIZE(BlockSavedCells, 0x18);

/* func_8019D4BC */
/* Writes back the saved cell codes under the block. */
/* func_8019D4BC */
MATCH static void Actor_BlockReleaseCells(void) {
    Area_HeightSet(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y), 0);
    Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y), SELF(BlockSavedCells)->cells[0]);
    if (COORD_FRAC(SELF(Actor)->pos.x) != 0) {
        Area_HeightSet((s16)(COORD_INT(SELF(Actor)->pos.x) + 1), COORD_INT(SELF(Actor)->pos.y), 0);
        Area_CellSetCode((s16)(COORD_INT(SELF(Actor)->pos.x) + 1), COORD_INT(SELF(Actor)->pos.y),
                         SELF(BlockSavedCells)->cells[1]);
    }
    if (COORD_FRAC(SELF(Actor)->pos.y) != 0) {
        Area_HeightSet(COORD_INT(SELF(Actor)->pos.x), (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1), 0);
        Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1),
                         SELF(BlockSavedCells)->cells[2]);
    }
    if ((COORD_FRAC(SELF(Actor)->pos.x) != 0) && (COORD_FRAC(SELF(Actor)->pos.y) != 0)) {
        Area_HeightSet((s16)(COORD_INT(SELF(Actor)->pos.x) + 1), (s16)(COORD_INT(SELF(Actor)->pos.y) + 1), 0);
        Area_CellSetCode((s16)(COORD_INT(SELF(Actor)->pos.x) + 1), (s16)(COORD_INT(SELF(Actor)->pos.y) + 1),
                         SELF(BlockSavedCells)->cells[3]);
    }
}

/* Merged from actor_shatter.c */
/* The shatter shards, the dust puffs and the effect actors drawn with them. */

#define SHATTER_MATRIX_BYTES 32

static void Actor_ShatterWriteShard(ShatterShard* quad, s16* out);

/* func_8019D648 */
/* Builds the 24 shards of a broken model from its quads. */
/* func_8019D648 */
MATCH void Actor_ShatterBuildShards(void) {
    s32 args[VEC3_AXIS_COUNT];
    s32 count;
    /* FAKE: retail keeps the source row in s1. */
    FAKE_REG(s16*, src, "s1");
    u16* base;
    u16* dest;
    /* FAKE: retail keeps the auxiliary base in s0. */
    FAKE_REG(u16*, aux, "s0");
    s32  row;
    u16* current;
    s16* dest_next;
    s16* out;

    dest = (u16*)SHATTER_WORK->shards;
    row  = 0;
    base = (u16*)SELF(Actor)->script;
    aux  = (u16*)&SHATTER_WORK->shards[0].rotation.vz;
    src  = (s16*)(base + 12);
    do {
        *dest   = ((src[-11] + src[-8] + src[-5] + src[-2]) >> 2);
        aux[-9] = ((src[-10] + src[-7] + src[-4] + src[-1]) >> 2);
        current = base + 1;
        count   = 0;
        aux[-8] = ((src[-9] + src[-6] + src[-3] + src[0]) >> 2);
        do {
            out     = (s16*)(dest + (count & BYTE_MASK) * 4);
            out[12] = (current[0] - *dest);
            current += 1;
            out[13] = (current[0] - aux[-9]);
            current += 1;
            out[14] = (current[0] - aux[-8]);
            count += 1;
            current += 1;
        } while ((count & BYTE_MASK) < 4u);
        src += 20;
        base += 20;
        args[0]   = (s16)*dest;
        dest_next = (s16*)(dest + 4);
        args[1]   = (s16)aux[-9];
        dest += 28;
        args[2] = (s16)aux[-8];
        VectorNormalS((VECTOR*)args, (SVECTOR*)dest_next);
        row += 1;
        aux[-2] = 0;
        aux[-1] = 0;
        aux[0]  = 0;
        aux[-6] = ((Shl32(aux[-6], 0x10)) >> 0x16);
        aux[-5] = ((Shl32(aux[-5], 0x10)) >> 0x16);
        aux[-4] = ((Shl32(aux[-4], 0x10)) >> 0x16);
        aux += 28;
    } while ((row & BYTE_MASK) < 24u);
}

/* func_8019D800 */
/* Moves the 24 shards and writes their vertices. */
/* func_8019D800 */
MATCH void Actor_ShatterSpinShards(void) {
    s16*          src;
    volatile u16* dest;
    volatile u16* work;
    s32           count;
    u16           temp;
    u16           t0;
    u16           t1;
    u16           t2;
    u16           a;
    u16           b;

    dest  = (u16*)SHATTER_WORK->shards;
    count = 0;
    work  = (u16*)&SHATTER_WORK->shards[0].pos.z;
    src   = (s16*)SELF(Actor)->script;
    for (;; work += 0x1C) {
        a                      = work[4];
        b                      = work[2];
        work[4]                = (a + 2);
        dest[0]                = (dest[0] + b);
        t0                     = work[-1];
        temp                   = work[3];
        t1                     = work[0];
        t2                     = work[4];
        work[-1]               = (t0 + temp);
        *(u16*)(void*)&work[0] = (t1 + t2);
        Actor_ShatterWriteShard((ShatterShard*)dest, src);
        dest += 0x1C;
        src += 0x14;
        count += 1;
        if (((u32)(count & BYTE_MASK)) >= 0x18) {
            break;
        }
    }
}

/* func_8019D8C0 */
/* Writes one shard's four corners rotated by a random tumble at its centre. */
/* func_8019D8C0 */
MATCH static void Actor_ShatterWriteShard(ShatterShard* quad, s16* out) {
    MATRIX rot;
    VECTOR vtx;
    s32    flag;
    s16*   dest;
    s32    index;

    dest = out;
    PushMatrix();
    dest += 1;
    setVector(&quad->rotation, (RANDOM_MASK(0xFC0)), (RANDOM_MASK(0xFC0)), (RANDOM_MASK(0xFC0)));
    RotMatrix(&quad->rotation, &rot);
    rot.t[0] = 0;
    rot.t[1] = 0;
    rot.t[2] = 0;
    SetTransMatrix(&rot);
    SetRotMatrix(&rot);
    index = 0;
    do {
        RotTrans(&quad->corners[index & BYTE_MASK], &vtx, &flag);
        index += 1;
        *dest = quad->pos.x + vtx.vx;
        dest += 1;
        *dest = quad->pos.y + vtx.vy;
        dest += 1;
        *dest = quad->pos.z + vtx.vz;
        dest += 1;
    } while (((index & BYTE_MASK)) < 4U);
    PopMatrix();
}

/* func_8019D9C0 */
/* Starts the eight dust puffs at the actor with random velocities. */
/* func_8019D9C0 */
MATCH void Actor_ShatterStartDust(void) {
    Actor* work;
    s32*   dest;
    s32    count;
    s32*   dest2;

    dest                    = (s32*)SHATTER_WORK->puffs;
    count                   = 0;
    dest2                   = (s32*)&SHATTER_WORK->puffs[0].vel.vz;
    g_ShatterDustBrightness = 0x40;
    g_ShatterDustSize       = 0;
loop:
    work         = SELF(Actor);
    *dest        = work->pos.x.fixed;
    *(dest2 - 5) = work->pos.y.fixed;
    /* The third coord word follows y.fixed with no named field. */
    *(dest2 - 4) = ((s32*)&work->pos.x.fixed)[2];
    count += 1;
    *(dest2 - 2) = RANDOM_MASK(0xFF) - 0x80;
    *(dest2 - 1) = RANDOM_MASK(0xFF) - 0x80;
    *dest2       = RANDOM_MASK(0x7F);
    VectorNormal((VECTOR*)(dest + 4), (VECTOR*)(dest + 4));
    *dest2 = Shl32(*dest2, 9);
    dest += 8;
    dest2 += 8;
    if (((count & BYTE_MASK)) < 8U) {
        goto loop;
    }
}

/* func_8019DAA0 */
/* Draws one dust puff as a semi-transparent screen quad. */
/* func_8019DAA0 */
MATCH static void Actor_ShatterDrawPuff(s32* puff, s16 quad_size, u8 brightness) {
    DVECTOR   screen;
    u16       size[SCREEN_AXIS_COUNT];
    POLY_FT4* prim;

    prim = GFX_CURSOR(POLY_FT4);

    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);

    Camera_ProjectPoint(puff, &screen);
    size[0] = quad_size;
    size[1] = quad_size;
    Game_ProjectWorldPoint(puff, size, size);

    setXY4(prim, (u16)screen.vx - ((s16)size[0] >> 1), (u16)screen.vy - ((s16)size[1] >> 1),
           ((u16)screen.vx - ((s16)size[0] >> 1)) + size[0], (u16)screen.vy - ((s16)size[1] >> 1),
           (u16)screen.vx - ((s16)size[0] >> 1), ((u16)screen.vy - ((s16)size[1] >> 1)) + size[1],
           ((u16)screen.vx - ((s16)size[0] >> 1)) + size[0], ((u16)screen.vy - ((s16)size[1] >> 1)) + size[1]);
    setUV4(prim, 224u, 48u, 255u, 48u, 224u, 79u, 255u, 79u);
    setClut(prim, 160, STAGE_PALETTE_Y + 3);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256);
    setRGB0(prim, brightness, brightness, brightness);

    {
        Coord cell_x = {puff[0]};
        Coord cell_y = {puff[1]};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 2, sizeof(POLY_FT4));
    }
}

/* func_8019DC6C */
/* Moves and draws the eight dust puffs, growing them first and then fading them. */
/* func_8019DC6C */
MATCH void Actor_ShatterRunDust(void) {
    u8           scratch[SHATTER_MATRIX_BYTES];
    ShatterPuff* rec;
    ShatterDust* state;
    s32          i;

    Camera_SetMatrix(scratch);
    state = &SHATTER_WORK->dust;
    rec   = SHATTER_WORK->puffs;
    i     = 0;
    do {
        Actor_ShatterDrawPuff((s32*)rec, state->size, state->brightness);
        if (SELF(Actor)->timer >= 12u) {
            rec->pos.vx += rec->vel.vx * 2;
            rec->pos.vy += rec->vel.vy * 2;
            rec->pos.vz += rec->vel.vz * 2;
        } else {
            rec->pos.vx += rec->vel.vx;
            rec->pos.vy += rec->vel.vy;
            rec->pos.vz += rec->vel.vz;
        }
        rec += 1;
        i++;
    } while ((i & BYTE_MASK) < 8u);
    if (SELF(Actor)->timer >= 12u) {
        state->size += 0x80;
    } else {
        state->brightness -= 5;
    }
}

/* func_8019DDCC */
MATCH void Actor_DebrisUpdate(void) {
    SYS_DISPATCH_BYTE(g_ActorDebrisModeHandlers, SELF(Actor)->header.mode);
}

/* func_8019DE10 */
MATCH void Actor_DebrisBurstUpdate(void) {
    SYS_DISPATCH_BYTE(g_ActorDebrisBurstStepHandlers, SELF(Actor)->header.step);
}

/* K&R call keeps a0 undisturbed; the callee ignores its mode argument. */

/* func_8019DE54 */
MATCH void Actor_DebrisBurstStart(void) {
    s32    i;
    u8     index;
    Actor* work;

    for (i = 0; i < 10; i++) {
        index = Actor_FindFreeSpawned() & BYTE_MASK;
        if (index != GAME_NONE) {
            g_SpawnedActors[index].header.flags = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[index].type         = 0x34;
            g_SpawnedActors[index].header.step  = 2;
            g_SpawnedActors[index].area_slot    = i;
            work                                = SELF(Actor);
            COORD3_COPY(g_SpawnedActors[index].pos, work->pos);
        }
    }
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 12));
    if (SELF(Actor)->param.value != 0) {
        g_AreaCameraRefreshCount = 3;
        g_AreaCameraOffsetZ      = (g_AreaCameraOffsetZ - 0x80);
        SELF(Actor)->header.step = (SELF(Actor)->header.step + 1);
        return;
    }
    Actor_Clear();
}

/* func_8019DF8C */
MATCH void Actor_DebrisBurstEnd(void) {
    g_AreaCameraOffsetZ = 0;
    Actor_Clear();
}

/* func_8019DFB4 */
MATCH void Actor_DebrisPieceStart(void) {
    s32    jitter;
    s32    step_x;
    s32    step_y;
    s32    value;
    s32    cue_id;
    s32    index;
    u16    world_id;
    u8     active;
    u16    counter;
    Actor* work_a;
    Actor* work_b;
    Actor* work_c;
    Actor* work_d;
    Actor* work_e;
    Actor* work_f;
    Actor* work_g;

    world_id = g_GameArea.area_id;
    index    = 8;
scan_loop:
    if (s_AreaSEIds[index] != world_id) {
        index -= 1;
        if (index >= 0) {
            goto scan_loop; /* keep scanning while the id does not match */
        }
    }
    cue_id = 0x212;
    if (index < 0) {
        cue_id = 0x1B;
    }
    if (Area_SceneSelectRecord(cue_id) & BYTE_MASK) {
        Actor_Clear();
        return;
    }
    jitter                    = rand();
    work_a                    = SELF(Actor);
    counter                   = COORD_INT(work_a->pos.z);
    work_a->active_flags      = 0;
    work_b                    = SELF(Actor);
    COORD_FRAC(work_a->pos.z) = 0;
    COORD_INT(work_a->pos.z)  = (u16)(counter + (jitter & 0x7F));
    work_b->mirror            = 0;
    work_c                    = SELF(Actor);
    work_c->rotation          = (u8)(work_c->rotation + 1);
    SELF(Actor)->scale_flag   = 0;
    step_x                    = RANDOM_MASK(0x7FFF);
    work_d                    = SELF(Actor);
    work_d->pos.x.fixed += step_x;
    step_y        = rand();
    work_e        = SELF(Actor);
    work_e->vel.z = 0xFFF80000;
    work_e->pos.y.fixed += (step_y & 0x7FFF);
    SELF(Actor)->vel.x = (s32)RANDOM_MASK(0xFFF);
    value              = RANDOM_MASK(0xFFF);
    work_f             = SELF(Actor);
    work_f->vel.y      = value;
    if (work_f->vel.x >= 2049) {
        active = 1;
    } else if (value >= 0x801) {
        work_f->mirror = 1;
        active         = 1;
    } else {
        active = 0;
    }
    Script_Select(active);
    ACTOR_CLEAR_TINT();
    SELF(Actor)->timer   = 16;
    SELF(Actor)->counter = 8;
    work_g               = SELF(Actor);
    work_g->header.step  = (u8)(work_g->header.step + 1);
}

/* func_8019E1A0 */
MATCH void Actor_DebrisPieceFly(void) {
    u8     scene_timer;
    u8     step_timer;
    Actor* work;
    Actor* record;

    work = SELF(Actor);
    work->pos.x.fixed += work->vel.x;
    work->pos.y.fixed += work->vel.y;
    work->pos.z.fixed += work->vel.z;
    Script_AnimStepLoop();
    record      = SELF(Actor);
    scene_timer = record->timer;
    if (scene_timer != 0) {
        record->timer = (u8)(scene_timer - 1);
        Area_SetDrawMode();
        return;
    }
    step_timer = record->counter;
    if (step_timer != 0) {
        record->counter = (u8)(step_timer - 1);
        if (g_FrameCount & 0x1) {
            Area_SetDrawMode();
        }
    } else {
        Actor_Clear();
    }
}

/* func_8019E264 */
MATCH void Actor_DebrisHopUpdate(void) {
    SYS_DISPATCH_BYTE(g_ActorDebrisHopStepHandlers, SELF(Actor)->header.step);
}

/* func_8019E2A8 */
MATCH void Actor_DebrisHopStart(void) {
    Actor* work;
    Actor* state;
    Actor* other;
    Actor* flags;

    Area_SceneSelectRecord(0x18);
    SELF(Actor)->active_flags = 0;
    SELF(Actor)->mirror       = 0;
    work                      = SELF(Actor);
    work->rotation            = (work->rotation + 1);
    SELF(Actor)->scale_flag   = 0;
    state                     = SELF(Actor);
    state->tint.delta.r       = 0;
    other                     = SELF(Actor);
    state->vel.z              = 64;
    state->gravity            = -8;
    other->tint.delta.g       = 0;
    SELF(Actor)->tint.delta.b = 0;
    Script_Select(8);
    flags              = SELF(Actor);
    flags->header.step = (flags->header.step + 1);
}

/* func_8019E36C */
MATCH void Actor_DebrisHopFall(void) {
    s32 add;
    s16 dist;
    s16 limit;

    add                = SELF(Actor)->vel.z + SELF(Actor)->gravity;
    SELF(Actor)->vel.z = add;
    COORD_INT(SELF(Actor)->pos.z) += add;
    Script_AnimStepLoop();
    dist  = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    limit = COORD_INT(SELF(Actor)->pos.z);
    if (dist >= limit) {
        Actor_Clear();
        return;
    }
    if ((dist + 256 < limit) || (g_FrameCount & 0x1)) {
        Area_SetDrawMode();
    }
}

/* func_8019E424 */
MATCH void Actor_DebrisRainUpdate(void) {
    SYS_DISPATCH_BYTE(g_ActorDebrisRainStepHandlers, SELF(Actor)->header.step);
}

/* func_8019E468 */
MATCH void Actor_DebrisRainStart(void) {
    SELF(Actor)->timer   = 0;
    SELF(Actor)->counter = 5;
    SELF(Actor)->header.step++;
}

/* func_8019E4A8 */
MATCH void Actor_DebrisRainSpawn(void) {
    Actor* work;
    u8     index;

    SELF(Actor)->timer += 1;
    work = SELF(Actor);
    if (work->timer == 4) {
        work->timer = 0;
        index       = Actor_FindFreeSpawned();
        if (index != GAME_NONE) {
            g_SpawnedActors[index].header.flags = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[index].type         = ACCESSORY_COUNT;
            g_SpawnedActors[index].header.mode  = 2;
            g_SpawnedActors[index].header.step  = 2;
            work                                = SELF(Actor);
            COORD3_COPY(g_SpawnedActors[index].pos, work->pos);
        }
        SELF(Actor)->counter -= 1;
        if (SELF(Actor)->counter == 0) {
            Actor_Clear();
        }
    }
}

/* func_8019E5D4 */
MATCH void Actor_DebrisRainPieceStart(void) {
    s32 value;
    u8  sel;

    Area_SceneSelectRecord(0x18);

    SELF(Actor)->active_flags = 0;
    SELF(Actor)->mirror       = 0;
    SELF(Actor)->rotation++;
    SELF(Actor)->scale_flag = 0;

    value = rand();
    {
        Actor* coord = SELF(Actor);
        coord->pos.x.fixed += value & HALF_MASK;
    }
    value = rand();
    {
        Actor* record   = SELF(Actor);
        record->gravity = -8;
        record->vel.z   = 0;
        record->pos.y.fixed += value & HALF_MASK;
    }
    value = RANDOM_MASK(3);

    if (value >= 0) {
        sel = value;
        if (value >= 3) {
            sel = 2;
        }
    } else {
        sel = 0;
    }

    ACTOR_CLEAR_TINT();
    Script_Select(sel + 0xB);
    SELF(Actor)->header.step++;
}

/* func_8019E6F8 */
MATCH void Actor_DebrisRainPieceFall(void) {
    Actor* work;
    s32    vel_z;

    Script_AnimStepLoop();
    work        = SELF(Actor);
    vel_z       = work->vel.z + work->gravity;
    work->vel.z = vel_z;
    COORD_INT(work->pos.z) += vel_z;
    if (Area_HeightSample(work->pos.x.fixed, work->pos.y.fixed) >= (s16)COORD_INT(work->pos.z)) {
        Actor_Clear();
        return;
    }
    Area_SetDrawMode();
}

/* func_8019E780 */
MATCH void Actor_DebrisFallUpdate(void) {
    SYS_DISPATCH_BYTE(g_ActorDebrisFallStepHandlers, SELF(Actor)->header.step);
}

/* func_8019E7C4 */
MATCH void Actor_DebrisFallStart(void) {
    Actor* work;
    Actor* other;

    Area_SceneSelectRecord(0x18);

    SELF(Actor)->active_flags = 0;
    SELF(Actor)->mirror       = 0;
    SELF(Actor)->rotation     = (SELF(Actor)->rotation + 1);
    SELF(Actor)->scale_flag   = 0;

    work              = SELF(Actor);
    work->tint.rgb.r  = 0;
    other             = SELF(Actor);
    work->vel.z       = 0;
    work->gravity     = -8;
    other->tint.rgb.g = 0;

    SELF(Actor)->tint.rgb.b = 0;
    Script_Select(9);

    SELF(Actor)->header.step = (SELF(Actor)->header.step + 1);
}

/* func_8019E884 */
MATCH void Actor_DebrisFallDrop(void) {
    Actor* work;
    s32    add;
    s16    dist;

    add                = SELF(Actor)->vel.z + SELF(Actor)->gravity;
    SELF(Actor)->vel.z = add;
    COORD_INT(SELF(Actor)->pos.z) += add;
    Script_AnimStepLoop();
    work = SELF(Actor);
    dist = Area_HeightSample(work->pos.x.fixed, work->pos.y.fixed);
    if (COORD_INT(work->pos.z) < dist) {
        Actor_Clear();
        return;
    }
    Area_SetDrawMode();
}

/* func_8019E918 */
MATCH void Actor_DebrisDriftRun(void) {
    SYS_DISPATCH_BYTE(g_ActorDebrisDriftStepHandlers, SELF(Actor)->header.step);
}

/* func_8019E95C */
MATCH void Actor_DebrisDriftStart(void) {
    Actor* work;
    Actor* other;

    if ((u8)Area_SceneSelectRecord(0x46) != 0) {
        Actor_Clear();
        return;
    }

    SELF(Actor)->draw_layer   = (SELF(Actor)->draw_layer + 1);
    SELF(Actor)->mirror       = 0;
    SELF(Actor)->active_flags = 0;
    SELF(Actor)->rotation     = (SELF(Actor)->rotation + 1);
    SELF(Actor)->scale_flag   = 1;

    work                    = SELF(Actor);
    work->tint.rgb.r        = 0;
    other                   = SELF(Actor);
    work->vel.y             = -0x2000;
    work->vel.x             = 0;
    work->vel.z             = 64;
    other->tint.rgb.g       = 0;
    SELF(Actor)->tint.rgb.b = 0;
    Script_Select(0);
    SELF(Actor)->header.step = (SELF(Actor)->header.step + 1);
}

/* func_8019EA60 */
MATCH void Actor_DebrisDriftMove(void) {
    SELF(Actor)->pos.x.fixed += SELF(Actor)->vel.x;
    SELF(Actor)->pos.y.fixed += SELF(Actor)->vel.y;
    COORD_INT(SELF(Actor)->pos.z) += SELF(Actor)->vel.z;
    if ((SELF(Actor)->header.flags & ACTOR_FLAG_OFFSCREEN) != 0) {
        Actor_Clear();
        return;
    }
    Area_SetDrawMode();
}

/* func_8019EAD4 */
MATCH void Actor_DebrisEnd(void) {
    Actor_Clear();
}

/* Merged from actor_facing_probe.c */
/* The facing probe and the actors that read the facing step offsets. */

static u8 Actor_FacingCheckHit(void);

/* func_8019EAF4 */
MATCH void Actor_FacingCheckRun(void) {
    SYS_DISPATCH_BYTE(g_ActorFacingCheckModeHandlers, SELF(Actor)->header.mode);
}

/* func_8019EB38 */
MATCH void Actor_FacingCheckStart(void) {
    Actor* work;
    Actor* flags;
    Actor* state;
    s32    step;

    SELF(Actor)->direction = (u8)g_Game.members[0].facing;
    work                   = SELF(Actor);
    work->pos.x.fixed      = g_Game.members[0].pos.x.fixed + g_FacingStepOffsets[work->direction].x;
    work->pos.y.fixed      = g_Game.members[0].pos.y.fixed + g_FacingStepOffsets[work->direction].y;
    COORD_INT(work->pos.z) = (s16)((u16)COORD_INT(g_Game.members[0].pos.z) + 0xC0);
    work->vel.x            = g_FacingOffsets[work->direction].x * 0x10;
    step                   = g_FacingOffsets[work->direction].y * 0x10;
    work->counter          = 0xE;
    flags                  = SELF(Actor);
    work->vel.y            = step;
    flags->param.value     = 0;
    state                  = SELF(Actor);
    state->header.mode     = (u8)(state->header.mode + 1);
}

/* func_8019EC20 */
MATCH void Actor_FacingCheckMove(void) {
    Actor* work;

    work = SELF(Actor);
    work->pos.x.fixed += work->vel.x;
    work->pos.y.fixed += work->vel.y;
    if (Port_MapGridCell(AREA_MAP_GRID, COORD_INT(work->pos.x), COORD_INT(work->pos.y), AREA_MAP_BUNDLE->width,
                         AREA_MAP_BUNDLE->height) != 0) {
        if (Actor_FacingCheckHit()) {
            Actor_CopyLeaderSprite();
            SELF(Actor)->clut_select = g_Game.members[0].clut_select;
            Script_Select(0x4A);
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 14));
            SELF(Actor)->header.mode++;
            return;
        }
        if (--SELF(Actor)->counter != 0) {
            return;
        }
    }
    Actor_Clear();
}

/* func_8019ED40 */
MATCH void Actor_FacingCheckHitRun(void) {
    if (g_SysThreads[0].tail.game_entry.request != GAME_REQUEST_IDLE) {
        if (SELF(Actor)->param.value == 0u) {
            return;
        }
        if (Script_AnimStepOnce() != 0u) {
            SELF(Actor)->param.value = 1;
        }
        if (SELF(Actor)->param.value != 2u) {
            return;
        }
    } else if ((Script_AnimStepOnce() != 0u) || (SELF(Actor)->param.value != 0u)) {
        Actor_Clear();
        return;
    }
    Area_SetDrawMode();
}

/* func_8019EE10 */
MATCH void Actor_CopyLeaderSprite(void) {
    Actor* work;
    Actor* next;

    SELF(Actor)->active_flags   = 1;
    SELF(Actor)->script_section = g_Game.members[0].script_section.value;
    SELF(Actor)->palette_8bit   = PALETTE_TYPE_CELLS_2;
    SELF(Actor)->sprite_section = g_Game.members[0].linked;
    SELF(Actor)->rotation       = 1;
    SELF(Actor)->draw_layer     = g_Game.members[0].draw_layer;
    /* The work pointer cell is re-read once per store; the second read is kept in its own local so both reads stay in the original load-then-store order. */
    work                        = SELF(Actor);
    work->sheet_page            = 0x1D;
    next                        = SELF(Actor);
    work->voice_flags.raw       = 0;
    next->sheet_row             = 0;
    ACTOR_CLEAR_TINT();
    SELF(Actor)->tint.rgb.flags = 0;
    SELF(Actor)->scale_flag     = 0;
}

/* func_8019EEE4 */
MATCH static u8 Actor_FacingCheckHit(void) {
    s16 distance;
    s8  slot;
    u8  found;
    u32 roll;
    s32 index;

    found    = 0;
    distance = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    slot     = Actor_FindInRange(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 0);
    if (slot != -1) {
        g_Actors[slot].interaction_flags |= ACTOR_INTERACTION_PENDING;
        return true;
    }
    if (COORD_INT(g_Game.members[0].pos.z) - distance >= 129) {
        return false;
    }
    if (distance - COORD_INT(g_Game.members[0].pos.z) >= 257) {
        return true;
    }
    if ((Area_CellGetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y)) & BYTE_MASK) == 0x11) {
        return true;
    }
    if ((Area_CellGetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y)) & BYTE_MASK) == 0xFD) {
        found = 1;
        Area_CellClear(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y));
    }
    if ((COORD_FRAC(SELF(Actor)->pos.x) != 0) && !found) {
        if ((Area_CellGetCode((s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1), COORD_INT(SELF(Actor)->pos.y)) &
             BYTE_MASK) == 0xFD) {
            found = 1;
            Area_CellClear((s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1), COORD_INT(SELF(Actor)->pos.y));
        }
    }
    if ((COORD_FRAC(SELF(Actor)->pos.y) != 0) && !found &&
        ((Area_CellGetCode(COORD_INT(SELF(Actor)->pos.x), (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1)) & BYTE_MASK) ==
         0xFD)) {
        found = 1;
        Area_CellClear(COORD_INT(SELF(Actor)->pos.x), (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1));
    }
    if ((COORD_FRAC(SELF(Actor)->pos.x) != 0) && (COORD_FRAC(SELF(Actor)->pos.y) != 0) && !found) {
        if ((Area_CellGetCode((s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1),
                              (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1)) &
             BYTE_MASK) == 0xFD) {
            found = 1;
            Area_CellClear((s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1),
                           (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1));
        }
    }
    if (found) {
        roll = RANDOM_MASK(0xF);
        if (roll >= 0xD) {
            SELF(Actor)->param.value = 2;
            if (roll == 0xF) {
                Game_RewardZenny(HOOK_VALUE(HOOK_REWARD_ZENNY, 0xA, SOURCE_PICKUP));
            } else {
                Game_RewardZenny(HOOK_VALUE(HOOK_REWARD_ZENNY, 5, SOURCE_PICKUP));
            }
            index = (s8)Actor_FindFreeSpawned();
            if (index != -1) {
                g_SpawnedActors[index].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[index].type         = 0x34;
                g_SpawnedActors[index].header.mode  = 1;
                g_SpawnedActors[index].pos.x.fixed  = SELF(Actor)->pos.x.fixed;
                g_SpawnedActors[index].pos.y.fixed  = SELF(Actor)->pos.y.fixed;
                COORD_INT(g_SpawnedActors[index].pos.z) =
                    Area_HeightSample(g_SpawnedActors[index].pos.x.fixed, g_SpawnedActors[index].pos.y.fixed) + 0x100;
                g_SpawnedActors[index].link = 0;
            }
            g_Game.members[0].fade.vars = 1;
        } else {
            SELF(Actor)->param.value = 0;
        }
        return true;
    }
    return false;
}

/* Merged from actor_value_popup.c */
/* The value popup digits, the shatter start and run, and the task mode run. */

static void Actor_DrawValueDigits(s16 x, s16 y, u8 unused, u8 palette);

/* func_8019F2CC */
MATCH void Actor_ValuePopupRun(void) {
    SYS_DISPATCH_BYTE(g_ActorValuePopupModeHandlers, SELF(Actor)->header.mode);
}

/* func_8019F310 */
MATCH void Actor_ValuePopupStart(void) {
    u8 alt;

    alt                            = g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP;
    COORD_FRAC(SELF(Actor)->pos.y) = 0;
    if (alt) {
        COORD_INT(SELF(Actor)->pos.y) = -0xA;
    } else {
        COORD_INT(SELF(Actor)->pos.y) = -0x14;
    }
    SELF(Actor)->vel.y      = TO_COORD(2);
    SELF(Actor)->draw_layer = 3;
    SELF(Actor)->timer      = 6;
    SELF(Actor)->header.mode++;
}

/* func_8019F384 */
MATCH void Actor_ValuePopupHold(void) {
    s32 offset;

    SELF(Actor)->timer -= 1;
    offset = SELF(Actor)->param.party_index * sizeof(PartyMember);
    Actor_DrawValueDigits(
        *(s16*)(((u8*)&g_Game.members[0].screen_x) + offset),
        (s16)(*(u16*)(((u8*)&g_Game.members[0].screen_y) + offset) + (u16)COORD_INT(SELF(Actor)->pos.y)),
        SELF(Actor)->vars[3], SELF(Actor)->clut_select);
    if (SELF(Actor)->timer == 0) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_8019F430 */
MATCH void Actor_ValuePopupFall(void) {
    s32    height_offset;
    s32    step;
    Actor* record;
    Actor* slot;
    Actor* work;

    record = SELF(Actor);
    step   = record->vel.y + 0x14000;
    record->pos.y.fixed += step;
    record->vel.y = step;
    if (COORD_INT(record->pos.y) >= 0) {
        record->timer     = 6;
        work              = SELF(Actor);
        record->vel.y     = (s32)-record->vel.y;
        work->header.mode = (u8)(work->header.mode + 1);
    }
    slot          = SELF(Actor);
    height_offset = slot->param.party_index * sizeof(PartyMember);
    Actor_DrawValueDigits(
        *(s16*)((u8*)((u8*)&g_Game.members[0].screen_x) + height_offset),
        (s16)(*(u16*)((u8*)((u8*)&g_Game.members[0].screen_y) + height_offset) + (u16)COORD_INT(slot->pos.y)),
        slot->vars[3], slot->clut_select);
}

/* func_8019F4F8 */
MATCH void Actor_ValuePopupBounce(void) {
    u8  timer;
    s32 step;
    s32 active;
    s32 route_offset;

    timer = SELF(Actor)->timer;
    if (timer != 0) {
        timer--;
        SELF(Actor)->timer = timer;
        step               = SELF(Actor)->vel.y + 0x14000;
        active             = (s32)(g_FrameCount & 0x1u);
        SELF(Actor)->pos.y.fixed += step;
        SELF(Actor)->vel.y = step;
        if (active != 0) {
            route_offset = (s32)SELF(Actor)->param.party_index * sizeof(PartyMember);
            Actor_DrawValueDigits(
                *(s16*)(((u8*)&g_Game.members[0].screen_x) + route_offset),
                (s16)(*(u16*)(((u8*)&g_Game.members[0].screen_y) + route_offset) + (u16)COORD_INT(SELF(Actor)->pos.y)),
                SELF(Actor)->vars[3], SELF(Actor)->clut_select);
        }
    } else {
        Actor_Clear();
    }
}

/* Draws the formatted work-record byte as 8x8 digit sprites starting at (x, y). */
/* func_8019F5B8 */
MATCH static void Actor_DrawValueDigits(s16 x, s16 y, u8 unused, u8 palette) {
    SPRT* sprt;
    s32   index;
    s32   next;
    u8    ch;

    index = 0;
    TEXT_Format(g_UITextFormatBuffer, g_ActorValueDigitsFormat, SELF(Actor)->vars[3]);
    GFX_ADD_LAYER_DRAW_MODE(SELF(Actor)->draw_layer,
                            getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    do {
        ch = g_UITextFormatBuffer[index & BYTE_MASK];
        if (ch != ' ') {
            g_UITextFormatBuffer[index & BYTE_MASK] = ch - '0';
            sprt                                    = GFX_CURSOR(SPRT);
            setClut(sprt, palette * 16, STAGE_PALETTE_Y);
            PSX_SET_NEUTRAL_RGB(sprt);
            setXY0(sprt, x, y);
            setUV0(sprt, g_UITextFormatBuffer[index & BYTE_MASK] * 8 - 80, 208);
            setWH(sprt, 8, 8);
            SetSprt(sprt);
            GFX_AddPrim(SELF(Actor)->draw_layer, sizeof(SPRT));
        }
        x += 8;
        next  = index + 1;
        index = next;
    } while (g_UITextFormatBuffer[next & BYTE_MASK] != STRING_END);
}

/* func_8019F75C */
/* Copies the actor's model, builds its shards and starts the dust with a 16-frame timer. */
/* func_8019F75C */
MATCH void Actor_ShatterStart(void) {
    /* FAKE: unused frame, 8 bytes. */
    FAKE_STACK_PADS(u8, 8);
    u8* dest;
    s32 index;
    s32 limit;

    dest  = MEM_PTR(u8, BATTLE_SCRIPT_TABLE);
    limit = *SELF(Actor)->range_54.table * 0x28;
    index = 0;
    if (limit > 0) {
        do {
            *dest = *SELF(Actor)->script;
            SELF(Actor)->script += 1;
            index += 1;
            dest += 1;
        } while (index < limit);
    }
    SELF(Actor)->script = MEM_PTR(u8, BATTLE_SCRIPT_TABLE);
    Actor_ShatterBuildShards();
    Actor_ShatterStartDust();
    SELF(Actor)->timer = 16;
}

/* func_8019F818 */
/* Spins the shards and runs the dust of a broken actor. */
/* func_8019F818 */
MATCH void Actor_ShatterRun(Actor* actor) {
    Actor_ShatterSpinShards();
    Actor_ShatterRunDust();
}

/* The battle slot byte views are volatile so the selection loop keeps the per-byte symbol addressing instead of a strength-reduced pointer. */

/* func_8019F840 */
MATCH void Actor_ResumePartyFromLift(void) {
    s32 i;
    s32 offset;
    /* FAKE: unused frame, 8 bytes. */
    FAKE_STACK_PADS(u8, 8);

    if (!(g_Game.walk_flags & AREA_WALK_LEADER_SWITCH_ACTIVE)) {
        if (LOHU(g_GameArea.area_id) == AREA_ID_PLANT) {
            func_801F2DCC();
        } else if (LOHU(g_GameArea.area_id) == AREA_ID_HIDDEN_FACTORY_ENTRANCE) {
            func_801F41D8();
        } else if (LOHU(g_GameArea.area_id) == AREA_ID_HIDDEN_FACTORY_ROOMS) {
            Area_FactoryTriggerWalkSync();
        } else if (LOHU(g_GameArea.area_id) == AREA_ID_MYRIA_STATION_HEAL) {
            func_801F3628();
        } else if (LOHU(g_GameArea.area_id) == AREA_ID_MYRIA_STATION_PLANT_ROOM) {
            Area_TriggerWalkSync();
        }
        if ((s16)g_Game.party_size > 0) {
            i      = 0;
            offset = 0;
            do {
                if ((SELF(Actor)->param.value >> ShiftMask(i)) & 0x1) {
                    g_PartyLeaderMode[offset] = 1;
                    if (i != 0) {
                        g_PartyLeaderStep[offset] = 1;
                    } else {
                        g_PartyLeaderStep[offset] = 2;
                    }
                    g_PartyLeaderSubStep[offset] = 0;
                    g_PartyLeaderPick[offset]    = 0;
                }
                i++;
                offset = i * sizeof(PartyMember);
            } while (i < g_PartySize);
        }
    }
}

/* func_8019F98C */
MATCH void Actor_DispatchTaskMode(void) {
    SYS_DISPATCH_BYTE(g_TaskModeHandlers, SELF(Actor)->header.mode);
}

/* func_8019F9D0 */
MATCH void Actor_SelectModeFromParam(void) {
    SELF(Actor)->header.mode = SELF(Actor)->param.value;
    ACTOR_CLEAR_STEP();
    SELF(Actor)->vars[0] = 0;
    SELF(Actor)->vars[1] = 0;
    SELF(Actor)->timer   = 0;
}
