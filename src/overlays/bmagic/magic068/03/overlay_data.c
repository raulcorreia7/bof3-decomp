#include "magic068_03.h"

u8  D_801EFC98[4] ALIGNED(4)    = {0x08, 0x04, 0x00, 0xFE};
u8  D_801EFC9C[8] ALIGNED(4)    = {0xFC, 0xFA, 0xF8, 0xF8, 0xF6, 0xF4, 0x00, 0x00};
u16 D_801EFCA4[6][3] ALIGNED(4) = {
    {0x00C0, 0x0040, 0x0040},
    {0x0040, 0x0040, 0x00C0},
    {0x00C0, 0x00C0, 0x0040},
    {0x0040, 0x00C0, 0x0040},
    {0x00C0, 0x0058, 0x0010},
    {0x00C0, 0x00C0, 0x00C0}
};
/* D_801EFCC8 */
GuestCallback g_BMagicEffectModeHandlers[1] ALIGNED(4) = {GUEST_CELL(BMagic_ForetellOrbUpdate)};
GuestCallback D_801EFCCC[4] ALIGNED(4) = {GUEST_CELL(BMagic_ForetellOrbStart), GUEST_CELL(BMagic_ForetellOrbGrow),
                                          GUEST_CELL(BMagic_ForetellOrbCount), GUEST_CELL(BMagic_ForetellOrbEnd)};
