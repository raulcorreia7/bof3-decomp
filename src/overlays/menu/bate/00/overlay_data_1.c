#include "bate_00.h"

/* D_801D8720 */
GuestCallback g_MenuBateStep2Sub2StepHandlers[2] ALIGNED(4) = {GUEST_CELL(Menu_BateFadeOutCountdown),
                                                               GUEST_CELL(Menu_BateFadeOutEnd)};
u8            D_801D8728[8] ALIGNED(4)                      = {0x12, 0x27, 0x12, 0x30, 0x00, 0x00, 0x00, 0x00};
u8            D_801D8730[8] ALIGNED(4)                      = {0x12, 0x6F, 0x12, 0xB3, 0x00, 0x00, 0x00, 0x00};
u8            D_801D8738[4] ALIGNED(4)                      = {0x12, 0x20, 0x65, 0x00};
u8            D_801D873C[8] ALIGNED(4)                      = {0x12, 0x81, 0x12, 0x47, 0x65, 0x00, 0x00, 0x00};
u8*           D_801D8744[4]             = {(u8*)D_801D8728, (u8*)D_801D8730, (u8*)D_801D8738, (u8*)D_801D873C};
u8            D_801D8754[16] ALIGNED(4) = {0x08, 0x0A, 0x09, 0x0B, 0x0C, 0x0C, 0x00, 0x00,
                                           0x01, 0x02, 0x02, 0x02, 0x03, 0x03, 0x39, 0x66};
