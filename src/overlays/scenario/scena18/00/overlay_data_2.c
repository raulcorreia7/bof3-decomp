#include "scena18_00.h"

/* D_801F6D58 */
ScenarioHandlers g_Scenario18Handlers ALIGNED(4) = {
    Scene_RunFrame,
    (void (*)(void*))Scene_DispatchActor,
    Scene_Scenario18TestStepTrigger,
    Scene_Scenario18TestArriveTrigger,
    NULL,
};
