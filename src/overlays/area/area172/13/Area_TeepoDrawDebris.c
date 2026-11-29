#include "area172_13.h"

/* func_801F3FAC */
MATCH void Area_TeepoDrawDebris(void) {
    MATRIX matrix;
    s32    spin;
    s32    angle;
    s32    i;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100));
    Camera_SetMatrix(&matrix);
    spin  = 0x800E48C0;
    i     = 0;
    angle = 0x800E48E4;
    do {
        Area_TeepoDrawDebrisPiece(spin);
        spin += 0x2C;
        FIELD(u16, angle, 0x0) += 0x10;
        i += 1;
        angle += 0x2C;
    } while ((i & BYTE_MASK) < 0x20U);
}
