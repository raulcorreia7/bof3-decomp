#include "engine/slus/slus.h"

/* Swaps the two 12-byte triples. */
MATCH void MATH_SwapVectors(Vec3S32* a, Vec3S32* b) {
    Vec3S32 held;

    held = *b;
    *b   = *a;
    *a   = held;
}
