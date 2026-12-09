#include "sce15ef1_00.h"

/* D_801D3918 */
GuestCallback g_SceneEntityDispatch[9] ALIGNED(4) = {
    GUEST_CELL(Scene_Scenario15OrbStart), GUEST_CELL(Scene_Scenario15OrbGrow),    GUEST_CELL(Scene_Scenario15OrbHold),
    GUEST_CELL(Scene_Scenario15OrbRise),  GUEST_CELL(Scene_Scenario15OrbSparkle), GUEST_CELL(Scene_Scenario15OrbLaunch),
    GUEST_CELL(Scene_Scenario15OrbFly),   GUEST_CELL(Scene_Scenario15OrbFlyWait), GUEST_CELL(Scene_Scenario15OrbFade)};
RECT D_801D393C[3] ALIGNED(4) = {
    {16, 40,  32, 48 },
    {48, 100, 96, 120},
    {31, 50,  64, 64 }
};
