#include "area098_13.h"

/* func_801F42E8 */
MATCH u8 Area_DeisDrawRays(void) {
    MATRIX          matrix;
    AreaStreakSlot* slot;
    u8              i;
    u8              drawn;

    Camera_SetMatrix(&matrix);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256));
    drawn = 0;
    slot  = MEM_PTR(AreaStreakSlot, AREA_WORK);
    for (i = 0; i < 24; slot++, i++) {
        if (slot->active != 0) {
            drawn = 1;
            Area_DeisDrawRay(slot);
            switch (slot->type) {
                case 0:
                    slot->head.vx += slot->vel[0];
                    slot->head.vy += slot->vel[1];
                    slot->head.vz += slot->vel[2];
                    slot->head_shade -= 10;
                    if (--slot->life == 0) {
                        slot->life = 8;
                        slot->type++;
                    }
                    break;
                case 1:
                    slot->tail.vx += slot->vel[0];
                    slot->tail.vy += slot->vel[1];
                    slot->tail.vz += slot->vel[2];
                    slot->tail_shade -= 10;
                    if (--slot->life == 0) {
                        slot->active = 0;
                    }
                    break;
            }
        }
    }
    return drawn;
}
