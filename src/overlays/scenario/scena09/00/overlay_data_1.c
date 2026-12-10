#include "scena09_00.h"

/* D_801FE384 */
GuestCallback  g_SceneEntityDispatch[2] ALIGNED(4) = {GUEST_CELL(Scene_SparkInit), GUEST_CELL(Scene_SparkUpdate)};
/* D_801FE38C */
TriangleOffset g_SceneSparkOffsets[8] ALIGNED(4)   = {
    {65534, 3, 4,     3},
    {0,     6, 5,     0},
    {4,     0, 65533, 4},
    {0,     7, 6,     2},
    {65531, 2, 1,     4},
    {0,     3, 2,     0},
    {8,     0, 65531, 7},
    {2,     6, 5,     4}
};
/* D_801FE3CC */
ScenarioHandlers g_Scenario09Handlers ALIGNED(4) = {
    GUEST_CELL(Scene_RunFrame),
    GUEST_CELL_AS(ScenarioRecordCallback, Scene_DispatchActor),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_Scenario9TestStepTrigger),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_CheckNever),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_Scenario9TestCellTrigger),
};
