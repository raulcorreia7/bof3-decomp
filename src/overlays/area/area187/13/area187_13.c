/* area187: one source file; the bytes show no boundary inside this image. */
#include "area187_13.h"
#include "menu/save_data.h"

/* area187's code in link order: one translation unit for the whole .text run. */

#include "overlays/area/shared/func_801F2C04.h"

#include "overlays/area/shared/UI_MessageClearOnCancel.h"

/* func_801F2C90 */
MATCH static void Area_AdultCampStartEvent1D(void) {
    g_SceneEventState.mode = 0x1D;
}

#include "shared/Scene_ClearEventState.h"

MATCH void func_801F2CDC(void) {
    s8* state;

    state = &g_SceneEventState.step;
    switch (*state) {
        case 0:
            Game_SetScriptActive();
            MESSAGE_START_WAIT(MSG_AREA187_ASK_READY_TO_GO);
            *state = (u8)*state + 1;
            break;

        case 1:
            if (g_GameStateIndex != GAME_REQUEST_MESSAGE) {
                Scene_ClearEventState();
            }
            break;

        case 2:
            if (g_GameStateIndex != *state) {
                Scene_ClearEventState();
                g_SaveData.return_point.pending = 0;
                SYS_ClearFlag(state + 0x63C, 119);
                Game_RequestAreaChange(g_SaveData.return_point.area_id, g_SaveData.return_point.x, g_SaveData.return_point.y, FACING_DOWN_RIGHT);
            }
            break;
    }
}
