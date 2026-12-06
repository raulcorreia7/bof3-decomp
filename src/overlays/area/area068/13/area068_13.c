/* area068: one source file; the bytes show no boundary inside this image. */
#include "area068_13.h"

/* Frames the lowering and raising phases last, picked at random by Well_Begin. */
u8 g_WellTimeLimits[WELL_TIME_LIMIT_COUNT] = {
    0x5F, 0x64, 0x69, 0x55, 0x50, 0x50, 0x5F, 0x64, 0x69, 0x55, 0x50, 0x4B, 0x5F, 0x64, 0x69, 0x69,
};

/* func_801F2C04 */
MATCH static s32 Area_UpdateMode_801F2C04(void) {
    SYS_DISPATCH_BYTE(D_801F3FF4, SELF(Actor)->header.mode);
}

MATCH void func_801F2C48(void) {
    void** scratchpad;
    Actor* work;

    scratchpad        = SP_PTR(void*, 0u);
    work              = scratchpad[0x44u / sizeof(void*)];
    work->timer       = 0xB4;
    work              = SELF(Actor);
    work->header.mode = 1;
}

MATCH void func_801F2C6C(void) {
    Actor* task;

    task = SELF(Actor);
    if (g_ScriptVars[1] != 0) {
        g_GameState = g_Game.members;
        SELF_SET(g_Game.members);
        g_Game.members[0].u.turn.command.target |= 0x40;
        Script_Select(0x6FU);
        g_Self = task;
        g_Game.members[0].fade.vars &= 0x11;
        task->header.mode = 2;
    }
}

/* Point the mode record and the work cell at the first party record, then once
 * the two scene flags line up run script 0x6E and hand the previous work row
 * back with its step set to 3. */
MATCH void func_801F2CF8(void) {
    Actor* actor;

    actor       = SELF(Actor);
    g_GameState = g_Game.members;
    SELF_SET(g_Game.members);
    if (D_80145EE8 == 0xC && D_80145EDA == 1) {
        Script_Select(0x6E);
        g_Self = actor;
        g_Game.members[0].fade.vars &= 0x11;
        actor->header.mode = 3;
    }
}

MATCH static void func_801F2D88(void) {
    g_ScriptVars[1]          = 0;
    SELF(Actor)->header.mode = 1;
}

/* func_801F2DA4 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunMode.inc.c"

/* func_801F2DE8 */
MATCH static void Well_Begin(void) {
    u8 pick;

    pick                     = RANDOM_MASK(WELL_TIME_LIMIT_MASK);
    g_WellLowerTimer         = g_WellTimeLimits[pick];
    g_WellRaiseTimer         = g_WellTimeLimits[pick];
    g_WellIdleFrames         = 0;
    g_WellSwishStep          = 0;
    g_WellSwishButtons       = 0;
    g_WellPressCount         = 0;
    g_WellLowerCount         = 0;
    SELF(Actor)->header.mode = WELL_MODE_LOWER_READY;
}

/* func_801F2E68 */
MATCH static void Well_LowerReady(void) {
    WELL_TICK_LOWER(WELL_CUE_LOWER_END_READY, WELL_MODE_LOWER_COUNT, WELL_MODE_LOWER_READY);
}

/* func_801F2F1C */
MATCH static void Area_DoNothing(void) {
}

/* func_801F2F24 */
MATCH static void Well_LowerCount(void) {
    Actor* work;
    u8     step;

    if (g_PadStates[0].pressed == PADRup) {
        g_WellPressCount++;
    }
    g_WellIdleFrames++;
    if (g_WellIdleFrames >= WELL_IDLE_FRAMES_MAX) {
        work = SELF(Actor);
        step = WELL_MODE_FAIL;
    } else {
        work = SELF(Actor);
        step = WELL_MODE_LOWER_REPEAT;
    }
    work->header.mode = step;
}

/* func_801F2F98 */
MATCH static void Well_LowerRepeat(void) {
    WELL_TICK_LOWER(WELL_CUE_LOWER_END_REPEAT, WELL_MODE_LOWER_READY, WELL_MODE_LOWER_COUNT);
}

/* func_801F304C */
MATCH static void Area_DoNothing_801F304C(void) {
}

/* func_801F3054 */
MATCH static void Area_DoNothing_801F3054(void) {
}

/* func_801F305C */
MATCH static void Area_DoNothing_801F305C(void) {
}

/* func_801F3064 */
MATCH static void Area_DoNothing_801F3064(void) {
}

/* func_801F306C */
MATCH static void Area_DoNothing_801F306C(void) {
}

/* func_801F3074 */
MATCH static void Well_EndLowering(void) {
    if (g_WellLowerCount == 0) {
        SELF(Actor)->header.mode = WELL_MODE_FAIL;
    } else {
        g_WellIdleFrames         = 0;
        SELF(Actor)->header.mode = WELL_MODE_SWISH_INPUT;
    }
}

/* func_801F30B0 */
MATCH static void Well_ReadSwishInput(void) {
    Actor* work;
    u16*   input;

    if (g_PadStates[0].pressed == PADLup || g_PadStates[0].pressed == PADLdown || g_PadStates[0].pressed == PADLright || g_PadStates[0].pressed == PADLleft ||
        g_PadStates[0].pressed == (PADLup | PADLright) || g_PadStates[0].pressed == (PADLdown | PADLright) || g_PadStates[0].pressed == (PADLup | PADLleft) ||
        g_PadStates[0].pressed == (PADLdown | PADLleft)) {
        input              = &g_PadStates[0].pressed;
        g_WellSwishButtons = *input;
        SND_SEPlay(WELL_CUE_SWISH);
        switch (*input) {
            case PADLup:
            case (PADLup | PADLright):
                work        = SELF(Actor);
                g_GameState = g_Game.members;
                SELF_SET(g_Game.members);
                g_Game.members[0].pos.y.fixed -= 0x800;
                g_Self = work;
                break;
            case PADLright:
            case (PADLdown | PADLright):
                work        = SELF(Actor);
                g_GameState = g_Game.members;
                SELF_SET(g_Game.members);
                g_Game.members[0].pos.x.fixed += 0x800;
                g_Self = work;
                break;
            case PADLdown:
            case (PADLleft | PADLdown):
                work        = SELF(Actor);
                g_GameState = g_Game.members;
                SELF_SET(g_Game.members);
                g_Game.members[0].pos.y.fixed += 0x800;
                g_Self = work;
                break;
            case PADLleft:
            case (PADLleft | PADLup):
                work        = SELF(Actor);
                g_GameState = g_Game.members;
                SELF_SET(g_Game.members);
                g_Game.members[0].pos.x.fixed -= 0x800;
                g_Self = work;
                break;
        }
        SELF(Actor)->header.mode = WELL_MODE_SWISH_DELAY;
        SELF(Actor)->timer       = WELL_SWISH_DELAY_FRAMES;
    }
}

MATCH static void func_801F32CC(void) {
    Actor* work;
    u8     timer;

    work        = SELF(Actor);
    timer       = work->timer;
    work->timer = timer + 0xFF;
    if (timer == 0) {
        SELF(Actor)->header.mode = WELL_MODE_SWISH_STEP;
    }
}

/* func_801F3304 */
MATCH static void Well_StepSwish(void) {
    Actor* work;

    if (++g_WellSwishStep >= WELL_SWISH_STEPS) {
        work        = SELF(Actor);
        g_GameState = g_Game.members;
        SELF_SET(g_Game.members);
        g_Game.members[0].pos.y.fixed &= 0xFFFFF000;
        g_Game.members[0].pos.x.fixed &= 0xFFFFF000;
        g_Self            = work;
        work->header.mode = WELL_MODE_RAISE_BEGIN;
        g_WellPressCount  = 0;
        g_WellSwishStep   = 0;
    } else {
        switch (g_WellSwishButtons) {
            case PADLup:
            case (PADLup | PADLright):
                work        = SELF(Actor);
                g_GameState = g_Game.members;
                SELF_SET(g_Game.members);
                g_Game.members[0].pos.y.fixed += 0x800;
                g_Self = work;
                break;
            case PADLright:
            case (PADLdown | PADLright):
                work        = SELF(Actor);
                g_GameState = g_Game.members;
                SELF_SET(g_Game.members);
                g_Game.members[0].pos.x.fixed -= 0x800;
                g_Self = work;
                break;
            case PADLdown:
            case (PADLleft | PADLdown):
                work        = SELF(Actor);
                g_GameState = g_Game.members;
                SELF_SET(g_Game.members);
                g_Game.members[0].pos.y.fixed -= 0x800;
                g_Self = work;
                break;
            case PADLleft:
            case (PADLleft | PADLup):
                work        = SELF(Actor);
                g_GameState = g_Game.members;
                SELF_SET(g_Game.members);
                g_Game.members[0].pos.x.fixed += 0x800;
                g_Self = work;
                break;
        }
        SELF(Actor)->header.mode = WELL_MODE_SWISH_INPUT;
    }
}

/* func_801F3530 */
MATCH static void Area_DoNothing_801F3530(void) {
}

/* func_801F3538 */
MATCH static void Well_BeginRaise(void) {
    if (g_PadStates[0].pressed == PADRdown) {
        g_WellPressCount += 1;
        SELF(Actor)->header.mode = WELL_MODE_RAISE_READY;
    }
}

/* func_801F3578 */
MATCH static void Well_RaiseReady(void) {
    u8* counter;

    if (--g_WellRaiseTimer == 0) {
        SELF(Actor)->header.mode = WELL_MODE_RAISE_CHECK;
    } else if (g_PadStates[0].pressed == PADRdown) {
        g_WellIdleFrames = 0;
        g_WellPressCount += 1;
        SELF(Actor)->header.mode = WELL_MODE_RAISE_COUNT;
        counter                  = &g_ScriptVars[1];
        *counter += 1;
    } else if (++g_WellIdleFrames >= WELL_IDLE_FRAMES_MAX) {
        SELF(Actor)->header.mode = WELL_MODE_FAIL;
    } else {
        SELF(Actor)->header.mode = WELL_MODE_RAISE_READY;
    }
}

/* func_801F3658 */
MATCH static s32 Well_RaiseCount(void) {
    Actor* work;
    u8     step;

    if (g_PadStates[0].pressed == PADRdown) {
        g_WellPressCount++;
    }
    g_WellIdleFrames++;
    if (g_WellIdleFrames >= WELL_IDLE_FRAMES_MAX) {
        work = SELF(Actor);
        step = WELL_MODE_FAIL;
    } else {
        work = SELF(Actor);
        step = WELL_MODE_RAISE_REPEAT;
    }
    work->header.mode = step;
}

/* func_801F36CC */
MATCH static void Well_RaiseRepeat(void) {
    u8 timer;

    timer            = g_WellRaiseTimer - 1;
    g_WellRaiseTimer = timer;
    if (timer == 0) {
        g_WellRaiseTimer         = 0;
        SELF(Actor)->header.mode = WELL_MODE_RAISE_CHECK;
    } else if (g_PadStates[0].pressed == PADRdown) {
        g_WellIdleFrames = 0;
        g_WellPressCount++;
        SELF(Actor)->header.mode = WELL_MODE_RAISE_READY;
    } else {
        SELF(Actor)->header.mode = WELL_MODE_RAISE_COUNT;
    }
}

/* func_801F375C */
MATCH static void Area_DoNothing_801F375C(void) {
}

/* func_801F3764 */
MATCH static void Well_TestRaiseCount(void) {
    u16 lower;
    u16 raise;

    lower = g_WellLowerCount;
    raise = g_WellPressCount;
    if (raise >= lower - 1 && raise <= lower + 1) {
        g_WellIdleFrames         = 0;
        SELF(Actor)->header.mode = WELL_MODE_SUCCESS;
    } else {
        SELF(Actor)->header.mode = WELL_MODE_FAIL;
    }
}

/* func_801F37BC */
MATCH static void Well_EndPass(void) {
    g_ScriptVars[0]          = 0;
    g_ScenarioState.sub_step = 0xF;
    Actor_Clear();
}

/* func_801F37F0 */
MATCH static void Well_EndFail(void) {
    g_ScenarioState.sub_step = 8;
    Actor_Clear();
}

/* func_801F381C */
MATCH static void Area_AnswerPickMessageScript(void) {
    s8 state;

    state              = g_UIMessageChoice;
    g_UIMessageRequest = g_AreaAnswerScriptMessages[state];
    switch (state) {
        case 0:
            g_ScriptVars[0] = 0x14;
            break;
        case 1:
            g_ScriptVars[0] = 3;
            break;
        default:
            return;
    }
}

/* func_801F386C */
MATCH static void Area_AnswerPickMessageScript_801F386C(void) {
    s32 sel;
    u8  value;

    sel                = g_UIMessageChoice;
    g_UIMessageRequest = D_801F4D68[sel];
    switch (sel) {
        case 0:
            g_ScriptVars[0] = 0;
            break;
        case 1:
            value           = 0xFF;
            g_ScriptVars[0] = value;
            break;
        default:
            break;
    }
}

/* func_801F38C8 */
MATCH static void Area_AnswerMasterApprentice(void) {
    u16 message;

    if (g_UIMessageChoice == 0) {
        if ((Item_CountHeld(1) & BYTE_MASK) >= 15U) {
            g_UIMessageRequest = MSG_AREA068_MASTER_ACCEPT_APPRENTICE;
            return;
        }
        message = MSG_AREA068_MASTER_NEEDS_ITEM;
    } else {
        message = MSG_AREA068_MASTER_FAREWELL;
    }
    g_UIMessageRequest = message;
    g_MenuMasterStep   = MASTER_STEP_APPLY_MODE;
}

/* Area_RingSlotsStart */
MATCH static void Area_AnswerMasterSubStep3(void) {
    WORLD_END_ANSWER_MESSAGE(3);
}

/* Area_StepSceneModes */
MATCH static void Area_AnswerMasterSubStep5(void) {
    WORLD_END_ANSWER_MESSAGE(5);
}

/* func_801F3990 */
MATCH static void Area_AnswerMasterFarewell(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA068_MASTER_FAREWELL);
}

/* func_801F39D4 */
MATCH static void Area_AnswerMasterFarewell_801F39D4(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA068_MASTER_FAREWELL);
}

/* Area_ClaimPartySlot1Type4 */
/* Area_ClaimPartySlot1Type4 */
/* func_801F3A18 */
MATCH static void Area_ClaimPartySlot1Type4(void) {
    Area_ClaimPartyActor(1, D_801F4060, 4);
}

/* Area_ClaimPartySlot2Type4 */
/* Area_ClaimPartySlot2Type4 */
/* func_801F3A98 */
MATCH static void Area_ClaimPartySlot2Type4(void) {
    Area_ClaimPartyActor(2, D_801F4060, 4);
}

/* func_801F3B18 */
MATCH static void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(D_801F4DCC, SELF(Actor)->vars[1]);
}

MATCH void func_801F3B5C(void) {
    SELF(Actor)->counter = 0x10;
    SELF(Actor)->vars[1] = 1;
    g_Game.current->u.field.unk_122 -= 2;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SlideActorStep.inc.c"

MATCH static void func_801F3B9C(void) {
    AREA_SLIDE_ACTOR_STEP(D_801F4DCC);
}

/* func_801F3C2C */
MATCH static void Area_UpdateSubStep_801F3C2C(void) {
    SYS_DISPATCH_BYTE(D_801F4DE4, SELF(Actor)->vars[1]);
}

MATCH static void func_801F3C70(void) {
    SELF(Actor)->counter = 0x10;
    SELF(Actor)->vars[1] = 1;
    g_Game.current->u.field.unk_122 -= 2;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SlideActorStep.inc.c"

/* func_801F3CB0 */
/* func_801F3CB0 */
/* func_801F3CB0 */
MATCH void func_801F3CB0(void) {
    AREA_SLIDE_ACTOR_STEP(D_801F4DE4);
}

/* Area_ClaimPartySlot1Type1 */
/* Area_ClaimPartySlot1Type1 */
/* func_801F3D40 */
MATCH static void Area_ClaimPartySlot1Type1(void) {
    Area_ClaimPartyActor(1, D_801F406C, 1);
}

/* Area_ClaimPartySlot2Type1 */
/* Area_ClaimPartySlot2Type1 */
/* func_801F3DC0 */
MATCH static void Area_ClaimPartySlot2Type1(void) {
    Area_ClaimPartyActor(2, D_801F406C, 1);
}

/* func_801F3E40 */
MATCH static void Area_DoNothing_801F3E40(void) {
}

/* Area_ClaimPartySlot1Type3 */
/* Area_ClaimPartySlot1Type3 */
/* func_801F3E48 */
MATCH static void Area_ClaimPartySlot1Type3(void) {
    Area_ClaimPartyActor(1, D_801F406C, 3);
}

/* Area_ClaimPartySlot2Type3 */
/* Area_ClaimPartySlot2Type3 */
/* func_801F3EC8 */
MATCH static void Area_ClaimPartySlot2Type3(void) {
    Area_ClaimPartyActor(2, D_801F406C, 3);
}

MATCH static s32 func_801F3F48(void) {
    /* CLEANUP: the shift-and-subtract run is GCC's exact division of the pointer difference, so
     * the readable form is the actor index g_ScriptWorkRecord - g_Actors (the same as in
     * area059 func_801F2F34). */
    /* FAKE: the product needs the retail temporary registers. */
    FAKE_REG(s32, step, "v1");
    FAKE_REG(s32, part, "a0");
    s32    request;
    Actor* record1;
    Actor* record2;
    /* FAKE: pin carries the record row in a1 so the difference recycles
     * into it (subu a1,a1,v1). */
    FAKE_REG(Actor*, record, "a1");
    /* FAKE: pin carries the g_Actors row in v1; unpinned the address
     * materialization sinks and the schedule breaks. */
    FAKE_REG(s32, base, "v1");

    Game_SetScriptActive();
    record1              = g_ScriptWorkRecord;
    request              = 4;
    record1->header.mode = request;
    record2              = g_ScriptWorkRecord;
    record2->unk_77      = 5;
    record               = g_ScriptWorkRecord;
    base                 = (s32)g_Actors;
    record->unk_7E       = 0;
    AREA_WRITE_SCRIPT_RECORD_INDEX(record, base, part, step);
    step                        = 3;
    g_SceneEventState.mode      = request;
    g_SceneEventState.selection = step;
    return 0;
}

Callback D_801F3FF4[] = {
    func_801F2C48,
    func_801F2C6C,
    func_801F2CF8,
    func_801F2D88,
};

Callback g_AreaModeHandlers[] = {
    Well_Begin,
    Well_LowerReady,
    Area_DoNothing,
    Well_LowerCount,
    Well_LowerRepeat,
    Area_DoNothing_801F304C,
    Area_DoNothing_801F3054,
    Area_DoNothing_801F305C,
    Area_DoNothing_801F3064,
    Area_DoNothing_801F306C,
    Well_EndLowering,
    Well_ReadSwishInput,
    func_801F32CC,
    Well_StepSwish,
    Area_DoNothing_801F3530,
    Well_BeginRaise,
    Well_RaiseReady,
    (Callback)Well_RaiseCount,
    Well_RaiseRepeat,
    Area_DoNothing_801F375C,
    Well_TestRaiseCount,
    Well_EndPass,
    Well_EndFail,
};
