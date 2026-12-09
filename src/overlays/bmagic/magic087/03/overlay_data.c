#include "magic087_03.h"

/* D_801F0508 */
GuestCallback g_BMagicEffectModeHandlers[1] ALIGNED(4) = {GUEST_CELL(BMagic_SilenceChildPhase)};
GuestCallback D_801F050C[5] ALIGNED(4) = {GUEST_CELL(BMagic_SilenceChildSpawn), GUEST_CELL(BMagic_SilenceChildWait),
                                          GUEST_CELL(BMagic_SilenceChildRing), GUEST_CELL(BMagic_SilenceChildGrow),
                                          GUEST_CELL(BMagic_SilenceChildEnd)};
GuestCallback D_801F0520[4] ALIGNED(4) = {GUEST_CELL(BMagic_SilenceOrbitUpdate), GUEST_CELL(BMagic_SilenceOrbitUpdate),
                                          GUEST_CELL(BMagic_SilenceTriangleRun), GUEST_CELL(BMagic_SilenceTriangleRun)};
