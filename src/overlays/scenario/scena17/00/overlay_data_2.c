#include "scena17_00.h"

/* D_801F9728 */
ScenarioHandlers g_Scenario17Handlers ALIGNED(4) = {
    Scene_RunFrame,
    (void (*)(void*))Scene_DispatchActor,
    Scene_Scenario17TestStepTrigger,
    Scene_Scenario17TestArriveTrigger,
    NULL,
};
