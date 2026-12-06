#ifndef OVERLAY_SCENARIO_SCENA17_00_H
#define OVERLAY_SCENARIO_SCENA17_00_H

/* The scenario/scena17/00 overlay's local declarations. */

#include "overlays/scenario/scenario.h"

void            Shop_DispatchStep(void);
extern u8       D_80143BB4;
extern s8       D_80146873;
/* D_801F973C */
extern Callback g_SceneEndingStartHandlers[];
/* D_801F9748 */
extern Callback g_SceneEndingStageHandlers[];
/* D_801F9758 */
extern Callback g_SceneEndingPartOneStepHandlers[];
/* D_801F9798 */
extern Callback g_SceneEndingPartTwoStepHandlers[];

/* D_801F97D8 */
/* D_801F9DBC */
extern Callback g_SceneSaveMenuStepHandlers[];

/* D_801F97DC */
extern u8  g_EndingGlyphWidth[];
/* D_801F981C */
extern u8* g_EndingRollText[];
/* D_801F9DD0 */
extern u16 g_EndingRollLine;
/* D_801F9DD4 */
extern u8  g_EndingRollScroll;
extern u8  D_801F9DD8;

void Scene_EndingOpenSaveMenu(void);
void Scene_EndingStartFrontend(void);
void Scene_EndingStopBGM(void);
void func_801F81F8(void);
void func_801F8274(void);
void func_801F82C0(void);
void func_801F833C(void);
void func_801F83A8(void);
void func_801F8404(void);
void func_801F8480(void);
void func_801F84F4(void);
void func_801F8594(void);
void func_801F8664(void);
void Scene_EnterSaveMenu(void);
void Scene_ExitToTitle(void);
void Scene_ModeIdle_801F9720(void);
void Scene_SetPartyRyuYoungTeepoRei(void);
void Scene_UpdateSaveMenu(void);

void Scene_EndingRollRun(void);
void Scene_EndingRunPartOne(void);
void Scene_EndingRunPartTwo(void);
void Scene_EndingRunStage(void);
void Scene_EndingSaveSnapshot(void);
void Scene_EndingWaitThenPlayBGM(void);
void Scene_EnterSaveArea(void);
void Scene_ModeIdle_801F78D8(void);
void Scene_ModeRun(void);
void Scene_StartEndingXA(void);
void Scene_WaitEndingXA(void);
void func_801F7924(void);
void func_801F79AC(void);
void func_801F7A84(void);
void func_801F7B20(void);
void func_801F7B88(void);
void func_801F7BC0(void);
void func_801F7C14(void);
void func_801F7C6C(void);
void func_801F7D08(void);
void func_801F7DF4(void);
void func_801F7E9C(void);
void func_801F7F04(void);
void func_801F7F3C(void);
void func_801F7F94(void);
void func_801F7FF0(void);

#endif
