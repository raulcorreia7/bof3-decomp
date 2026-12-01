#include "magic131_03.h"

Callback g_BMagicKaiserBreathModeHandlers[8] = {BMagic_KaiserBreathInit,          BMagic_KaiserBreathLoadDragon,        BMagic_KaiserBreathStartDragon, BMagic_KaiserBreathWaitDragon,
                                                BMagic_KaiserBreathLoadCharacter, BMagic_KaiserBreathLoadCharacterForm, BMagic_KaiserBreathShowParty,   Effect_StartOnZeroTick};
