#include "battle_03.h"

/* func_801DD7AC */
MATCH u8 Battle_GetCharacterSlot(s32 selector) {
    u8 var = g_CharSlot[selector & BYTE_MASK];

    if ((var & BYTE_MASK) == 7) {
        var = 0;
    }
    return var;
}
