#include "sce15ef3_00.h"

Callback g_SceneScenario15RedGradientHandlers[3] = {Scene_Scenario15RedGradientStart, Scene_Scenario15RedGradientFadeIn, Scene_Scenario15RedGradientFadeOut};
Callback g_SceneScenario15PillarHandlers[5]      = {Scene_Scenario15PillarStart, Scene_Scenario15PillarRise, Scene_StepAdvanceActorMode, func_801D1028, Scene_ClearActor_801D1048};
Callback g_SceneScenario15BeamHandlers[5]        = {Scene_Scenario15BeamStart, Scene_Scenario15BeamDrop, Scene_Scenario15BeamOpen, Scene_Scenario15BeamClose, Scene_Scenario15BeamShrink};
Callback g_SceneScenario15RedFadeHandlers[3]     = {Scene_Scenario15RedFadeStart, Scene_Scenario15RedFadeIn, Scene_Scenario15RedFadeOut};
Callback g_SceneScenario15ScanHandlers[3]        = {Scene_EndScan, Scene_Scenario15ScanSpawn, Scene_ClearActor_801D16BC};
