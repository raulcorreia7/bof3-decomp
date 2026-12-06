#include "sce15ef2_00.h"

Callback g_SceneEntityDispatch[4]                    = {Scene_Scenario15GlowStart, Scene_Scenario15GlowGrow, Scene_Scenario15GlowHold, Scene_Scenario15GlowShrink};
Callback g_SceneScenario15ScanModeHandlers[3]        = {Scene_EndScan, Scene_Scenario15ScanSpawn, Scene_Scenario15ScanDrain};
Callback g_SceneScenario15EllipseModeHandlers[4]     = {Scene_Scenario15EllipseStart, Scene_Scenario15EllipseGrow, Scene_Scenario15EllipseHold, Scene_Scenario15EllipseShrink};
Callback g_SceneScenario15RedGradientModeHandlers[3] = {Scene_Scenario15RedGradientStart, Scene_Scenario15RedGradientFadeIn, Scene_Scenario15RedGradientFadeOut};
