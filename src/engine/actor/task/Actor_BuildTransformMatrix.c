#include "engine/slus/slus.h"

/* Builds the projection matrix from the work object. */
/* func_8015B410 */
MATCH void Actor_BuildTransformMatrix(void* matrix) {
    SVECTOR vertex;
    SVECTOR rotation;
    long    flag;
    Actor*  work;

    work = SELF(Actor);
    setVector(&vertex, (s16)(work->pos.x.fixed >> 9) - 0x4000, (s16)(work->pos.y.fixed >> 9) - 0x4000, (s16)(-COORD_INT(work->pos.z) / 2));
    setVector(&rotation, (s16)work->angle.x, (s16)work->angle.y, (s16)work->angle.z);
    RotTrans(&vertex, (VECTOR*)((MATRIX*)matrix)->t, &flag);
    RotMatrix(&rotation, matrix);
}
