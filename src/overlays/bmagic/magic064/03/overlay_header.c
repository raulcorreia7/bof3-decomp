#include "magic064_03.h"

/* D_801EEC00 */
MagicModule g_BMagicModule = {
    0x168, {{(Callback)BMagic_WeretigerNextMode, (Callback)BMagic_WeretigerUpdate, (Callback)BMagic_WeretigerEnd}}};
