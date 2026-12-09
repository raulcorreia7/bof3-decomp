#include "magic017_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {0x14E,
                              {{GUEST_FN(BMagic_AstralWarpStart), GUEST_FN(Effect_ReleaseActiveBattlerOnTickerZero),
                                GUEST_FN(BMagic_AstralWarpEnd)}}};
