/* area035: one source file; the bytes show no boundary inside this image. */
#include "area035_13.h"

static inline void Area_BeginChoiceScript(u8 choice) {
    ((Actor*)g_CurrentActor)->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    Game_SetScriptActive();
    g_ScriptVars[0]          = choice;
    g_ScenarioState.step     = 4;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.sub_step = 20;
}

/* func_801F2C04 */
MATCH static void Area_StartChoice1(void) {
    Area_BeginChoiceScript(1);
}

/* func_801F2C74 */
MATCH static void Area_StartChoice2(void) {
    Area_BeginChoiceScript(2);
}

/* func_801F2CE4 */
MATCH static void Area_StartChoice3(void) {
    Area_BeginChoiceScript(3);
}

MATCH static void func_801F2D54(void) {
    ((Actor*)g_CurrentActor)->interaction_flags = (((Actor*)g_CurrentActor)->interaction_flags & 0xFE);
    *SELF(s8)                                   = 0;
}
