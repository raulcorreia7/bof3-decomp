#include "scena19_00.h"

/* D_801F6DBC */
ScenarioHandlers g_Scenario19Handlers ALIGNED(4) = {
    Scene_RunFrame,
    (void (*)(void*))Scene_DispatchActor,
    Scene_Scenario19TestStepTrigger,
    Scene_Scenario19TestArriveTrigger,
    NULL,
};
