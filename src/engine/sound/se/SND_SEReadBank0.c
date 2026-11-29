#include "engine/slus/slus.h"

/* Bank 0's SE reader: loads SE g_SndSERecord of the bank into layer 0. */
/* func_8015E994 */
MATCH void SND_SEReadBank0(void) {
    SLUS_READ_BANK_SE(0, g_SndBankSE[0], g_SndBankHeaders[0]);
}
