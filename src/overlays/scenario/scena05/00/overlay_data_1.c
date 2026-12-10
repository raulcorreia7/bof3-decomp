#include "scena05_00.h"

/* D_801FD5A8 */
GuestCallback g_SceneEntityDispatch[3] ALIGNED(4) = {GUEST_CELL(Scene_InitAuraRing), GUEST_CELL(Scene_ExpandAuraRing),
                                                     GUEST_CELL(Scene_ClearActor)};
/* D_801FD5B4 */
GuestCallback g_SceneActorModeHandlers[3] ALIGNED(4) = {
    GUEST_CELL(Scene_InitRingEmitter), GUEST_CELL(Scene_StepRingEmitter), GUEST_CELL(Scene_ClearActor_801F7640)};
/* D_801FD5C0 */
u8 g_SceneContestSeedIds[8] ALIGNED(4)           = {0x1C, 0x1C, 0x30, 0x1C, 0x30, 0x28, 0x14, 0x00};
/* D_801FD5C8 */
ScenarioHandlers g_Scenario05Handlers ALIGNED(4) = {
    GUEST_CELL(Scene_RunFrame),
    GUEST_CELL_AS(ScenarioRecordCallback, Scene_DispatchActor),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_CheckContestStep),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_CheckNever),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_CheckContestCell),
};
