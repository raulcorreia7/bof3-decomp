#ifndef OVERLAY_SCENARIO_SCENA12_00_H
#define OVERLAY_SCENARIO_SCENA12_00_H

/* The scenario/scena12/00 overlay's local declarations. */

#include "overlays/scenario/scenario.h"
#include <stdio.h>

extern s32          D_80146144;
extern u8           D_8014623B;
extern u8           D_80146865;
extern u8           D_80146866;
extern u8           D_80146867;
extern volatile s32 D_80147B28;
extern s8           D_8014865F;

/* D_801FD178 */
extern Callback D_801FD190[];
/* D_801FD1EC */

extern union {
    u8  bytes[4];
    u16 half;
} D_801FD288;

extern const char D_801F6C04[];

void Menu_DrawHeaderBar(s32 x, s32 y, s32 width, s32 height, u8 window_style);

extern u8 D_801FD228;
extern s8 (*D_801FD23C[])(void);

void Scene_ClearActor(void);
void Scene_DispatchActor(Actor* entity);
void Scene_ModeIdle(void);
void Scene_ModeIdle_801F89FC(void);
void Scene_ModeRun(void);
void Scene_RunFrame(void);
s8   Scene_Scenario12TestArriveTrigger(s32 y);
s8   Scene_Scenario12TestCellTrigger(s32 x, s32 y);
s8   Scene_Scenario12TestStepTrigger(s32 x, s32 y);
void Scene_SelectFrameHandler1(void);
void func_801F7BEC(void);
void func_801F7C24(void);
void func_801F7F78(void);
void func_801F88B0(void);
void func_801F894C(void);
void func_801F8A04(void);
void func_801F9680(void);
void func_801F9F0C(void);
void func_801FA7DC(void);
void func_801FAE04(void);
void func_801FB864(void);

void Scene_BoostCounterRun(void);
void Scene_RunActorStep(void);
void Scene_RunActorStep_801F73CC(void);
void Scene_StartScript(void);
void Scene_StartScript_801F7518(void);
void Scene_StepCounter(void);
void Scene_StepCounter_801F7410(void);
void func_801F71FC(void);

#endif
