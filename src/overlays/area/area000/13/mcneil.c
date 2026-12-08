/* area000: one source file; the bytes show no boundary inside this image. */
#include "area000_13.h"

/* func_801F2C04 */
MATCH static s32 Area_AnswerPickScript(void) {
    s8  sel;
    s32 script_id;

    MESSAGE_REQUEST_CLEAR();
    sel = g_UIMessageChoice;
    switch (sel) {
        case 0:
            script_id = 0x14;
            break;
        case 1:
            script_id = 0x19;
            break;
        default:
            return;
    }
    g_ScriptVars[0] = script_id;
    g_ScriptVars[3] = script_id;
}

/* func_801F2C4C */
MATCH static void UI_MessageAnswerSelectValue(void) {
    Area_WorldMapSelectAnswerValue(0xFFFFu, 20, 25);
}

/* func_801F2C8C */
MATCH static void Area_DispatchActorFacing(void) {
    SELF(Actor)->direction = g_CurrentActor->target_direction;
    Script_DispatchSelector(SELF(Actor)->direction);
}

/* func_801F2CD8 */
MATCH static void Area_StartActorRoute(void) {
    s32 value;

    Area_MoveActorRoute(g_ScriptState, SELF(Actor)->direction);
    value                   = 2;
    ((u8*)g_ScriptState)[7] = value;
}
