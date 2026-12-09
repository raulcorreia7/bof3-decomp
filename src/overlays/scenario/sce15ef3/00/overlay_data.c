#include "sce15ef3_00.h"

/* D_801D27B0 */
s8 g_SceneSparkEmitterOffsets[8][2] ALIGNED(4) = {
    {23, 18},
    {25, 19},
    {25, 17},
    {22, 17},
    {22, 20},
    {21, 17},
    {24, 20},
    {22, 20}
};
/* D_801D27C0 */
GuestCallback g_SceneEntityDispatch[3] ALIGNED(4) = {
    GUEST_CELL(Scene_Scenario15SparksStart), GUEST_CELL(Scene_Scenario15SparksRun), GUEST_CELL(Scene_ClearActor)};
