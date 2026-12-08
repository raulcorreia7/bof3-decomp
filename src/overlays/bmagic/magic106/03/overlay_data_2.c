#include "magic106_03.h"

u8                         D_801EF9FC[4] ALIGNED(4)     = {0x00, 0x00, 0x00, 0x00};
u8                         D_801EFA00[20] ALIGNED(4)    = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                                           0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
DeathSparkOwnerRow         D_801EFA14[95] ALIGNED(4)    = {{0}};
static u8                  s_gap_801F05F4[4] ALIGNED(4) = {0x00, 0x00, 0x00, 0x00};
/* D_801F05F8 */
BMagicOrbit* g_BMagicOrbit ALIGNED(4)                   = NULL;
