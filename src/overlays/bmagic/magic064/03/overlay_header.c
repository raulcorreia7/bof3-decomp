#include "magic064_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x168, {{GUEST_FN(BMagic_WeretigerNextMode), GUEST_FN(BMagic_WeretigerUpdate), GUEST_FN(BMagic_WeretigerEnd)}}};
