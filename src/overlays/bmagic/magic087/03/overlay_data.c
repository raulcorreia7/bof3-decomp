#include "magic087_03.h"

/* D_801F0508 */
Callback g_BMagicEffectModeHandlers[1] ALIGNED(4) = {(Callback)BMagic_SilenceChildPhase};
Callback D_801F050C[5] ALIGNED(4) = {(Callback)BMagic_SilenceChildSpawn, (Callback)BMagic_SilenceChildWait,
                                     (Callback)BMagic_SilenceChildRing, (Callback)BMagic_SilenceChildGrow,
                                     (Callback)BMagic_SilenceChildEnd};
Callback D_801F0520[4] ALIGNED(4) = {(Callback)BMagic_SilenceOrbitUpdate, (Callback)BMagic_SilenceOrbitUpdate,
                                     (Callback)BMagic_SilenceTriangleRun, (Callback)BMagic_SilenceTriangleRun};
