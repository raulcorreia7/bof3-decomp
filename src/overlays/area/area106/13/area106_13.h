#ifndef OVERLAY_WORLD02_AREA106_13_H
#define OVERLAY_WORLD02_AREA106_13_H

/* The world02/area106/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

extern u8 D_801F3E90[];

/* The cell the scene-flag pair selects. */
extern Cell2 D_801F4850[];

/* The four corner vectors RotTransPers4 projects; g_ScratchPadVectors forwards. */

/* The corner x, y and signed depth bytes of the four tiles a quad call draws, the
 * tile ids it walks, and the part word and depth scale of each tile. */
/* A tile corner: x and y and depth, in 128ths of a cell. */
typedef struct Area106Corner {
    u8 x;
    u8 y;
    u8 depth;
} Area106Corner;

ASSERT_SIZE(Area106Corner, 0x3);

extern Area106Corner D_801F3EE8[][4];
extern u8            D_801F3F18[];
extern u32           D_801F3F20[];
extern s8            D_801F3F30[];

/* The quad corner rows: four corners of x, y and depth bytes each. */
extern u8 D_801F3F34[][4][3];

/* The quad part word: the tag in the high half, the tile in the low half. */
#define AREA106_QUAD_PART_WORD ((0xBB00u << 16) | 0x9120u)

/* The bits of a tile word a depth-scaled offset may change. */
#define AREA106_TILE_WORD_MASK (0xFFF8u << 16)

/* The ring centre x and y func_801F33D4 keeps on the scratchpad, read back as unsigned halfwords. */
FAKE_ALIAS_DECL(s16 D_1F800034_S16);
FAKE_ALIAS_DECL(s16 D_1F800036_S16);

void Area_TidalCavesInnerRingStart(void);
void func_801F2CB4(void);
void Area_TidalCavesInnerRingTurn(void);
void Area_TidalCavesInnerRingHold(void);
void func_801F38E8(void);
void Area_PlaceByFlags(void);
void Area_PlaceByFlagPair(void);

s32 Area_TidalCavesInnerStepHook(s32 entry_x, s32 entry_y);

#endif
