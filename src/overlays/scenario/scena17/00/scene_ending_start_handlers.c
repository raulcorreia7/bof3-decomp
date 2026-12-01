#include "scena17_00.h"

Callback g_SceneEndingStartHandlers[3]    = {Scene_EnterSaveArea, Scene_EndingSaveSnapshot, Scene_EndingRunStage};
Callback g_SceneEndingStageHandlers[4]    = {Scene_ModeIdle_801F78D8, Scene_EndingRunPartOne, Scene_EndingRunPartTwo, Scene_ModeRun};
Callback g_SceneEndingPartOneHandlers[16] = {func_801F7924, func_801F79AC, Scene_EndingWaitThenPlayBGM,
                                             func_801F7A84, func_801F7B20, func_801F7B88,
                                             func_801F7BC0, func_801F7C14, func_801F7C6C,
                                             func_801F7D08, func_801F7DF4, func_801F7E9C,
                                             func_801F7F04, func_801F7F3C, func_801F7F94,
                                             func_801F7FF0};
Callback g_SceneEndingPartTwoHandlers[3]  = {Scene_StartEndingXA, Scene_WaitEndingXA, Scene_EndingRollRun};
