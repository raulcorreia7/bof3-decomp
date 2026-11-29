#include "battle_03.h"

/* Overlay head .data, 0x801D0F20..0x801D1014: the panel, preview and
 * result handler tables the overlay dispatches through. */

/* In-overlay dispatch targets (split assembly units). */
extern void func_801EA254(void), func_801EA530(void);

/* 0x801D0F20 */
BattleScreenFlashStepRoutines g_BattleScreenFlashStepRoutines = {
    (Callback)Battle_StartScreenFlash,
    (Callback)Battle_RaiseScreenFlash,
    (Callback)Battle_LowerScreenFlash,
};

/* 0x801D0F2C */
BattleScreenFadeStepRoutines g_BattleScreenFadeStepRoutines = {
    (Callback)Battle_StartScreenFade,
    (Callback)Battle_RaiseScreenFade,
    (Callback)Battle_HoldScreenFade,
};

/* 0x801D0F38 */
BattleEffect2StepRoutines D_801D0F38 = {
    (Callback)func_801E6B28,
    (Callback)func_801E6BC8,
    (Callback)func_801E6C20,
};

/* 0x801D0F44 */
BattleAilmentActorStepRoutines g_BattleAilmentActorStepRoutines = {
    (Callback)Battle_WaitAilment, (Callback)Battle_StartAilmentActor, (Callback)Battle_RestartAilmentActor, (Callback)Battle_RunAilmentActor, (Callback)Battle_WaitAilmentEffect,
};

/* 0x801D0F58 */
BattleEffect4StepRoutines D_801D0F58 = {
    (Callback)func_801E7528, (Callback)func_801E7558, (Callback)func_801E75B0, (Callback)func_801E7634, (Callback)func_801E7778,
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
BattlePartyPanelStepRoutines g_BattlePartyPanelStepRoutines = {
    (Callback)Battle_SlideInPartyPanel,
    (Callback)Battle_HoldPartyPanel,
    (Callback)func_801EAB64,
};

/* 0x801D0FAC */
BattleMenuRowsPanelStepRoutines g_BattleMenuRowsPanelStepRoutines = {
    (Callback)Battle_DrawMenuPanels,
    (Callback)Battle_AnimatePanels,
    (Callback)func_801EAB64,
};

/* 0x801D0FB8 */
BattlePanel2StepRoutines D_801D0FB8 = {
    (Callback)func_801EAB64,
    (Callback)func_801E949C,
    (Callback)func_801EAB64,
};

/* 0x801D0FC4 */
BattlePanel3StepRoutines D_801D0FC4 = {
    (Callback)func_801E9530,
    (Callback)func_801E9538,
    (Callback)func_801EAB64,
};

/* 0x801D0FD0 */
Callback g_BattleEnemyPanelStepRoutines[4] = {
    (Callback)Battle_StartEnemyPanel,
    (Callback)Battle_ShowEnemyPanel,
    (Callback)Battle_PlaceEnemyPanel,
    (Callback)func_801EAB64,
};

/* 0x801D0FE0 */
BattleMemberPanelStepRoutines g_BattleMemberPanelStepRoutines = {
    (Callback)Battle_SetPanelGauges,
    (Callback)Battle_ShowMemberPanel,
    (Callback)Battle_MovePanel,
};

/* 0x801D0FEC */
/* D_801D0FEC */
BattlePanelTaskStepRoutines g_BattlePanelTaskForwarders = {
    (BattlePanelTaskCallback)func_801EA254,
    (BattlePanelTaskCallback)func_801EA530,
    (BattlePanelTaskCallback)func_801EA59C,
};

/* 0x801D0FF8 */
BattleEventPanelStepRoutines g_BattleEventPanelStepRoutines = {
    (Callback)Battle_SlideInEventPanel,
    (Callback)func_801EA76C,
    (Callback)Battle_SlideOutEventPanel,
};

/* 0x801D1004 */
BattleMessagePanelStepRoutines g_BattleMessagePanelStepRoutines = {
    (Callback)Battle_WaitMessage,
    (Callback)Battle_SlideInMessagePanel,
    (Callback)Battle_HoldMessagePanel,
    (Callback)Battle_SlideOutMessagePanel,
};
