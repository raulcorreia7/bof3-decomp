#include "magic004_03.h"

MagicModule g_BMagicModule           = {0x147, {{(Callback)BMagic_ElementalStrikeStart, (Callback)BMagic_ElementalStrikeTint, (Callback)BMagic_ElementalStrikeHit}}};
Callback    D_801EEC10[2] ALIGNED(4) = {(Callback)BMagic_ElementalStrikeFade, (Callback)BMagic_ElementalStrikeEnd};
