#include "area189_13.h"

u16   D_801F6240[48] ALIGNED(4) = {0x0000, 0x003C, 0x00A0, 0x0104, 0x0140, 0x0000, 0x696E, 0x6966, 0x006E, 0x0000,
                                   0xFF00, 0x0000, 0xFFFF, 0xFE00, 0x00FF, 0xFEFE, 0xFEFF, 0xFFFE, 0xFEFE, 0xFEFE,
                                   0xFEFE, 0xFEFE, 0xFEFD, 0xFDFE, 0xFEFE, 0xFEFC, 0xFCFF, 0xFFFE, 0xFEFB, 0xFBFF,
                                   0xFFFE, 0xFEFA, 0xFAFF, 0x00FE, 0xFFFF, 0x01FF, 0xFF01, 0x0101, 0x0809, 0x0017,
                                   0x4A00, 0x4180, 0x0100, 0x0007, 0x18E0, 0x0000, 0x0000, 0xFF44};
void* D_801F62A0[1] ALIGNED(4)  = {(void*)D_801F62A0};
GuestCallback D_801F62A4[2] ALIGNED(4) = {GUEST_CELL(Area_StartEvent32), GUEST_CELL(Area_StartEvent32Step1)};
/* D_801F62AC */
AreaLoad      g_AreaLoad               = {
    D_801F6285 + 0x13,
    NULL,
    D_801F62A4,
    NULL,
    D_801F62A0,
    NULL,
    NULL,
    NULL,
    D_801F6285 + 0x7,
    NULL,
    NULL,
    NULL,
    0,
    0,
    0,
    0,
    D_801F62A4,
    NULL,
    NULL,
    GUEST_CELL(Area_DesertMapInit),
};
u8 D_801F62F0[4] ALIGNED(4) = {0xFF, 0x00, 0x01, 0x00};
