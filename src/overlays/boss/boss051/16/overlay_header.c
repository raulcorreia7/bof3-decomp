#include "boss051_16.h"

OverlayHeader g_EmiOverlayHeader = {0x13D};
Callback      D_800C1804[4]      = {Boss_InitStrikeEffect, Boss_StepStrikeEffect, Boss_EndStrikeEffect, Effect_StartPlaying};
