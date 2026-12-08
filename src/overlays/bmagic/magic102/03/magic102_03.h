#ifndef OVERLAY_BMAGIC_MAGIC102_03_H
#define OVERLAY_BMAGIC_MAGIC102_03_H

/* The bmagic/magic102/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_1F800034 read unsigned: the screen x and y RotTransPers writes. */
extern u16 D_1F800034_U16[2];

/* D_801EEC04 */
extern BMagicCastStepHandlers g_BMagicOverlayModeHandlers;

/* This effect steps the shared tick counter (unk_09) by one per step and advances the magic step at its limit. */
#define EFFECT_TICK_INCREMENT 1
#define EFFECT_TICK_LIMIT     0x10

/* The target cell offset of each facing: a signed x and y byte at facing * 2. */
/* D_801F0C94 */
extern s8 g_BMagicQuakeOriginOffsets[8];
/* Per facing pair (D_801F0CBC >> 1): the divisor of the rise at each step from the target cell. */
extern u8 D_801F0C9C[2][15];

/* The caster's facing, the flag BMagic_QuakeStart raises for encounters 0x1C, 0x23, 0x2F and 0x34, and the target cell the effect starts from. */
extern u8  D_801F0CBC;
extern u8  D_801F0CC0;
extern s16 D_801F0CC4;
extern s16 D_801F0CC8;
extern s8  D_801F0CCC[17][15];
extern s8  D_801F0DCC[16][15];
/* The height of each party member, enemy, field actor, actor row and actor slot over the ground. */
extern s16 D_801F0ECC[3];
extern s16 D_801F0ED4[30];
extern s16 D_801F0F10[4];
extern s16 D_801F0F18[20];
extern s16 D_801F0F40[8];
extern s16 D_801F0F50[8];

/* The map bundle's width, and height byte k of the cell at (row, col). */
#define MAP_BUNDLE_WIDTH                (AREA_MAP_BUNDLE->width)
#define MAP_CELL_CORNER(row, col, k)    (((u8*)AREA_MAP_CELLS)[((col) + (row) * MAP_BUNDLE_WIDTH) * 4 + (k)])

/* The command byte of a scene part word picks the cell record's callback (g_AreaCellDrawHandlers[command]). */
#define PART_COMMAND(word)              ((u8)((word) >> 24))
#define PART_COMMAND_SET(word, command) (((word) & 0xFFFFFF) | ((command) << 24))

void BMagic_QuakeStart(void);
void BMagic_QuakeRumble(void);
void BMagic_QuakeHeave(void);
void BMagic_QuakeEnd(void);

#endif
