#include "battle_03.h"

/* Overlay head .data, 0x801D0F20..0x801D1014: the panel, preview and
 * result handler tables the overlay dispatches through. */

/* 0x801D0F20 */
/* D_801D0F20 */
StepHandlers3 g_BattleScreenFlashStepHandlers = {
    GUEST_FN(Battle_StartScreenFlash),
    GUEST_FN(Battle_RaiseScreenFlash),
    GUEST_FN(Battle_LowerScreenFlash),
};

/* 0x801D0F2C */
/* D_801D0F2C */
StepHandlers3 g_BattleScreenFadeStepHandlers = {
    GUEST_FN(Battle_StartScreenFade),
    GUEST_FN(Battle_RaiseScreenFade),
    GUEST_FN(Battle_HoldScreenFade),
};

/* 0x801D0F38 */
/* D_801D0F38 */
StepHandlers3 g_BattleScreenEffectModeStepHandlers = {
    GUEST_FN(func_801E6B28),
    GUEST_FN(Battle_ScreenFlashWaitAnim),
    GUEST_FN(Battle_ScreenFlashCountdown),
};

/* 0x801D0F44 */
/* D_801D0F44 */
StepHandlers5 g_BattleAilmentActorStepHandlers = {
    GUEST_FN(Battle_WaitAilment),     GUEST_FN(Battle_StartAilmentActor), GUEST_FN(Battle_RestartAilmentActor),
    GUEST_FN(Battle_RunAilmentActor), GUEST_FN(Battle_WaitAilmentEffect),
};

/* 0x801D0F58 */
/* D_801D0F58 */
StepHandlers5 g_BattleAilmentModeStepHandlers = {
    GUEST_FN(Battle_GhostStart), GUEST_FN(Battle_GhostWait), GUEST_FN(Battle_GhostLoad),
    GUEST_FN(Battle_GhostApply), GUEST_FN(Battle_GhostGrow),
};

/* 0x801D0F6C */
/* D_801D0F6C */
StepHandlers5 g_BattleFormChangeStepHandlers = {
    GUEST_FN(Battle_StartFormChange),    GUEST_FN(Battle_WaitFormChange), GUEST_FN(Battle_StartCharacterLoad),
    GUEST_FN(Battle_RebuildFormBattler), GUEST_FN(Battle_EndFormChange),
};

/* 0x801D0F80 */
/* D_801D0F80 */
ModeHandlers8 g_BattlePanelModeHandlers = {
    GUEST_FN(Battle_UpdatePartyPanel), GUEST_FN(Battle_UpdateMenuRowsPanel), GUEST_FN(func_801E943C),
    GUEST_FN(func_801E94D0),           GUEST_FN(Battle_UpdateEnemyPanel),    GUEST_FN(Battle_UpdateMemberPanel),
    GUEST_FN(Battle_UpdateEventPanel), GUEST_FN(Battle_UpdateMessagePanel),
};

/* 0x801D0FA0 */
/* D_801D0FA0 */
StepHandlers3 g_BattlePartyPanelStepHandlers = {
    GUEST_FN(Battle_SlideInPartyPanel),
    GUEST_FN(Battle_HoldPartyPanel),
    GUEST_FN(Battle_DoNothing),
};

/* 0x801D0FAC */
/* D_801D0FAC */
StepHandlers3 g_BattleMenuRowsPanelStepHandlers = {
    GUEST_FN(Battle_DrawMenuPanels),
    GUEST_FN(Battle_AnimatePanels),
    GUEST_FN(Battle_DoNothing),
};

/* 0x801D0FB8 */
StepHandlers3 D_801D0FB8 = {
    GUEST_FN(Battle_DoNothing),
    GUEST_FN(func_801E949C),
    GUEST_FN(Battle_DoNothing),
};

/* 0x801D0FC4 */
StepHandlers3 D_801D0FC4 = {
    GUEST_FN(Battle_DoNothing_801E9530),
    GUEST_FN(Battle_DrawEventPanelMessage),
    GUEST_FN(Battle_DoNothing),
};

/* 0x801D0FD0 */
/* D_801D0FD0 */
Callback g_BattleEnemyPanelStepHandlers[4] = {
    Battle_StartEnemyPanel,
    Battle_ShowEnemyPanel,
    Battle_PlaceEnemyPanel,
    Battle_DoNothing,
};

/* 0x801D0FE0 */
/* D_801D0FE0 */
StepHandlers3 g_BattleMemberPanelStepHandlers = {
    GUEST_FN(Battle_SetPanelGauges),
    GUEST_FN(Battle_ShowMemberPanel),
    GUEST_FN(Battle_MovePanel),
};

/* 0x801D0FEC */
/* D_801D0FEC */
BattlePanelTaskStepHandlers g_BattlePanelTaskForwarders = {
    (BattlePanelTaskCallback)Battle_StepGaugeScale,
    (BattlePanelTaskCallback)func_801EA530,
    (BattlePanelTaskCallback)func_801EA59C,
};

/* 0x801D0FF8 */
/* D_801D0FF8 */
StepHandlers3 g_BattleEventPanelStepHandlers = {
    GUEST_FN(Battle_SlideInEventPanel),
    GUEST_FN(Battle_DoNothing_801EA76C),
    GUEST_FN(Battle_SlideOutEventPanel),
};

/* 0x801D1004 */
/* D_801D1004 */
StepHandlers4 g_BattleMessagePanelStepHandlers = {
    GUEST_FN(Battle_WaitMessage),
    GUEST_FN(Battle_SlideInMessagePanel),
    GUEST_FN(Battle_HoldMessagePanel),
    GUEST_FN(Battle_SlideOutMessagePanel),
};
