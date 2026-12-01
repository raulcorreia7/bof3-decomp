#include "magic073_03.h"

StepHandlers6 g_BMagicVitalizeRunStepHandlers = {
    {BMagic_VitalizeActorStart, Effect_ReplaceSlotPaletteFade, Effect_FadePaletteIn, Effect_NextStepUnderTickLimit, Effect_FadePoisonedBattlerPalette, Effect_EndRecovery}};
