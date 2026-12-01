#ifndef OVERLAY_BMAGIC_MAGIC114_03_H
#define OVERLAY_BMAGIC_MAGIC114_03_H

/* The bmagic/magic114/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern s16      D_1F800016;
extern s16      D_1F800018;
extern Callback D_801EEC04[];
extern s32      D_801F11F4[][2];
extern Callback D_801F1230[];

/* func_800AF0F8 */
void Battle_CellAddPrims(s32 pos_x, s32 pos_y, s32* values, u8* base, u8 count, u8 size, u8 seed);
/* func_801EF280 */
void BMagic_FireWhipDrawTriangle(s32* values);
/* func_801F0FBC */
void BMagic_FireWhipDrawRays(void);

void       BMagic_FireWhipSetModelMatrix(void);
extern u16 g_BattleEffectPalette[256];

#endif
