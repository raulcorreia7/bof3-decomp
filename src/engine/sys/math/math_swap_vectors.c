#include "engine/slus/slus.h"

/* Swaps the two 12-byte triples. */
/* func_8014C47C */
MATCH void MATH_SwapVectors(struct PanelSortItem* a, struct PanelSortItem* b) {
    PanelSortItem held;

    held = *b;
    *b   = *a;
    *a   = held;
}
