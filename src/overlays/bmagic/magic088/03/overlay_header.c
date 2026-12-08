#include "magic088_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x17C, {{(Callback)BMagic_MolassesStart, (Callback)BMagic_MolassesTintOn, (Callback)BMagic_MolassesDarken}}};
Callback D_801EEC10[4] ALIGNED(4) = {(Callback)Effect_Pause, (Callback)BMagic_MolassesLighten,
                                     (Callback)BMagic_MolassesApply, (Callback)Effect_StartOnZeroTick};
