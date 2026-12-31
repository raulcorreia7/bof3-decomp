/* The area action runner: steps, rolls, finds, reactions and waits. */
#include "platform/bounds.h"
#include "engine/game/00/game_00.h"

PORT_HELPER static inline int AreaAction_HasScripts(void) {
    AreaLoad* area = (AreaLoad*)g_AreaLoads[g_GameArea.area_id];

    return area != NULL && area->area_scripts != NULL;
}

/* func_801ACE10 */
MATCH void AreaAction_Run(s32 step_index) {
    volatile Actor* work;
    s32             index;
    Callback        handler;

    work  = GAME_WORK_AREA_PTR;
    index = work->action_index & 0x7F;
    if (index != 127) {
        ReturnIfZero(AreaAction_HasScripts());
        handler = ((Callback*)((AreaLoad*)g_AreaLoads[g_GameArea.area_id])->area_scripts)[index];
    } else {
        handler = g_AreaActions[(s16)step_index];
    }
    ReturnIfNull(handler);
    PORT_EXPR(((AreaActionCallback)handler)(step_index, index), handler());
}

/* func_801ACE9C */
MATCH s32 Area_GetSceneActorDefId(s32 index) {
    return g_SceneActorDefs[(u16)index].id;
}

/* func_801ACEBC */
MATCH void AreaAction_UpdateSteps(void) {
    Actor*                 actor;
    AreaActionStepHandlers table;

    actor = SELF(Actor);
    table = g_AreaActionStepHandlers;
    SYS_DISPATCH_BYTE(table.steps, actor->vars[1]);
}

#include "engine/area/action/AreaAction_Roll.inc.c"

/* D_80195ED4 */
PORT(const)
AreaActionStepHandlers g_AreaActionStepHandlers = {
    AreaAction_RollStep, AreaAction_ShowSmallZenny, AreaAction_ShowLargeZenny, AreaAction_End, AreaAction_WaitMessage,
};

/* D_80195EE8 */
#define AREA_ACTION_STEP_GAP_BYTES 4
/* D_80195EE8 */
static u8 s_gap_80195EE8[AREA_ACTION_STEP_GAP_BYTES] = {0};

/* func_801ACF2C */
MATCH void AreaAction_RollStep(void) {
    AreaAction_Roll(3);
}

/* The area action runner: steps, rolls, finds, reactions and waits. */

#define AREA_ACTION_HANDLER_COUNT 2

static void AreaAction_React(void);

/* func_801AD0EC */
MATCH void AreaAction_ShowSmallZenny(void) {
    s32 ui_mode;

    ui_mode = GAME_REQUEST_MESSAGE;
    if (!(InBounds(SELF(Actor)->param.actor_slot, ACTOR_SLOT_COUNT) &&
          ACTOR_IN_USE(g_SpawnedActors[SELF(Actor)->param.actor_slot]))) {
        TEXT_Format(&g_TextVariables[0], g_AreaActionFindFormat, 2);
        UI_MessageRequest(MSG_SYSTEM_FOUND_ZENNY);
        g_SysThreads[0].tail.game_entry.request = ui_mode;
        SELF(Actor)->vars[1]                    = AREA_ACTION_STEP_MESSAGE;
    }
}

/* func_801AD184 */
MATCH void AreaAction_ShowLargeZenny(void) {
    if (!(InBounds(SELF(Actor)->param.actor_slot, ACTOR_SLOT_COUNT) &&
          ACTOR_IN_USE(g_SpawnedActors[SELF(Actor)->param.actor_slot]))) {
        TEXT_Format(&g_TextVariables[0], g_AreaActionFindFormat, 5);
        UI_MessageRequest(MSG_SYSTEM_FOUND_ZENNY);
        g_SysThreads[0].tail.game_entry.request = GAME_REQUEST_MESSAGE;
        SELF(Actor)->vars[1]                    = AREA_ACTION_STEP_MESSAGE;
    }
}

/* func_801AD218 */
MATCH void AreaAction_End(void) {
    Actor*          work;
    volatile Actor* area;

    work = SELF(Actor);
    if (InBounds(work->param.actor_slot, ACTOR_SLOT_COUNT) && ACTOR_IN_USE(g_SpawnedActors[work->param.actor_slot])) {
        return;
    }
    if ((work->option_flags & ACTOR_OPT_ROUTE_LOCKED) == 0) {
        Script_DispatchSelector(work->direction);
    }
    area = GAME_WORK_AREA_PTR;
    area->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    g_GameFlags &= ~GAME_FLAG_SCRIPT_ACTIVE;
    area          = SELF(Actor);
    area->vars[1] = 0;
}

/* func_801AD2CC */
MATCH void AreaAction_WaitMessage(void) {
    Actor* work;

    if (g_SysThreads[0].tail.game_entry.request != GAME_REQUEST_MESSAGE) {
        work = SELF(Actor);
        if (!(work->option_flags & ACTOR_OPT_ROUTE_LOCKED)) {
            Script_DispatchSelector(work->direction);
        }
        g_CurrentActor->interaction_flags = (g_CurrentActor->interaction_flags & ~ACTOR_INTERACTION_PENDING);
        g_GameFlags &= ~GAME_FLAG_SCRIPT_ACTIVE;
        SELF(Actor)->vars[1] = 0;
    }
}

/* func_801AD35C */
MATCH void AreaAction_UpdateReact(void) {
    Actor*   actor                               = SELF(Actor);
    Callback handlers[AREA_ACTION_HANDLER_COUNT] = {AreaAction_React, AreaAction_End};

    SYS_DISPATCH_BYTE(handlers, actor->vars[1]);
}

/* func_801AD3B4 */
MATCH static void AreaAction_React(void) {
    u32 choice;

    choice = RANDOM_MASK(0xF);
    if ((SELF(Actor)->option_flags & ACTOR_OPT_ROUTE_LOCKED) == 0) {
        Script_DispatchSelector(((g_Game.members[0].facing ^ 0x4) & 0x7));
    }
    Actor_SpawnSceneActor(choice >= 7 ? 2 : 3);
    g_GameFlags |= GAME_FLAG_SCRIPT_ACTIVE;
    SELF(Actor)->vars[1] = 1;
}

/* func_801AD44C */
MATCH void AreaAction_None(void) {
    Actor* work;

    work = (Actor*)GAME_WORK_AREA_PTR;
    work->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
}

/* func_801AD46C */
MATCH void AreaAction_UpdateAltSteps(void) {
    Actor*                 actor;
    AreaActionStepHandlers table;

    actor = SELF(Actor);
    table = g_AreaActionAltStepHandlers;
    SYS_DISPATCH_BYTE(table.steps, actor->vars[1]);
}
