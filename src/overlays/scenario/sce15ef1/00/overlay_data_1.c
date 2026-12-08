#include "sce15ef1_00.h"

/* D_801D3918 */
Callback g_SceneEntityDispatch[9] ALIGNED(4) = {(Callback)Scene_Scenario15OrbStart, (Callback)Scene_Scenario15OrbGrow,    (Callback)Scene_Scenario15OrbHold,
                                                (Callback)Scene_Scenario15OrbRise,  (Callback)Scene_Scenario15OrbSparkle, (Callback)Scene_Scenario15OrbLaunch,
                                                (Callback)Scene_Scenario15OrbFly,   (Callback)Scene_Scenario15OrbFlyWait, (Callback)Scene_Scenario15OrbFade};
RECT     D_801D393C[3] ALIGNED(4)            = {{16, 40, 32, 48}, {48, 100, 96, 120}, {31, 50, 64, 64}};
