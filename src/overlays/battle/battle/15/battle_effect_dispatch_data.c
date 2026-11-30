#include "battle_15.h"

StepRoutines3 D_80096994                          = {func_800AD2EC, func_800AD434, Battle_EndEffect};
StepRoutines3 D_800969A0                          = {func_800AD71C, func_800AD808, Battle_EndEffect_800AD9AC};
StepRoutines3 D_800969AC                          = {func_800ADA4C, func_800ADB74, Battle_EndEffect_800ADCA4};
StepRoutines3 g_BattleCommandGridIconStepRoutines = {func_800ADD44, Battle_CommandGridIconUpdate, Battle_EndEffect_800ADF9C};
static u8     s_gap_800969C4[32]                  = {
    0x74, 0xE5, 0x0A, 0x80, 0x40, 0xE6, 0x0A, 0x80, 0xC8, 0xE6, 0x0A, 0x80, 0x28, 0xE7, 0x0A, 0x80, 0x2C, 0xE8, 0x0A, 0x80, 0x40, 0xE6, 0x0A, 0x80, 0xC8, 0xE6, 0x0A, 0x80, 0x28, 0xE7, 0x0A, 0x80,
};
ModeRoutines5 g_BattleChoicePanelModeRoutines = {Battle_RunApPanelStep, Battle_RunChoiceBoxesStep, Battle_RunGeneListStep, Battle_RunCommandListStep, Battle_RunCommandGridStep};
StepRoutines3 g_BattleApPanelStepRoutines     = {Battle_ApPanelOpen, Battle_ApPanelSlideIn, Battle_ApPanelSlideOut};
volatile u8   D_80096A04[4]                   = {0x25, 0x32, 0x64, 0x00};
StepRoutines3 g_BattleChoiceBoxesStepRoutines = {Battle_ChoiceBoxesOpen, Battle_ChoiceBoxesSlideIn, Battle_ChoiceBoxesSlideOut};
StepRoutines5 g_BattleGeneListStepRoutines    = {Battle_GeneListOpen, Battle_GeneListSlideIn, Battle_GeneListSlideOut, Battle_GeneListSlideLeft, Battle_GeneListSlideRight};
static u8     s_gap_80096A28[12]              = {
    0x25, 0x64, 0x00, 0x00, 0x41, 0x50, 0x25, 0x32, 0x64, 0x00, 0x00, 0x00,
};
StepRoutines3 g_BattleCommandListStepRoutines = {Battle_CommandListOpen, Battle_CommandListSlideIn, Battle_CommandListSlideOut};
StepRoutines3 g_BattleCommandGridStepRoutines = {Battle_CommandGridOpen, Battle_CommandGridSlideIn, Battle_CommandGridSlideOut};
static u8     s_gap_80096A4C[16]              = {
    0x25, 0x33, 0x64, 0x2F, 0x25, 0x33, 0x64, 0x00, 0x25, 0x33, 0x64, 0x00, 0x00, 0x00, 0x00, 0x00,
};
