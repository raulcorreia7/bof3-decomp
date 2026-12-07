#include "battle_03.h"

/* Overlay head .data, 0x801D0F20..0x801D1014: the panel, preview and
 * result handler tables the overlay dispatches through. */

/* 0x801D0F20 */
/* D_801D0F20 */
BattleScreenEffectStepHandlers g_BattleScreenFlashStepHandlers = {
    (Callback)Battle_StartScreenFlash,
    (Callback)Battle_RaiseScreenFlash,
    (Callback)Battle_LowerScreenFlash,
};

/* 0x801D0F2C */
/* D_801D0F2C */
BattleScreenEffectStepHandlers g_BattleScreenFadeStepHandlers = {
    (Callback)Battle_StartScreenFade,
    (Callback)Battle_RaiseScreenFade,
    (Callback)Battle_HoldScreenFade,
};

/* 0x801D0F38 */
/* D_801D0F38 */
BattleScreenEffectStepHandlers g_BattleScreenEffectModeStepHandlers = {
    (Callback)func_801E6B28,
    (Callback)Battle_ScreenFlashWaitAnim,
    (Callback)Battle_ScreenFlashCountdown,
};

/* 0x801D0F44 */
/* D_801D0F44 */
BattleAilmentStepHandlers g_BattleAilmentActorStepHandlers = {
    (Callback)Battle_WaitAilment, (Callback)Battle_StartAilmentActor, (Callback)Battle_RestartAilmentActor, (Callback)Battle_RunAilmentActor, (Callback)Battle_WaitAilmentEffect,
};

/* 0x801D0F58 */
/* D_801D0F58 */
BattleAilmentStepHandlers g_BattleAilmentModeStepHandlers = {
    (Callback)Battle_GhostStart, (Callback)Battle_GhostWait, (Callback)Battle_GhostLoad, (Callback)Battle_GhostApply, (Callback)Battle_GhostGrow,
};

/* 0x801D0F6C */
/* D_801D0F6C */
BattleFormChangeStepHandlers g_BattleFormChangeStepHandlers = {
    (Callback)Battle_StartFormChange, (Callback)Battle_WaitFormChange, (Callback)Battle_StartCharacterLoad, (Callback)Battle_RebuildFormBattler, (Callback)Battle_EndFormChange,
};

/* 0x801D0F80 */
/* D_801D0F80 */
BattlePanelModeHandlers g_BattlePanelModeHandlers = {
    (Callback)Battle_UpdatePartyPanel, (Callback)Battle_UpdateMenuRowsPanel, (Callback)func_801E943C,           (Callback)func_801E94D0,
    (Callback)Battle_UpdateEnemyPanel, (Callback)Battle_UpdateMemberPanel,   (Callback)Battle_UpdateEventPanel, (Callback)Battle_UpdateMessagePanel,
};

/* 0x801D0FA0 */
/* D_801D0FA0 */
BattlePanelStepHandlers g_BattlePartyPanelStepHandlers = {
    (Callback)Battle_SlideInPartyPanel,
    (Callback)Battle_HoldPartyPanel,
    (Callback)Battle_DoNothing,
};

/* 0x801D0FAC */
/* D_801D0FAC */
BattlePanelStepHandlers g_BattleMenuRowsPanelStepHandlers = {
    (Callback)Battle_DrawMenuPanels,
    (Callback)Battle_AnimatePanels,
    (Callback)Battle_DoNothing,
};

/* 0x801D0FB8 */
BattlePanelStepHandlers D_801D0FB8 = {
    (Callback)Battle_DoNothing,
    (Callback)func_801E949C,
    (Callback)Battle_DoNothing,
};

/* 0x801D0FC4 */
BattlePanelStepHandlers D_801D0FC4 = {
    (Callback)Battle_DoNothing_801E9530,
    (Callback)Battle_DrawEventPanelMessage,
    (Callback)Battle_DoNothing,
};

/* 0x801D0FD0 */
/* D_801D0FD0 */
Callback g_BattleEnemyPanelStepHandlers[4] = {
    (Callback)Battle_StartEnemyPanel,
    (Callback)Battle_ShowEnemyPanel,
    (Callback)Battle_PlaceEnemyPanel,
    (Callback)Battle_DoNothing,
};

/* 0x801D0FE0 */
/* D_801D0FE0 */
BattlePanelStepHandlers g_BattleMemberPanelStepHandlers = {
    (Callback)Battle_SetPanelGauges,
    (Callback)Battle_ShowMemberPanel,
    (Callback)Battle_MovePanel,
};

/* 0x801D0FEC */
/* D_801D0FEC */
BattlePanelTaskStepHandlers g_BattlePanelTaskForwarders = {
    Battle_StepGaugeScale,
    func_801EA530,
    func_801EA59C,
};

/* 0x801D0FF8 */
/* D_801D0FF8 */
BattlePanelStepHandlers g_BattleEventPanelStepHandlers = {
    (Callback)Battle_SlideInEventPanel,
    (Callback)Battle_DoNothing_801EA76C,
    (Callback)Battle_SlideOutEventPanel,
};

/* 0x801D1004 */
/* D_801D1004 */
BattleMessagePanelStepHandlers g_BattleMessagePanelStepHandlers = {
    (Callback)Battle_WaitMessage,
    (Callback)Battle_SlideInMessagePanel,
    (Callback)Battle_HoldMessagePanel,
    (Callback)Battle_SlideOutMessagePanel,
};
