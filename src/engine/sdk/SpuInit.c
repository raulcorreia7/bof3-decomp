#include "engine/slus/slus.h"

/* Calls _SpuInit with 0. */
MATCH void SpuInit(void) {
    _SpuInit(0);
}
