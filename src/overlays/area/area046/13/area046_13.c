/* area046: one source file; the bytes show no boundary inside this image. */
#include "area046_13.h"

MATCH void func_801F2C04(void) {
    s8* step = &g_SceneEventState.step;
    u8* script_var;

    switch (*step) {
        case 0:
            *step = 1;
            break;

        case 1:
            script_var = &g_ScriptVars[1];
            if (*script_var != 2) {
                break;
            }
            Game_ClearScriptActive();
            *script_var            = 0;
            g_SceneEventState.mode = SCENE_EVENT_NONE;
            *step                  = 0;
            break;

        case 10:
            Scene_SetupParty(1);
            *step = 11;
            break;

        case 11:
            if (g_ScriptVars[1] == 0) {
                Game_ClearScriptActive();
                g_SceneEventState.mode = SCENE_EVENT_NONE;
                *step                  = 0;
            }
            break;
    }
}

MATCH s32 func_801F2CE4(s32 entry_x, s32 entry_y) {
    if (entry_y <= TO_COORD(33) + COORD_HALF) {
        if ((((entry_x >> 0x10) - 14) < 3U) && (Item_VitalHas(VITAL_ITEM_PASSPORT) == 0)) {
            Game_SetScriptActive();
            g_ScriptVars[1]        = 1;
            g_SceneEventState.mode = 0xB;
            if (g_ScenarioState.scenario_id < 8) {
                g_SceneEventState.step = 0;
                return 1;
            }
            g_SceneEventState.step = 0xA;
            return 1;
        }
        return 0;
    }
    return 0;
}

/* Area_SelectionFromMessageChoice */
MATCH static void Area_StartScrollRoute0(void) {
    Area_ScrollStartRoute(0);
}

/* func_801F2DA8 */
MATCH static s32 Area_PressSwitch(void) {
    s32 bit;

    SYS_SetFlag(g_SceneEventFlags, 112);
    for (bit = 109; bit < 113; bit++) {
        if (SYS_TestFlag(g_SceneEventFlags, bit) == 0) {
            return 0;
        }
    }
    SYS_SetFlag(g_SceneEventFlags, 113);
    return 0;
}
