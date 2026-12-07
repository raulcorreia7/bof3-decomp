#include "engine/slus/slus.h"

/* HAND_ASM: PsyQ startup code that ends by falling through into stup1 with no epilogue; C89 cannot emit a function with no return path. */
#if HAND_ASM_MODEL
/* Out: the words from g_SysStartupReturn up to D_80190C60 are zero; the original then falls into stup1, which has no C model. */
/* func_8014AA0C */
HAND_ASM static void stup2(void) {
    u32* word;

    word = &g_SysStartupReturn;
    do {
        *word++ = 0;
    } while (word < &D_80190C60);
}
#else
INCLUDE_ASM(stup2);
#endif
