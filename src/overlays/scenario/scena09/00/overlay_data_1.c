#include "scena09_00.h"

/* D_801FE384 */
Callback       g_SceneEntityDispatch[2] ALIGNED(4) = {(Callback)Scene_SparkInit, (Callback)Scene_SparkUpdate};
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
Callback D_801FE3CC[5] ALIGNED(4) = {(Callback)Scene_RunFrame, (Callback)Scene_DispatchActor,
                                     (Callback)Scene_Scenario9TestStepTrigger, (Callback)Scene_CheckNever,
                                     (Callback)Scene_Scenario9TestCellTrigger};
