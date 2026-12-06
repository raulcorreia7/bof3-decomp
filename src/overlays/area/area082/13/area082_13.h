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
extern Callback g_AreaAngelTowerRingModeHandlers[];

/* One ring point: the x and y byte offsets from the effect origin. */
extern Vec2S8   D_801F5764[];
/* D_801F576C */
extern Callback g_AreaAngelTowerSpinStepHandlers[];
/* The same ring table's byte base: the spark effect reads its rows as s8 pairs. */
extern s8       D_801F578A[];

u8 Area_StepSparks(void);

extern u8 D_80145EED[3];

/* Set while the ramp reaches its end colour. */
extern u8 D_8014933A;

/* D_801F57D0 */
extern Callback g_AreaAngelTowerSkyStepHandlers[];

/* func_801F393C */
void Area_AddSpark(void);

void Area_AngelTowerRingAim(void);
void Area_AngelTowerRingFall(void);
s32  Area_AngelTowerRingGrow(void);
void Area_AngelTowerRingRise(void);
void Area_AngelTowerRingShrink(void);
void Area_AngelTowerRingStart(void);
void Area_AngelTowerRingWait(void);
void Area_AngelTowerSparkEmit(void);
void Area_AngelTowerSparkRise(void);
void Area_AngelTowerSparkSettle(void);
void Area_AngelTowerSparkShrink(void);
void Area_AngelTowerSparkStart(void);
void Area_AngelTowerSpinStart(void);
void Area_AngelTowerSpinTrailsIn(void);
void Area_AngelTowerSpinTrailsOut(void);
void Area_AngelTowerSpinTurn(void);
void func_801F3C7C(void);
void func_801F3D04(void);
void func_801F3D8C(void);

#endif
