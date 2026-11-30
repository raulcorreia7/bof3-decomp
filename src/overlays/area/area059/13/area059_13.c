/* area059: one source file; the bytes show no boundary inside this image. */
#include "area059_13.h"

/* func_801F2C04 */
MATCH static void UI_MessageAnswerOpen(void) {
    WORLD_ARM_ANSWER_MESSAGE_IDLE(MSG_AREA059_MASTER_ACCEPT_APPRENTICE, MSG_AREA059_MASTER_FAREWELL);
}

/* Area_RingSlotsStart */
MATCH static void Area_AnswerMasterSubStep3(void) {
    WORLD_END_ANSWER_MESSAGE(3);
}

/* Area_StepSceneModes */
MATCH static void Area_AnswerMasterSubStep5(void) {
    WORLD_END_ANSWER_MESSAGE(5);
}

/* func_801F2CA8 */
MATCH static void Area_AnswerMasterFarewell(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA059_MASTER_FAREWELL);
}

/* func_801F2CEC */
MATCH static void Area_AnswerMasterFarewell_801F2CEC(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA059_MASTER_FAREWELL);
}

#include "area/map.h"

/* func_801F2D30 */
/* Enters the Wyndia basement teleporter area. */
MATCH static void Area_EnterWyndiaTeleporter(void) {
    Game_RequestAreaChange(AREA_ID_WYNDIA_BASEMENT_TELEPORTER, TO_COORD(70), TO_COORD(52), AREA_ENTRY_MAP_LOADING | FACING_UP);
}

#include "overlays/area/shared/Actor_RunAreaStep.h"

/* func_801F2D90 */
MATCH static void Area_ClearCellCodes(void) {
    Area_CellSetCode(71, 8, 0);
    Area_CellSetCode(72, 8, 0);
    Area_CellSetCode(73, 8, 0);
    Area_CellSetCode(71, 9, 0);
    Area_CellSetCode(72, 9, 0);
    Area_CellSetCode(73, 9, 0);
}

/* func_801F2E08 */
MATCH static void Area_SetCellCodes(void) {
    Area_CellSetCode(71, 8, 192);
    Area_CellSetCode(72, 8, 192);
    Area_CellSetCode(73, 8, 192);
    Area_CellSetCode(71, 9, 161);
    Area_CellSetCode(72, 9, 161);
    Area_CellSetCode(73, 9, 161);
}

/* func_801F2E80 */
MATCH static s32 Area_TestStepTrigger(s32 x, s32 y) {
    return Area_StepIntoTrigger(x, y, 0x29);
}

MATCH static s32 func_801F2F34(void) {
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
    base                 = (s32)g_Actors;
    record2->unk_77      = 0;
    /* FAKE: use keeps the g_Actors row materialized before the unk_77
     * store. */
    FAKE_USE(base);
    record         = g_ScriptWorkRecord;
    record->unk_7E = 0;
    AREA_WRITE_SCRIPT_RECORD_INDEX(record, base, part, step);
    step                        = 5;
    g_SceneEventState.mode      = request;
    g_SceneEventState.selection = step;
    return 0;
}

/* func_801F2FD0 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaModeHandlers, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Actor_SnapToGround.h"

static void Area_DrawLightPillar(s32* pos);
#include "overlays/area/shared/Area_DrawLinkedLightPillar.h"
#include "overlays/area/shared/Area_DrawLightPillar.h"
