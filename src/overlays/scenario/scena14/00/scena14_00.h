#ifndef OVERLAY_SCENARIO_SCENA14_00_H
#define OVERLAY_SCENARIO_SCENA14_00_H

/* The scenario/scena14/00 overlay's local declarations. */

#include "overlays/scenario/scenario.h"
#include "engine/game/00/game_00.h"

extern u8 D_80144908[];

extern u8 D_80144F5F;

/* kept: written as g_ScenarioState.flags_01, Scene_Mode2Begin changes size and the image symbols move. */
extern u8 D_80146871;
extern u8 D_80148660;

extern Callback D_801FC418[];

extern s8  D_801FC44C[];
extern u8  D_801FC450[];
extern u8  D_801FC454[];
extern u16 D_801FC458[];
extern u16 D_801FC460[];
extern u8  D_801FC4C0;

void func_801F4400(void);
void func_801F4508(void);
void func_801F4674(void);
void func_801F4764(void);
void func_801F7960(void);
/* D_801FC468 */

bool Scene_SpawnActor(u8 type, s16 angle_x, s16 angle_y, s16 angle_z, u8 layer, s32 vx);
void func_801F8800(u8 amount);

void Scene_ModeEnterArea(void);
void Scene_ModeRun(void);
void Scene_SelectFrameHandler1(void);
void Scene_CaerXhanLiftRun(void);
void Scene_ModeIdle(void);
void Scene_ModeIdle_801FB374(void);
void Scene_OasisRun(void);
void func_801F7BA0(void);
void func_801F7FB8(void);
void func_801F9320(void);
void func_801F9834(void);
void func_801FA9C8(void);

#endif
