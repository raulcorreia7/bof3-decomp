#include "scena14_00.h"

/* D_801FC404 */
ScenarioHandlers g_Scenario14Handlers ALIGNED(4) = {
    Scene_RunFrame,
    (void (*)(void*))Scene_DispatchActor,
    Scene_Scenario14TestStepTrigger,
    Scene_Scenario14TestArriveTrigger,
    NULL,
};
