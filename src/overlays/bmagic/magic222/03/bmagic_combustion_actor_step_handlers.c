#include "magic222_03.h"

Callback g_BMagicCombustionActorStepHandlers[6] = {BMagic_CombustionActorPlace,     BMagic_CombustionActorFall, Effect_SwingCameraAngle,
                                                   BMagic_CombustionActorSpawnWave, Effect_StartTint,           BMagic_CombustionActorFade};
