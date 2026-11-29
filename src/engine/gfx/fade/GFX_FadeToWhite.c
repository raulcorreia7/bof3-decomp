#include "engine/slus/slus.h"

/* Calls GFX_FadeRunWhite with delta 0x800, semi-transparency 1 and order 0. */
/* func_8014EF30 */
MATCH void GFX_FadeToWhite(void) {
    GFX_FadeRunWhite(0x800, 1, 0);
}
