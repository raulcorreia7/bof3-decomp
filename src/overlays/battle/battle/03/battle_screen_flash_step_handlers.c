#include "battle_03.h"

/* Overlay head .data, 0x801D0F20..0x801D1014: the panel, preview and
 * result handler tables the overlay dispatches through. */

/* 0x801D0F20 */
/* D_801D0F20 */
StepHandlers3 g_BattleScreenFlashStepHandlers = {
    GUEST_CELL(Battle_StartScreenFlash),
    GUEST_CELL(Battle_RaiseScreenFlash),
    GUEST_CELL(Battle_LowerScreenFlash),
};

/* 0x801D0F2C */
/* D_801D0F2C */
StepHandlers3 g_BattleScreenFadeStepHandlers = {
    GUEST_CELL(Battle_StartScreenFade),
    GUEST_CELL(Battle_RaiseScreenFade),
    GUEST_CELL(Battle_HoldScreenFade),
};

/* 0x801D0F38 */
/* D_801D0F38 */
StepHandlers3 g_BattleScreenEffectModeStepHandlers = {
    GUEST_CELL(func_801E6B28),
    GUEST_CELL(Battle_ScreenFlashWaitAnim),
    GUEST_CELL(Battle_ScreenFlashCountdown),
};

/* 0x801D0F44 */
/* D_801D0F44 */
StepHandlers5 g_BattleAilmentActorStepHandlers = {
    GUEST_CELL(Battle_WaitAilment),     GUEST_CELL(Battle_StartAilmentActor), GUEST_CELL(Battle_RestartAilmentActor),
    GUEST_CELL(Battle_RunAilmentActor), GUEST_CELL(Battle_WaitAilmentEffect),
};

/* 0x801D0F58 */
/* D_801D0F58 */
StepHandlers5 g_BattleAilmentModeStepHandlers = {
    GUEST_CELL(Battle_GhostStart), GUEST_CELL(Battle_GhostWait), GUEST_CELL(Battle_GhostLoad),
    GUEST_CELL(Battle_GhostApply), GUEST_CELL(Battle_GhostGrow),
};

/* 0x801D0F6C */
/* D_801D0F6C */
StepHandlers5 g_BattleFormChangeStepHandlers = {
    GUEST_CELL(Battle_StartFormChange),    GUEST_CELL(Battle_WaitFormChange), GUEST_CELL(Battle_StartCharacterLoad),
    GUEST_CELL(Battle_RebuildFormBattler), GUEST_CELL(Battle_EndFormChange),
};

/* 0x801D0F80 */
/* D_801D0F80 */
ModeHandlers8 g_BattlePanelModeHandlers = {
    GUEST_CELL(Battle_UpdatePartyPanel), GUEST_CELL(Battle_UpdateMenuRowsPanel), GUEST_CELL(func_801E943C),
    GUEST_CELL(func_801E94D0),           GUEST_CELL(Battle_UpdateEnemyPanel),    GUEST_CELL(Battle_UpdateMemberPanel),
    GUEST_CELL(Battle_UpdateEventPanel), GUEST_CELL(Battle_UpdateMessagePanel),
};

/* 0x801D0FA0 */
/* D_801D0FA0 */
StepHandlers3 g_BattlePartyPanelStepHandlers = {
    GUEST_CELL(Battle_SlideInPartyPanel),
    GUEST_CELL(Battle_HoldPartyPanel),
    GUEST_CELL(Battle_DoNothing),
};

/* 0x801D0FAC */
/* D_801D0FAC */
StepHandlers3 g_BattleMenuRowsPanelStepHandlers = {
    GUEST_CELL(Battle_DrawMenuPanels),
    GUEST_CELL(Battle_AnimatePanels),
    GUEST_CELL(Battle_DoNothing),
};

/* 0x801D0FB8 */
StepHandlers3 D_801D0FB8 = {
    GUEST_CELL(Battle_DoNothing),
    GUEST_CELL(func_801E949C),
    GUEST_CELL(Battle_DoNothing),
};

/* 0x801D0FC4 */
StepHandlers3 D_801D0FC4 = {
    GUEST_CELL(Battle_DoNothing_801E9530),
    GUEST_CELL(Battle_DrawEventPanelMessage),
    GUEST_CELL(Battle_DoNothing),
};

/* 0x801D0FD0 */
/* D_801D0FD0 */
GuestCallback g_BattleEnemyPanelStepHandlers[4] = {
    GUEST_CELL(Battle_StartEnemyPanel),
    GUEST_CELL(Battle_ShowEnemyPanel),
    GUEST_CELL(Battle_PlaceEnemyPanel),
    GUEST_CELL(Battle_DoNothing),
};

/* 0x801D0FE0 */
/* D_801D0FE0 */
StepHandlers3 g_BattleMemberPanelStepHandlers = {
    GUEST_CELL(Battle_SetPanelGauges),
    GUEST_CELL(Battle_ShowMemberPanel),
    GUEST_CELL(Battle_MovePanel),
};

/* 0x801D0FEC */
/* D_801D0FEC */
BattlePanelTaskStepHandlers g_BattlePanelTaskForwarders = {
    GUEST_CELL_AS(BattlePanelTaskCallback, Battle_StepGaugeScale),
    GUEST_CELL_AS(BattlePanelTaskCallback, func_801EA530),
    GUEST_CELL_AS(BattlePanelTaskCallback, func_801EA59C),
};

/* 0x801D0FF8 */
/* D_801D0FF8 */
StepHandlers3 g_BattleEventPanelStepHandlers = {
    GUEST_CELL(Battle_SlideInEventPanel),
    GUEST_CELL(Battle_DoNothing_801EA76C),
    GUEST_CELL(Battle_SlideOutEventPanel),
};

/* 0x801D1004 */
/* D_801D1004 */
StepHandlers4 g_BattleMessagePanelStepHandlers = {
    GUEST_CELL(Battle_WaitMessage),
    GUEST_CELL(Battle_SlideInMessagePanel),
    GUEST_CELL(Battle_HoldMessagePanel),
    GUEST_CELL(Battle_SlideOutMessagePanel),
};
