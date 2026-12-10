/* The area action runner: steps, rolls, finds, reactions and waits. */
#include "engine/game/00/game_00.h"

/* func_801ACE10 */
MATCH void AreaAction_Run(s32 step_index) {
    volatile Actor*    work;
    s32                index;
    AreaActionCallback handler;

    work  = GAME_WORK_AREA_PTR;
    index = work->action_index & 0x7F;
    if (index != 127) {
        handler = (AreaActionCallback)CALL_GUEST(((AreaLoad*)g_AreaLoads[g_GameArea.area_id])->area_scripts[index]);
    } else {
        handler = CALL_GUEST_AS(AreaActionCallback, g_AreaActions[(s16)step_index]);
    }
    handler(step_index, index);
}

MATCH s32 func_801ACE9C(s32 index) {
    return g_SceneActorDefs[(u16)index].id;
}

/* func_801ACEBC */
MATCH void AreaAction_UpdateSteps(void) {
    Actor*                 actor;
    AreaActionStepHandlers table;

    actor = SELF(Actor);
    table = g_AreaActionStepHandlers;
    CALL_GUEST(table.steps[actor->vars[1]])();
}
