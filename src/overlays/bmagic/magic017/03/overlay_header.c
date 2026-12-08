#include "magic017_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {0x14E,
                              {{(Callback)BMagic_AstralWarpStart, (Callback)Effect_ReleaseActiveBattlerOnTickerZero,
                                (Callback)BMagic_AstralWarpEnd}}};
