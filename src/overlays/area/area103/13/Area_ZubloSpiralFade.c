#include "area103_13.h"

/* func_801F2E5C */
MATCH void Area_ZubloSpiralFade(void) {
    Vec3S32 pos;
    /* FAKE: unused frame, 8 bytes between pos and matrix. */
    FAKE_STACK_PADS(s32, 2);
    MATRIX          matrix;
    AreaSpinEffect* effect;
    s32             timer;
    u8              i;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100));
    pos.x = SELF(Actor)->pos.x.fixed;
    pos.y = SELF(Actor)->pos.y.fixed;
    pos.z = SELF(Actor)->pos.z.fixed;
    Area_ZubloDrawGlow(&pos, SELF(Actor)->timer << 2, 0x80, 0);
    Camera_SetMatrix(&matrix);
    effect = (AreaSpinEffect*)AREA_WORK;
    for (i = 0; i < 3; i++) {
        Area_ZubloDrawSpiral(effect);
        FIELD(u16, effect, 0x10) += 0x40;
        FIELD(u16, effect, 0x14) -= 8;
        effect++;
    }
    ACTOR_COUNT_DOWN(SELF(Actor), timer, timer);
    if (!(timer & 0xFF)) {
        SELF(Actor)->header.mode += 1;
    }
}
