#include "magic039_03.h"

StepHandlers6 g_BMagicFocusAuraStepHandlers = {{func_801EF070, BMagic_FocusAuraGrow, BMagic_FocusAuraSwell, BMagic_FocusAuraBrighten, func_801EF320, BMagic_FocusAuraEnd}};
StepHandlers3 g_BMagicFocusMoteStepHandlers = {{BMagic_FocusMoteStart, BMagic_FocusMoteGrow, Effect_CountDownTimer}};
