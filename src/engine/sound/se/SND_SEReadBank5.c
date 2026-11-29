#include "engine/slus/slus.h"

/* Bank 5's SE reader: loads SE g_SndSERecord of the bank into layer 0. */
/* func_8016081C */
MATCH void SND_SEReadBank5(void) {
    SLUS_READ_BANK_SE(5, g_SndBankSE[5], g_SndBankHeaders[5]);
}
