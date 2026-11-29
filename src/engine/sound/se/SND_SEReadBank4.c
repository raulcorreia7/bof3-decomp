#include "engine/slus/slus.h"

/* Bank 4's SE reader: loads SE g_SndSERecord of the bank into layer 0. */
/* func_80160200 */
MATCH void SND_SEReadBank4(void) {
    SLUS_READ_BANK_SE(4, g_SndBankSE[4], g_SndBankHeaders[4]);
}
