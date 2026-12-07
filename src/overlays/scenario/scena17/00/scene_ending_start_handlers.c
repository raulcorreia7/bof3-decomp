#include "scena17_00.h"

/* D_801F973C */
Callback g_SceneEndingStartHandlers[3]        = {Scene_EnterSaveArea, Scene_EndingSaveSnapshot, Scene_EndingRunStage};
/* D_801F9748 */
Callback g_SceneEndingStageHandlers[4]        = {Scene_ModeIdle_801F78D8, Scene_EndingRunPartOne, Scene_EndingRunPartTwo, Scene_ModeRun};
/* D_801F9758 */
Callback g_SceneEndingPartOneStepHandlers[16] = {func_801F7924, func_801F79AC, Scene_EndingWaitThenPlayBGM,
                                                 func_801F7A84, func_801F7B20, func_801F7B88,
                                                 func_801F7BC0, func_801F7C14, func_801F7C6C,
                                                 func_801F7D08, func_801F7DF4, func_801F7E9C,
                                                 func_801F7F04, func_801F7F3C, func_801F7F94,
                                                 func_801F7FF0};
/* D_801F9798 */
Callback g_SceneEndingPartTwoStepHandlers[3]  = {Scene_StartEndingXA, Scene_WaitEndingXA, Scene_EndingRollRun};

/* D_801F97A4 */
Callback g_SceneStateHandlers[13] = {func_801F81F8,           func_801F8274, func_801F82C0, func_801F833C, func_801F83A8,       func_801F8404,
                                     func_801F8480,           func_801F84F4, func_801F8594, func_801F8664, Scene_EndingStopBGM, Scene_EndingStartFrontend,
                                     Scene_EndingOpenSaveMenu};
