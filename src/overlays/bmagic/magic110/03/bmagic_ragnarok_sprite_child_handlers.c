#include "magic110_03.h"

Callback g_BMagicRagnarokSpriteChildHandlers[5] = {Effect_CountDownTimerStep, BMagic_RagnarokSpriteInit, BMagic_RagnarokSpriteRise, BMagic_RagnarokSpriteClimb, BMagic_RagnarokSpriteLeave};
Callback D_801F048C[4]                          = {BMagic_RagnarokRingInit, BMagic_RagnarokRingGrow, Effect_StepWhileTickUnderThree, Effect_TickOnTimerZero};
Callback D_801F049C[2]                          = {BMagic_RagnarokSparkInit, func_801F00D8};
