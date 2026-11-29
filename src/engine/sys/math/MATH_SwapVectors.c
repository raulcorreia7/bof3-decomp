#include "engine/slus/slus.h"

/* swaps the two 12-byte triples.
 */
/* func_8014C47C */
MATCH void MATH_SwapVectors(Vec3S32* a, Vec3S32* b) {
    Vec3S32 temp;

    temp = *b;
    *b   = *a;
    *a   = temp;
}
