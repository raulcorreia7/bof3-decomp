#include "engine/slus/slus.h"

/* Builds the projection matrix from the work object. */
/* func_8015B410 */
MATCH void Actor_BuildTransformMatrix(MATRIX* matrix) {
    SVECTOR vertex;
    SVECTOR rotation;
    long    flag;
    Actor*  self;

    self = SELF(Actor);
    setVector(&vertex, (s16)(self->pos.x.fixed >> 9) - 0x4000, (s16)(self->pos.y.fixed >> 9) - 0x4000, (s16)(-COORD_INT(self->pos.z) / 2));
    setVector(&rotation, (s16)self->angle.x, (s16)self->angle.y, (s16)self->angle.z);
    RotTrans(&vertex, (VECTOR*)matrix->t, &flag);
    RotMatrix(&rotation, matrix);
}
