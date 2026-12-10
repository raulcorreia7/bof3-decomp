#include "scena18_00.h"

/* D_801F6D58 */
ScenarioHandlers g_Scenario18Handlers ALIGNED(4) = {
    GUEST_CELL(Scene_RunFrame),
    GUEST_CELL_AS(ScenarioRecordCallback, Scene_DispatchActor),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_Scenario18TestStepTrigger),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_Scenario18TestArriveTrigger),
    0,
};
