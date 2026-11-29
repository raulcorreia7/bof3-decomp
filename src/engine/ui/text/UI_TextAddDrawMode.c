#include "engine/slus/slus.h"

/* The unsigned casts make retail emit srl (not sra); the `tpage` local keeps the 0x2F OR on the first operand. */

/* Builds the texture-page draw-mode word for the current graphics mode: modes 1 and 2 take the shifted 0x300-bit form, every other mode the 0x100/0x200-bit form, then the 12-byte primitive is appended at slot 1. */
/* func_8014FC00 */
MATCH void UI_TextAddDrawMode(s32 mode) {
    s32 draw_mode;
    u32 tpage;

    if (GetGraphType() == 1 || GetGraphType() == 2) {
        draw_mode = (((u32)(mode & 0x300) >> 3) | 0x8F);
    } else {
        tpage     = (((u32)(mode & 0x100)) >> 4) | 0x2F;
        draw_mode = (tpage | (((mode & 0x200)) << 2));
    }
    GFX_AddDrawMode(draw_mode);
}
