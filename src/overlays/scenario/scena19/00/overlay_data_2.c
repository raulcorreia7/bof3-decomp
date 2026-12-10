#include "scena19_00.h"

/* D_801F6DBC */
ScenarioHandlers g_Scenario19Handlers ALIGNED(4) = {
    GUEST_CELL(Scene_RunFrame),
    GUEST_CELL_AS(ScenarioRecordCallback, Scene_DispatchActor),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_Scenario19TestStepTrigger),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_Scenario19TestArriveTrigger),
    0,
};
