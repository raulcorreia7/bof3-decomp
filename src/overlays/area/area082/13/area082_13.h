#ifndef OVERLAY_WORLD02_AREA082_13_H
#define OVERLAY_WORLD02_AREA082_13_H

/* The world02/area082/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"
#include "area/effects.h"

/* The work-window byte offset, row stride and row count this overlay clears. */
#define SCRATCH_COLUMN_OFFSET 0
#define SCRATCH_COLUMN_STRIDE 0x14
#define SCRATCH_COLUMN_COUNT  0x80

/* D_801F5734 */
extern u8 g_AreaAngelTowerRingModeRoutines[];

/* One ring point: the x and y byte offsets from the effect origin. */
extern Vec2S8   D_801F5764[];
/* D_801F576C */
extern Callback g_AreaAngelTowerSpinRoutines[];
/* The same ring table's byte base: the spark effect reads its rows as s8 pairs. */
extern s8       D_801F578A[];

/* func_801F3500 */
void Area_AngelTowerSparkDraw(void);
u8   Area_StepSparks(void);
/* func_801F4430 */
void Area_AngelTowerSpinDrawImage(void);
/* func_801F5388 */
void Area_AngelTowerShadePalette(s32 scale);

/* func_801F5428 */
void Area_DrawGradient(s32 colors);

extern u8 D_80145EED[3];

/* Set while the ramp reaches its end colour. */
extern u8 D_8014933A;

/* D_801F57D0 */
extern Callback g_AreaAngelTowerSkyRoutines[];

/* func_801F393C */
void Area_AddSpark(void);
void func_801F2F50(Vec3S32* pos, s16 a, s16 b, u16 c, u8 d, u8 e);
/* func_801F46C8 */
void Area_AngelTowerDrawTrail(s32 turn, s32 count, s32 angle, s32 height);

#endif
