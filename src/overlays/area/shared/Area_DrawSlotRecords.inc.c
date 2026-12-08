/* Draws the sixteen 0x2C-byte records of AREA_BURST_WORK->spins with DRAW_SLOT, turning each record's angle by 0x10. */
/* AREA_DRAW_SLOT_RECORDS (area098 0x801F5940, area188 0x801F44B4) */
#define AREA_DRAW_SLOT_RECORDS(DRAW_SLOT)                                                \
    MATRIX matrix;                                                                       \
    sptr   spin;                                                                         \
    u16*   angle;                                                                        \
    s32    i;                                                                            \
    GFX_AddDitheredDrawMode(2, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100)); \
    Camera_SetMatrix(&matrix);                                                           \
    spin  = (sptr)AREA_BURST_WORK->spins;                                                \
    i     = 0;                                                                           \
    angle = &AREA_BURST_WORK->spins[0].spin_angle;                                       \
    do {                                                                                 \
        DRAW_SLOT((const SpinEffect*)spin);                                              \
        spin += 0x2C;                                                                    \
        *angle += 0x10;                                                                  \
        i += 1;                                                                          \
        angle += sizeof(SpinEffect) / sizeof(u16);                                       \
    } while ((i & BYTE_MASK) < 0x10U);
