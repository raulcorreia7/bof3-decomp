#include "scena12_00.h"

Callback g_SceneEntityDispatch[3] = {Scene_RunActorStep, Scene_RunActorStep_801F73CC, Scene_BoostCounterRun};

Callback g_SceneActorStepHandlers[5] = {func_801F71FC, Scene_StepCounter, Scene_StartScript, Scene_StepCounter_801F7410, Scene_StartScript_801F7518};

Callback g_SceneActorModeHandlers[8] = {
    func_801F7BEC, func_801F7C24, Scene_ClearActor, Scene_RunFrame, Scene_DispatchActor, Scene_Scenario12TestStepTrigger, Scene_Scenario12TestArriveTrigger, Scene_Scenario12TestCellTrigger};
Callback g_SceneFrameHandlers[3]  = {Scene_SelectFrameHandler1, func_801F7F78, Scene_ModeRun};
Callback g_SceneStateHandlers[10] = {Scene_ModeIdle, func_801F88B0, func_801F894C, Scene_ModeIdle_801F89FC, func_801F8A04, func_801F9680, func_801F9F0C, func_801FA7DC, func_801FAE04, func_801FB864};
