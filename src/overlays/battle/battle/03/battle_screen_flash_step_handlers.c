#include "battle_03.h"

/* Overlay head .data, 0x801D0F20..0x801D1014: the panel, preview and
 * result handler tables the overlay dispatches through. */

/* 0x801D0F20 */
/* D_801D0F20 */
BattleScreenEffectStepHandlers g_BattleScreenFlashStepHandlers = {
    Battle_StartScreenFlash,
    Battle_RaiseScreenFlash,
    Battle_LowerScreenFlash,
};

/* 0x801D0F2C */
/* D_801D0F2C */
BattleScreenEffectStepHandlers g_BattleScreenFadeStepHandlers = {
    Battle_StartScreenFade,
    Battle_RaiseScreenFade,
    Battle_HoldScreenFade,
};

/* 0x801D0F38 */
/* D_801D0F38 */
BattleScreenEffectStepHandlers g_BattleScreenEffectModeStepHandlers = {
    func_801E6B28,
    Battle_ScreenFlashWaitAnim,
    Battle_ScreenFlashCountdown,
};

/* 0x801D0F44 */
/* D_801D0F44 */
BattleAilmentStepHandlers g_BattleAilmentActorStepHandlers = {
    Battle_WaitAilment, Battle_StartAilmentActor, Battle_RestartAilmentActor, Battle_RunAilmentActor, Battle_WaitAilmentEffect,
};

/* 0x801D0F58 */
/* D_801D0F58 */
BattleAilmentStepHandlers g_BattleAilmentModeStepHandlers = {
    Battle_GhostStart, Battle_GhostWait, Battle_GhostLoad, Battle_GhostApply, Battle_GhostGrow,
};

/* 0x801D0F6C */
/* D_801D0F6C */
BattleFormChangeStepHandlers g_BattleFormChangeStepHandlers = {
    Battle_StartFormChange, Battle_WaitFormChange, Battle_StartCharacterLoad, Battle_RebuildFormBattler, Battle_EndFormChange,
};

/* 0x801D0F80 */
/* D_801D0F80 */
BattlePanelModeHandlers g_BattlePanelModeHandlers = {
    Battle_UpdatePartyPanel, Battle_UpdateMenuRowsPanel, func_801E943C, func_801E94D0, Battle_UpdateEnemyPanel, Battle_UpdateMemberPanel, Battle_UpdateEventPanel, Battle_UpdateMessagePanel,
};

/* 0x801D0FA0 */
/* D_801D0FA0 */
BattlePanelStepHandlers g_BattlePartyPanelStepHandlers = {
    Battle_SlideInPartyPanel,
    Battle_HoldPartyPanel,
    Battle_DoNothing,
};

/* 0x801D0FAC */
/* D_801D0FAC */
BattlePanelStepHandlers g_BattleMenuRowsPanelStepHandlers = {
    Battle_DrawMenuPanels,
    Battle_AnimatePanels,
    Battle_DoNothing,
};

/* 0x801D0FB8 */
BattlePanelStepHandlers D_801D0FB8 = {
    Battle_DoNothing,
    func_801E949C,
    Battle_DoNothing,
};

/* 0x801D0FC4 */
BattlePanelStepHandlers D_801D0FC4 = {
    Battle_DoNothing_801E9530,
    Battle_DrawEventPanelMessage,
    Battle_DoNothing,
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
BattlePanelStepHandlers g_BattleMemberPanelStepHandlers = {
    Battle_SetPanelGauges,
    Battle_ShowMemberPanel,
    Battle_MovePanel,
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
    Battle_SlideInEventPanel,
    Battle_DoNothing_801EA76C,
    Battle_SlideOutEventPanel,
};

/* 0x801D1004 */
/* D_801D1004 */
BattleMessagePanelStepHandlers g_BattleMessagePanelStepHandlers = {
    Battle_WaitMessage,
    Battle_SlideInMessagePanel,
    Battle_HoldMessagePanel,
    Battle_SlideOutMessagePanel,
};
