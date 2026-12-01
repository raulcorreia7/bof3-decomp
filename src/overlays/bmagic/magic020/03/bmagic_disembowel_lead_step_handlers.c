#include "magic020_03.h"

StepHandlers8 g_BMagicDisembowelLeadStepHandlers = {
    {BMagic_DisembowelLeadStart, BMagic_DisembowelLeadApproach, func_801EF5A4, BMagic_DisembowelLeadWaitSlashes, func_801EF678, func_801EF720, BMagic_DisembowelLeadBrighten, Effect_End}};
StepHandlers3 g_BMagicDisembowelShadowStepHandlers = {{BMagic_DisembowelShadowStart, BMagic_DisembowelShadowApproach, Effect_End_801EFAD4}};
