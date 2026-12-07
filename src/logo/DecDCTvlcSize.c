#include "logo/logo.h"

/* HAND_ASM: an `addi` overflow trap on the size and a branch into the next function, func_801D7568;
 * C89 has neither. */
#if HAND_ASM_MODEL
/* In: `$a0` size. Out: the word at D_801D7544 holds twice the size, or 0x00FFFFFF for a size of 1 or less (func_801D7568, which the branch enters); returns the old word. */
/* func_801D7548 */
HAND_ASM static int DecDCTvlcSize(int size) {
    u32* word;
    u32  old;

    word = (u32*)D_801D7544;
    old  = *word;
    if (size > 1) {
        *word = size * 2;
    } else {
        *word = 0x00FFFFFF;
    }
    return old;
}
#else
INCLUDE_ASM(DecDCTvlcSize);
#endif
