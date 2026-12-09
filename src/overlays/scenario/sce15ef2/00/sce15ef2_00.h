#ifndef OVERLAY_SCENARIO_SCE15EF2_00_H
#define OVERLAY_SCENARIO_SCE15EF2_00_H

/* The scenario/sce15ef2/00 overlay's local declarations. */

#include "overlays/scenario/scenario.h"

#define g_ScanBars AREA_WORK_AS(ScanBar)

/* D_801D1B1C */
extern GuestCallback g_SceneEntityDispatch[];
/* D_801D1B2C */
extern GuestCallback g_SceneScenario15ScanModeHandlers[];
/* D_801D1B38 */
extern GuestCallback g_SceneScenario15EllipseModeHandlers[];
/* D_801D1B48 */
extern GuestCallback g_SceneScenario15RedGradientModeHandlers[];

void Scene_EndScan(void);
void Scene_Scenario15EllipseGrow(void);
void Scene_Scenario15EllipseHold(void);
void Scene_Scenario15EllipseShrink(void);
void Scene_Scenario15EllipseStart(void);
void Scene_Scenario15GlowGrow(void);
void Scene_Scenario15GlowHold(void);
void Scene_Scenario15GlowShrink(void);
void Scene_Scenario15GlowStart(void);
void Scene_Scenario15RedGradientFadeIn(void);
void Scene_Scenario15RedGradientFadeOut(void);
void Scene_Scenario15RedGradientStart(void);
void Scene_Scenario15ScanDrain(void);
void Scene_Scenario15ScanSpawn(void);

#endif
