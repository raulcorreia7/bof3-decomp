#include "battle_15.h"

StepHandlers3 D_80096994                          = {func_800AD2EC, Battle_GeneIconRun, Battle_EndEffect};
StepHandlers3 D_800969A0                          = {func_800AD71C, func_800AD808, Battle_EndEffect_800AD9AC};
StepHandlers3 D_800969AC                          = {func_800ADA4C, func_800ADB74, Battle_EndEffect_800ADCA4};
StepHandlers3 g_BattleCommandGridIconStepRoutines = {func_800ADD44, Battle_CommandGridIconUpdate, Battle_EndEffect_800ADF9C};
static u8     s_gap_800969C4[32]                  = {
    0x74, 0xE5, 0x0A, 0x80, 0x40, 0xE6, 0x0A, 0x80, 0xC8, 0xE6, 0x0A, 0x80, 0x28, 0xE7, 0x0A, 0x80, 0x2C, 0xE8, 0x0A, 0x80, 0x40, 0xE6, 0x0A, 0x80, 0xC8, 0xE6, 0x0A, 0x80, 0x28, 0xE7, 0x0A, 0x80,
};
ModeHandlers5 g_BattleChoicePanelModeRoutines = {Battle_RunApPanelStep, Battle_RunChoiceBoxesStep, Battle_RunGeneListStep, Battle_RunCommandListStep, Battle_RunCommandGridStep};
StepHandlers3 g_BattleApPanelStepRoutines     = {Battle_ApPanelOpen, Battle_ApPanelSlideIn, Battle_ApPanelSlideOut};
volatile u8   D_80096A04[4]                   = "%2d";
StepHandlers3 g_BattleChoiceBoxesStepRoutines = {Battle_ChoiceBoxesOpen, Battle_ChoiceBoxesSlideIn, Battle_ChoiceBoxesSlideOut};
StepHandlers5 g_BattleGeneListStepRoutines    = {Battle_GeneListOpen, Battle_GeneListSlideIn, Battle_GeneListSlideOut, Battle_GeneListSlideLeft, Battle_GeneListSlideRight};
static char   s_BattleFormatCount[4]          = "%d";
static char   s_BattleFormatAp[8]             = "AP%2d";
StepHandlers3 g_BattleCommandListStepRoutines = {Battle_CommandListOpen, Battle_CommandListSlideIn, Battle_CommandListSlideOut};
StepHandlers3 g_BattleCommandGridStepRoutines = {Battle_CommandGridOpen, Battle_CommandGridSlideIn, Battle_CommandGridSlideOut};
static char   s_BattleFormatCurrentMax[8]     = "%3d/%3d";
static char   s_BattleFormatValue[8]          = "%3d";
