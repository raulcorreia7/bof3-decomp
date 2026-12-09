#include "area/map.h"

/* Payload data: no stack prologue and no `jr $ra` in the block. */
u8       D_801F2C00[4]        = {0xF2, 0x00, 0x00, 0x00};
/* D_801F2C04 */
u8       g_AreaExits[12]      = {0x09, 0x08, 0x17, 0x00, 0x00, 0x4A, 0x80, 0x41, 0x00, 0x01, 0x07, 0x00};
/* D_801F2C10 */
u8       g_AreaSetupStream[4] = {0xFF, 0x00, 0x00, 0x00};
/* D_801F2C14 */
u8*      g_AreaScripts[1]     = {(u8*)g_AreaScripts};
/* g_AreaLoad */
AreaLoad g_AreaLoad           = {g_AreaSetupStream,
                                 NULL,
                                 (u8*)&g_AreaLoad,
                                 NULL,
                                 (u8*)g_AreaScripts,
                                 NULL,
                                 NULL,
                                 NULL,
                                 g_AreaExits,
                                 NULL,
                                 NULL,
                                 NULL,
                                 0,
                                 0,
                                 0,
                                 0,
                                 NULL,
                                 NULL,
                                 NULL,
                                 NULL};
