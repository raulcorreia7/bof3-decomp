#include "battle_03.h"

/* func_801DDAB4 */
MATCH void Battle_StartStatusFade(u32 status) {
    if ((status & 0x80u) != 0u) {
        GFX_PaletteAllocFade((void*)SP_REF(volatile void*, 0x44u), -6, -10, 0, 0);
    }
}
