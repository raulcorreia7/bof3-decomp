#include "magic123_03.h"

GuestCallback D_801EFD5C[4] ALIGNED(4) = {GUEST_CELL(BMagic_FrostBreathMoteLaunch),
                                          GUEST_CELL(BMagic_FrostBreathMoteFly), GUEST_CELL(BMagic_FrostBreathMoteFade),
                                          GUEST_CELL(Effect_ClearEffect)};
u8            D_801EFD6C[8] ALIGNED(4) = {0x07, 0x10, 0x19, 0x27, 0x30, 0x39, 0x07, 0x73};
BattleEffect  D_801EFD74[90] ALIGNED(4) = {{0}};
