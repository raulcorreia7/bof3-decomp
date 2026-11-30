#ifndef OVERLAY_SCENARIO_SCE15EF2_00_H
#define OVERLAY_SCENARIO_SCE15EF2_00_H

/* The scenario/sce15ef2/00 overlay's local declarations. */

#include "overlays/scenario/scenario.h"

#define g_ScanBars AREA_WORK_AS(ScanBar)

/* D_801D1B1C */
extern Callback g_SceneEntityDispatch[];
/* D_801D1B2C */
extern Callback g_SceneScenario15ScanHandlers[];
/* D_801D1B38 */
extern Callback g_SceneScenario15EllipseHandlers[];
/* D_801D1B48 */
extern Callback g_SceneScenario15RedGradientHandlers[];

#endif
