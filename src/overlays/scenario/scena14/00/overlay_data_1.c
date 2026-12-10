#include "scena14_00.h"

/* D_801FC404 */
ScenarioHandlers g_Scenario14Handlers ALIGNED(4) = {
    GUEST_CELL(Scene_RunFrame),
    GUEST_CELL_AS(ScenarioRecordCallback, Scene_DispatchActor),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_Scenario14TestStepTrigger),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_Scenario14TestArriveTrigger),
    0,
};
