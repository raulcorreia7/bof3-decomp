#include "magic138_03.h"

StepHandlers3 g_BMagicMainCannonShellStepHandlers = {{BMagic_MainCannonShellAim, BMagic_MainCannonShellFly, Effect_End}};
StepHandlers3 g_BMagicMainCannonBlastStepHandlers = {{BMagic_MainCannonBlastStart, func_801EF6A4, Effect_TickDownAndClear}};
