#ifndef OVERLAY_WORLD04_AREA197_13_H
#define OVERLAY_WORLD04_AREA197_13_H

/* The world04/area197/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"
#include "area/effects.h"
/* The state handler banks the step dispatchers index. */
/* D_801F431C */
extern u8       g_AreaChimeraShardsModeRoutines[];
/* D_801F4368 */
extern Callback g_AreaChimeraFloorRoutines[];

/* The scratchpad work row and the published record the step paths read. */

/* The character work record, viewed as bytes here. */

/* The area-flag bit store. */
/* D_801F4A2C */
extern PartyMemberMessages g_PartyMemberMessages[7];
/* D_801F4A80 */
extern Callback            g_AreaSubStepRoutines[];
/* The two-byte step table the falling path indexes. */
extern s8                  D_801F4A88[];
/* func_801F2FC4 */
s32                        Area_ChimeraMoveChips(void);
/* func_801F30E4 */
void                       Area_ChimeraClearChips(void);
/* func_801F3110 */
void                       Area_ChimeraInitChips(u16 start, u16 end, Vec3S32* from, Vec3S32* to);
/* func_801F3368 */
s32                        Area_ChimeraMoveDots(void);

/* func_801F3474 */
void Area_ChimeraClearDots(void);

/* The image's step passes. */
/* func_801F3768 */
void Area_ChimeraDrawFloor(s32 shade, s32 rise);

/* The seeded sparks' launch speed, lifetime and shade; the dropped rows fall
 * twice as fast. */
#define AREA_SPARK_SPEED     0x1000
#define AREA_DROP_SPEED      0x2000
#define AREA_SPARK_LIFE_BASE 0x18
#define AREA_SPARK_SHADE     0x48

extern TriangleOffset D_801F4328[];

/* func_801F2E74 */
void Area_ChimeraDrawChip(SparkParticle* spark);

/* The dropped sparks follow the sparks at AREA_WORK. */
#define AREA_SPARK_ROW_COUNT 128
#define AREA_DROP_COUNT      128
#define AREA_DROP_ROWS       (AREA_WORK + AREA_SPARK_ROW_COUNT * sizeof(SparkParticle))

/* One dropped spark: it falls and bounces like an SparkParticle. */
typedef struct AreaDropParticle {
    EffectSlotHeader header;
    VECTOR           velocity; /* 0x04 */
    VECTOR           pos;      /* 0x14 */
} AreaDropParticle;

ASSERT_OFFSET(AreaDropParticle, velocity, 0x04);
ASSERT_OFFSET(AreaDropParticle, pos, 0x14);
ASSERT_SIZE(AreaDropParticle, 0x24);

/* func_801F32A4 */
void Area_ChimeraDrawDot(Actor* actor);

#endif
