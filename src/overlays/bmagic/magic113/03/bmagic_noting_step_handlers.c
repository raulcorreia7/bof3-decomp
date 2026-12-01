#include "magic113_03.h"

StepHandlers8 g_BMagicNotingStepHandlers = {
    {BMagic_NotingInit, BMagic_NotingSpawnRings, BMagic_NotingSpawnStar, BMagic_NotingSpawnWall, BMagic_NotingSpawnActors, BMagic_NotingRelease, BMagic_NotingWait, Effect_CountDownAndMarkDamaged}};
