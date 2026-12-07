#include "engine/slus/slus.h"

/* HAND_ASM: the return-zero tail of libgte SquareRoot0, which branches here; no function of its own, and GCC 2.7.2 writes `move $v0, $zero` for a zero return, not this `addiu`. */
#if HAND_ASM_MODEL
/* Out: `$v0` = 0, the value SquareRoot0 returns when it branches here. */
/* func_80178764 */
HAND_ASM static s32 SquareRoot0_ReturnZero(void) {
    return 0;
}
#else
INCLUDE_ASM(SquareRoot0_ReturnZero);
#endif
