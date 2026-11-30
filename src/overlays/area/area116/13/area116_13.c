/* area116: one source file; the bytes show no boundary inside this image. */
#include "area116_13.h"
#include "area/map.h"

/* area116's code in link order: one translation unit for the whole .text run. */

MATCH s32 func_801F2C04(void) {
    s32  message;
    u32* zenny;

    if (g_UIMessageChoice != 0) {
        message = 4;
    } else {
        zenny = &g_Zenny;
        if (*zenny < 10000u) {
            message = 3;
        } else {
            *zenny -= 10000;
            g_UIMessageRequest = MSG_AREA116_MASTER_ACCEPT_PAYMENT;
            return;
        }
    }
    g_UIMessageRequest = message;
    g_MenuMasterStep   = MASTER_STEP_APPLY_MODE;
}

/* Area_AnswerMasterSubStep3 */
MATCH static void Area_AnswerMasterSubStep3(void) {
    WORLD_END_ANSWER_MESSAGE(3);
}

/* Area_AnswerMasterSubStep5 */
MATCH static s32 Area_AnswerMasterSubStep5(void) {
    WORLD_END_ANSWER_MESSAGE(5);
}

/* func_801F2CCC */
MATCH static void Area_AnswerDeclineLater(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA116_DECLINE_LATER);
}

/* func_801F2D10 */
MATCH static void Area_AnswerDeclineLater_801F2D10(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA116_DECLINE_LATER);
}

/* func_801F2D54 */
MATCH static void Area_EnterWyndiaTeleporter(void) {
    Game_RequestAreaChange(AREA_ID_WYNDIA_BASEMENT_TELEPORTER, TO_COORD(70), TO_COORD(52), AREA_ENTRY_MAP_LOADING | FACING_UP);
}

#include "overlays/area/shared/Actor_RunAreaStep.h"

/* func_801F2DB4 */
MATCH static s32 Area_TestStepTrigger(s32 x, s32 y) {
    return Area_StepIntoTrigger(x, y, 0x33);
}

/* func_801F2E68 */
MATCH static s32 Area_StartMasterEvent(void) {
    Game_SetScriptActive();
    g_SceneEventState.mode      = SCENE_EVENT_MASTER;
    g_SceneEventState.selection = 8;
    return 0;
}

/* func_801F2EA0 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaModeHandlers, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Actor_SnapToGround.h"

static void Area_DrawLightPillar(s32* pos);
#include "overlays/area/shared/Area_DrawActorLightPillar.h"
#include "overlays/area/shared/Area_DrawLightPillar.h"
