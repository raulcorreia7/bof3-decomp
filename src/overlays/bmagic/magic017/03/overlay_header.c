#include "magic017_03.h"

MagicModule g_BMagicModule = {0x14E, {{(Callback)BMagic_AstralWarpStart, (Callback)Effect_ReleaseActiveBattlerOnTickerZero, (Callback)BMagic_AstralWarpEnd}}};
