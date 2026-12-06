/* area131: one source file; the bytes show no boundary inside this image. */
#include "area131_13.h"
#include "menu/save_data.h"

/* area131's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH static s32 Area_DoNothing(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageClearOnCancel.inc.c"

MATCH void func_801F2C40(void) {
    if (g_UIMessageChoice == 0) {
        Game_SetScriptActive();
        g_ScenarioState.step                    = 7;
        g_ScenarioState.sub_step                = 10;
        g_ScriptVars[0]                         = 0;
        ((u8*)g_ScriptWorkRecord)[1]            = 4;
        ((u8*)g_ScriptWorkRecord)[0x78]         = 2;
        ((u8*)g_ScriptWorkRecord)[0x77]         = 4;
        *(u16*)((u8*)g_ScriptWorkRecord + 0x7E) = 0;
        g_UIMessageRequest                      = MSG_AREA131_ASK_DESTINATION;
    } else {
        g_UIMessageRequest = MESSAGE_NONE;
    }
}

MATCH static void func_801F2CE0(void) {
    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice == 0) {
        Game_SetScriptActive();
        g_ScenarioState.step            = 7;
        g_ScriptVars[0]                 = 0;
        g_ScenarioState.sub_step        = 0;
        g_ScriptWorkRecord->header.mode = 4;
        g_ScriptWorkRecord->unk_78      = 2;
        g_ScriptWorkRecord->unk_77      = 2;
        g_ScriptWorkRecord->unk_7E      = 0;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_CameraOffsetY10.inc.c"

#include "overlays/area/shared/Area_SubCameraOffsetY20.inc.c"

#include "overlays/area/shared/Area_AddCameraOffsetY20.inc.c"

/* func_801F2E18 */
MATCH static void Area_ZigBoatSubCameraOffsetY30(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetY      = g_AreaCameraOffsetY - 0x1E;
}

/* func_801F2E40 */
MATCH static void Area_ZigBoatAddCameraOffsetY30(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetY      = g_AreaCameraOffsetY + 0x1E;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SubCameraOffsetY2.inc.c"

#include "overlays/area/shared/Area_AddCameraOffsetY2.inc.c"

/* func_801F2EB8 */
#include "overlays/area/shared/Area_SaveLeaderFacing.inc.c"

MATCH static void func_801F2ED0(void) {
    s32* counter;

    counter = (s32*)&D_801468BC;
    *counter -= 0x800;
}

MATCH void func_801F2EEC(void) {
    s32* counter;

    counter = (s32*)&D_801468BC;
    *counter += 0x800;
}

/* func_801F2F08 */
MATCH static void Area_ZigBoatStartEvent22(void) {
    g_SceneEventState.mode = 0x22;
}

/* Shared code, placed here for link order. */
#include "shared/Scene_ClearEventState.inc.c"

MATCH void func_801F2F54(void) {
    s8* state;

    state = &g_SceneEventState.step;
    switch (*state) {
        case 0:
            Game_SetScriptActive();
            MESSAGE_START_WAIT(MSG_AREA131_ASK_READY_TO_GO);
            *state = (u8)*state + 1;
            break;

        case 1:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                Scene_ClearEventState();
            }
            break;

        case 2:
            if (g_GameStateIndex != *state) {
                *state = 3;
            }
            break;

        case 3:
            g_GameFlags ^= 0x16;
            Scene_ClearEventState();
            g_SaveData.return_point.pending = 0;
            SYS_ClearFlag(state + 0x63C, 119);
            Game_RequestAreaChange(AREA_ID_STEEL_BEACH_MAP, 0x1A0000, 0x350000, FACING_RIGHT);
            break;
    }
}
