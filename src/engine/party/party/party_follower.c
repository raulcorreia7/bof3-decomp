/* The follower run and its helpers. */
#include "engine/game/00/game_00.h"

/* func_801BBE48 */
/* Runs a follower's frame: the per-frame helper, then the mode handler. */
MATCH void Party_RunFollower(void) {
    func_801C3154();
    g_PartyFollowerModeHandlers[SELF(Actor)->header.mode]();
}

/* func_801BBE98 */
MATCH void Party_FollowerStart(void) {
    Actor* work;
    Actor* work2;
    /* FAKE: post-call reload must land in a0 for the retail schedule. */
    FAKE_REG(Actor*, ptr, "a0");
    s16 ret;

    Actor_ClearVelocity();

    work                = SELF(Actor);
    work->work[3]       = work->work[2] - 1;
    work2               = SELF(Actor);
    work->unk_18        = 0;
    work->unk_1C        = 0;
    work->gravity       = 0;
    work2->option_flags = 0;

    work2 = SELF(Actor);
    ret   = Area_HeightRead(work2->pos.x.fixed, work2->pos.y.fixed);

    work                          = SELF(Actor);
    work->tint.bytes.rgb.r        = 0;
    ptr                           = SELF(Actor);
    COORD_INT(work->pos.z)        = ret;
    ptr->tint.bytes.rgb.g         = 0;
    SELF(Actor)->tint.bytes.rgb.b = 0;
    SELF(Actor)->tint.bytes.flags = 2;

    g_Game.current->u.field.counter.value = 3;
    g_Game.current->u.field.mode.value    = 0;
    g_Game.current->u.field.step.value    = 0;

    Script_Select(SELF(Actor)->direction);

    work = SELF(Actor);
    work->header.mode++;
    ACTOR_CLEAR_STEP();
}

/* func_801BBFB4 */
MATCH void Party_FollowerRun(void) {
    Callback handler = g_PartyFollowerStepHandlers[SELF(Actor)->header.step];
    handler();
    Script_AnimStepLoop();
}

/* func_801BC000 */
MATCH void Party_FollowerWalk(void) {
    s32    tmp0;
    s32    not_zero;
    s32    bit;
    s32    tmp1;
    s32    tmp2;
    s32    val0;
    u8     ret;
    u8     tmp3;
    u8     tmp4;
    Actor* tmp5;
    Actor* tmp6;
    Actor* tmp7;
    Actor* tmp8;
    Actor* tmp9;
    Actor* tmp10;
    Actor* tmp11;
    Actor* tmp12;

    tmp5 = SELF(Actor);
    if (g_GameStateIndex == GAME_REQUEST_SCENE_CAMERA) {
        tmp5->header.mode = 0xE;
        goto block_26;
    }
    if (g_Game.walk_flags & AREA_WALK_TRANSITION) {
        tmp5->header.mode        = 5;
        SELF(Actor)->header.step = 0;
        tmp9                     = SELF(Actor);
        tmp9->param.unk_0B       = 0;
        return;
    }
    bit = g_Game.walk_flags & AREA_WALK_LEADER_SWITCH_ACTIVE;
    if (!bit && !(g_Game.walk_flags & AREA_WALK_MENU_ACTIVE)) {
        ret = Party_TestFloorDamageHeavy(1) & BYTE_MASK;
        if (ret != 0) {
            return;
        }
        ret = Party_TestFloorDamageMedium(1) & BYTE_MASK;
        if (ret != 0) {
            return;
        }
        {
            {
                if (*D_80145E91 == 0xA) {
                    Script_Request(SELF(Actor)->direction);
                    SELF(Actor)->header.mode = 7;
                    goto block_26;
                }
                if ((func_801BD938() & BYTE_MASK) == 0) {
                    tmp2 = func_801BC760() & BYTE_MASK;
                    if (tmp2 < 5) {
                        not_zero = tmp2 != 0;
                        if (not_zero) {
                            goto case_b;
                        }
                        if (tmp2 == 0) {
                            goto case_a;
                        }
                        return;
                    }
                    if (tmp2 == 6) {
                        goto case_6;
                    }
                    if (tmp2 < 6) {
                        goto case_5;
                    }
                    return;
                case_a:
                    if ((Area_GetActorFacingStepX() << 0x18) != 0) {
                        Script_Request(SELF(Actor)->direction);
                        goto block_26;
                    }
                    if (!(g_Characters[g_Game.current->character_index].status & STATUS_CONFUSED)) {
                        g_Game.current->u.field.step.value = 0;
                    }
                    Area_SetWalkVelocity();
                    func_801C4C48();
                    Script_Request((SELF(Actor)->direction + 8) & BYTE_MASK);
                    if (g_Game.current->chr.character_id == CHAR_ID_GARR) {
                        tmp10 = SELF(Actor);
                        tmp3  = tmp10->timer;
                        Area_HeightRead(tmp10->pos.x.fixed + (tmp10->vel.x * tmp3), tmp10->pos.y.fixed + (tmp10->vel.y * tmp3));
                    }
                    tmp11        = SELF(Actor);
                    tmp11->timer = (tmp11->timer - 1);
                    Actor_MovementUpdate();
                    g_Game.current->u.field.mode.value = 1;
                    tmp6                               = SELF(Actor);
                    tmp6->header.step                  = 1;
                    return;
                case_b:
                    Actor_ClearVelocity();
                    Script_Request(SELF(Actor)->direction);
                    g_Game.current->u.field.mode.value = 0;
                block_26:
                    tmp7              = SELF(Actor);
                    tmp7->header.step = 0;
                    return;
                case_5:
                    g_Game.current->u.field.counter.value = 3;
                    Script_Request(SELF(Actor)->direction);
                    g_Game.current->u.field.mode.value = 4;
                    SELF(Actor)->header.mode           = 2;
                    tmp8                               = SELF(Actor);
                    tmp8->header.step                  = PARTY_MOVE_STEP_JUMP;
                    return;
                case_6:
                    g_Game.current->u.field.counter.value = 3;
                    Script_Request(SELF(Actor)->direction);
                    g_Game.current->u.field.mode.value = 3;
                    SELF(Actor)->header.mode           = FIELD_TASK_MODE_CLIMB;
                    tmp12                              = SELF(Actor);
                    tmp4                               = tmp12->direction;
                    if ((tmp4 == FACING_UP) || (tmp4 == FACING_LEFT)) {
                        tmp12->header.step = 0;
                        return;
                    }
                    tmp12->header.step = 1;
                    return;
                }
                return;
            }
        }
    }
    return;
}
