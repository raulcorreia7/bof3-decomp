/* area074: one source file; the bytes show no boundary inside this image. */
#include "area074_13.h"

/* func_801F2C04 */
MATCH static s32 Area_AnswerMasterApprentice(void) {
    s8  sel;
    s32 request;

    sel = g_UIMessageChoice;
    if (sel == 0) {
        if (D_80144F94 & 0x20) {
            g_UIMessageRequest = MSG_AREA074_MASTER_ACCEPT_APPRENTICE;
            return;
        }
        request = MSG_AREA074_MASTER_REFUSE_APPRENTICE;
    } else {
        request = MSG_AREA074_MASTER_FAREWELL;
    }
    g_UIMessageRequest = request;
    g_MenuMasterStep   = MASTER_STEP_APPLY_MODE;
}

/* Area_AnswerMasterSubStep3 */
MATCH static void Area_AnswerMasterSubStep3(void) {
    WORLD_END_ANSWER_MESSAGE(3);
}

/* Area_AnswerMasterSubStep5 */
MATCH static void Area_AnswerMasterSubStep5(void) {
    WORLD_END_ANSWER_MESSAGE(5);
}

/* func_801F2CC0 */
MATCH static s32 Area_AnswerMasterFarewell(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA074_MASTER_FAREWELL);
}

/* func_801F2D04 */
MATCH static void Area_AnswerMasterFarewell_801F2D04(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA074_MASTER_FAREWELL);
}

MATCH static void func_801F2D48(void) {
    u8 dir;

    g_CurrentActor->interaction_flags &= 0xFE;
    if (g_Game.members[0].chr.character_id != CHAR_ID_GARR) {
        return;
    }
    dir = g_Game.members[0].facing & 0x7;
    if (SELF(Actor)->timer != 0) {
        return;
    }
    if (dir != 5 && dir != 1) {
        return;
    }
    SELF(Actor)->direction = dir;
    if (Actor_IsAheadBlocked(g_CurrentActor)) {
        return;
    }
    g_CurrentActor->move_timer = 3;
    Area_MoveActorRoute(g_ScriptState, dir);
    if (dir == 5) {
        if (SYS_TestFlag(&g_Scenario2Flags[0x28], 6) != 0) {
            SYS_ClearFlag(&g_Scenario2Flags[0x28], 6);
        } else {
            SYS_SetFlag(&g_Scenario2Flags[0x28], 5);
        }
    } else {
        SYS_SetFlag(&g_Scenario2Flags[0x28], 6);
    }
    SND_PLAY_SE_ID(g_Game.members[0].unk_2C.value + 0x100);
}

MATCH static void func_801F2E74(void) {
    g_CurrentActor->interaction_flags = (u8)(g_CurrentActor->interaction_flags & 0xFE);
}

/* func_801F2E94 */
MATCH static s32 Area_StartMasterEvent(void) {
    Game_SetScriptActive();
    g_SceneEventState.mode      = 4;
    g_SceneEventState.selection = 7;
    return 0;
}
