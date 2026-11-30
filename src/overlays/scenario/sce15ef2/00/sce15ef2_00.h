#ifndef OVERLAY_SCENARIO_SCE15EF2_00_H
#define OVERLAY_SCENARIO_SCE15EF2_00_H

/* The scenario/sce15ef2/00 overlay's local declarations. */

#include "overlays/scenario/scenario.h"

#define g_ScanBars ((ScanBar*)AREA_WORK)

extern u32      D_801D0C00;
/* D_801D1B1C */
extern Callback g_SceneEntityDispatch[];
/* D_801D1B2C */
extern Callback g_SceneScenario15ScanRoutines[];
/* D_801D1B38 */
extern Callback g_SceneScenario15EllipseRoutines[];
/* D_801D1B48 */
extern Callback g_SceneScenario15RedGradientRoutines[];

/* func_801D15DC */
void Scene_ClaimScanBar(void);
/* func_801D1624 */
u8   Scene_UpdateScanBars(s32 y);

/* func_801D1218 */
void Scene_Scenario15GlowDraw(WorldPos* pos, s16 y, s32 mode);
/* func_801D17A0 */
void Scene_Scenario15EllipseDraw(s16 half_width, s16 half_height, u8 shade);

#endif
