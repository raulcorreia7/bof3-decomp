#include "battle_03.h"

/* Overlay head .data, 0x801D0F20..0x801D1014: the panel, preview and
 * result handler tables the overlay dispatches through. */

/* In-overlay dispatch targets (split assembly units). */
extern void Battle_StepGaugeScale(void), func_801EA530(void);

/* 0x801D0F20 */
StepHandlers3 g_BattleScreenFlashStepRoutines = {
    (Callback)Battle_StartScreenFlash,
    (Callback)Battle_RaiseScreenFlash,
    (Callback)Battle_LowerScreenFlash,
};

/* 0x801D0F2C */
StepHandlers3 g_BattleScreenFadeStepRoutines = {
    (Callback)Battle_StartScreenFade,
    (Callback)Battle_RaiseScreenFade,
    (Callback)Battle_HoldScreenFade,
};

/* 0x801D0F38 */
StepHandlers3 g_BattleScreenEffectModeStepRoutines = {
    (Callback)func_801E6B28,
    (Callback)Battle_ScreenFlashWaitAnim,
    (Callback)Battle_ScreenFlashCountdown,
};

/* 0x801D0F44 */
StepHandlers5 g_BattleAilmentActorStepRoutines = {
    (Callback)Battle_WaitAilment, (Callback)Battle_StartAilmentActor, (Callback)Battle_RestartAilmentActor, (Callback)Battle_RunAilmentActor, (Callback)Battle_WaitAilmentEffect,
};

/* 0x801D0F58 */
StepHandlers5 g_BattleAilmentModeStepRoutines = {
    (Callback)Battle_GhostStart, (Callback)Battle_GhostWait, (Callback)Battle_GhostLoad, (Callback)Battle_GhostApply, (Callback)Battle_GhostGrow,
};

/* 0x801D0F6C */
BattleFormChangeStepRoutines g_BattleFormChangeStepRoutines = {
    (Callback)Battle_StartFormChange, (Callback)Battle_WaitFormChange, (Callback)Battle_StartCharacterLoad, (Callback)Battle_RebuildFormBattler, (Callback)Battle_EndFormChange,
};

/* 0x801D0F80 */
/* D_801D0F80 */
BattlePanelModeRoutines g_BattlePanelModeRoutines = {
    (Callback)Battle_UpdatePartyPanel, (Callback)Battle_UpdateMenuRowsPanel, (Callback)func_801E943C,           (Callback)func_801E94D0,
    (Callback)Battle_UpdateEnemyPanel, (Callback)Battle_UpdateMemberPanel,   (Callback)Battle_UpdateEventPanel, (Callback)Battle_UpdateMessagePanel,
};

/* 0x801D0FA0 */
StepHandlers3 g_BattlePartyPanelStepRoutines = {
    (Callback)Battle_SlideInPartyPanel,
    (Callback)Battle_HoldPartyPanel,
    (Callback)Battle_DoNothing,
};

/* 0x801D0FAC */
StepHandlers3 g_BattleMenuRowsPanelStepRoutines = {
    (Callback)Battle_DrawMenuPanels,
    (Callback)Battle_AnimatePanels,
    (Callback)Battle_DoNothing,
};

/* 0x801D0FB8 */
StepHandlers3 D_801D0FB8 = {
    (Callback)Battle_DoNothing,
    (Callback)func_801E949C,
    (Callback)Battle_DoNothing,
};

/* 0x801D0FC4 */
StepHandlers3 D_801D0FC4 = {
    (Callback)Battle_DoNothing_801E9530,
    (Callback)Battle_DrawEventPanelMessage,
    (Callback)Battle_DoNothing,
};

/* 0x801D0FD0 */
Callback g_BattleEnemyPanelStepRoutines[4] = {
    (Callback)Battle_StartEnemyPanel,
    (Callback)Battle_ShowEnemyPanel,
    (Callback)Battle_PlaceEnemyPanel,
    (Callback)Battle_DoNothing,
};

/* 0x801D0FE0 */
StepHandlers3 g_BattleMemberPanelStepRoutines = {
    (Callback)Battle_SetPanelGauges,
    (Callback)Battle_ShowMemberPanel,
    (Callback)Battle_MovePanel,
};

/* 0x801D0FEC */
/* D_801D0FEC */
BattlePanelTaskStepRoutines g_BattlePanelTaskForwarders = {
    (BattlePanelTaskCallback)Battle_StepGaugeScale,
    (BattlePanelTaskCallback)func_801EA530,
    (BattlePanelTaskCallback)func_801EA59C,
};

/* 0x801D0FF8 */
StepHandlers3 g_BattleEventPanelStepRoutines = {
    (Callback)Battle_SlideInEventPanel,
    (Callback)Battle_DoNothing_801EA76C,
    (Callback)Battle_SlideOutEventPanel,
};

/* 0x801D1004 */
StepHandlers4 g_BattleMessagePanelStepRoutines = {
    (Callback)Battle_WaitMessage,
    (Callback)Battle_SlideInMessagePanel,
    (Callback)Battle_HoldMessagePanel,
    (Callback)Battle_SlideOutMessagePanel,
};
