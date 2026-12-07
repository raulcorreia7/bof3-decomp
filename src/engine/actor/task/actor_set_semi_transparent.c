#include "engine/game/00/game_00.h"

/* func_801C2438 */
/* Makes the current actor semi-transparent. */
/* func_801C2438 */
MATCH void Actor_SetSemiTransparent(void) {
    Actor* actor;
    u16*   entry;
    u16    color;
    s32    i;
    u32    base;
    u8     field;

    i     = 0;
    base  = GAME_PALETTE_MIRROR;
    actor = SELF(Actor);
    do {
        entry = (u16*)(i * 2 + ((actor->vars[2] << 6) + base));
        color = *entry;
        i += 1;
        *entry = (color | 0x8000);
    } while (i < 31);
    SELF(Actor)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    field                                                            = SELF(Actor)->vars[2];
    g_GfxPalettePending                                              = 1;
    *(u16*)(MEM_PTR(u8, GAME_PALETTE_MIRROR) + (field << 6) + 0x3Eu) = 0;
}
