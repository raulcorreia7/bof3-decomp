#ifndef OVERLAY_WORLD02_AREA108_14_H
#define OVERLAY_WORLD02_AREA108_14_H

/* The world02/area108/14 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "common/geometry.h"
#include "overlays/area/shared/AreaSprite.h"
#include "overlays/area/worlds/world02.h"
#include <rand.h>

/* The vertex rows and the per-row transform state the stage animates. */
#define AREA_ZOMBIE_DRAGON_SHARDS 16
#define AREA_ZOMBIE_DRAGON_PIECES 55

/* The zombie dragon's tables: the 16 shards, then the transform state and the split vertex row of each of its 55 model
 * pieces; each table starts where the one before ends. */
typedef struct AreaZombieDragonWork {
    AreaSprite    shards[AREA_ZOMBIE_DRAGON_SHARDS];   /* 0x000, ends at 0x280 */
    AreaTransform states[AREA_ZOMBIE_DRAGON_PIECES];   /* 0x280, ends at 0x7A8 */
    AreaVertex    vertices[AREA_ZOMBIE_DRAGON_PIECES]; /* 0x7A8 */
} AreaZombieDragonWork;

ASSERT_OFFSET(AreaZombieDragonWork, states, 0x280);
ASSERT_OFFSET(AreaZombieDragonWork, vertices, 0x7A8);

#define AREA_ZOMBIE_DRAGON_WORK AREA_WORK_AS(AreaZombieDragonWork)

#define AREA108_VERTEX_DEST     ((u8*)AREA_ZOMBIE_DRAGON_WORK->vertices)
#define AREA108_STATE_BASE      AREA_ZOMBIE_DRAGON_WORK->states
#define AREA108_STATE_OFFSET    ((u16*)&AREA_ZOMBIE_DRAGON_WORK->states[0].base_z)

/* The cell the party leader's choice commits and the bit the event sets. */
extern s16 D_80147B26[];

/* A map cell and a facing: the spots the leader stands on to pick a branch (Area_ZombieDragonPlaceScene). */
typedef struct AreaFacingCell {
    u8 x;
    u8 y;
    u8 facing;
} AreaFacingCell;

ASSERT_SIZE(AreaFacingCell, 0x03);

extern AreaFacingCell D_801F636C[];

/* The variant byte the cancel path stores in the game-overlay state. */
#define AREA_RESET_SELECTION 0x04

/* One placement row: a whole coordinate per axis and whether it sits half a cell on. */
typedef struct AreaPosEntry {
    u8 x;
    u8 x_half;
    u8 y;
    u8 y_half;
} AreaPosEntry;

ASSERT_SIZE(AreaPosEntry, 0x04);

/* Place the actor on the row of `table` that the current stage number selects. */
#define AREA_PLACE_ACTOR(table)                                          \
    do {                                                                 \
        u32 i = (u8)(g_PartyActors[1].unk_77 - 1);                       \
                                                                         \
        COORD_INT(SELF(Actor)->pos.x)  = (table)[i].x;                   \
        COORD_FRAC(SELF(Actor)->pos.x) = ((table)[i].x_half != 0) << 15; \
        COORD_INT(SELF(Actor)->pos.y)  = (table)[i].y;                   \
        COORD_FRAC(SELF(Actor)->pos.y) = ((table)[i].y_half != 0) << 15; \
    } while (0)

/* The game-overlay state bytes the cancel path resets. */
/* D_801F56E8 */
extern Callback g_AreaZombieDragonShardsModeHandlers[];
extern Callback D_801F56F4[];
/* D_801F56FC */
extern Callback g_AreaZombieDragonDiscModeHandlers[];
/* D_801F63C4 */
extern Callback g_AreaSubStepHandlers[];
extern Pos2     D_801F63DC[];

extern u8* D_801F63EC;

/* The stage quad's tile, palette and luminance word: the timer's top bits raise its luminance. */
#define AREA108_QUAD_WORD ((0x2510u << 16) | 0x0100u)

extern AreaPosEntry D_801F637C[];

extern AreaPosEntry D_801F63A0[];

/* One row of the sample track the stage event steps: the twelve samples and the three weights
 * that add to them. */
typedef struct SceneSampleTrack {
    u8  unk_00[2];
    u16 sample[12];
    s16 weight[3];
    u8  unk_20[8];
} SceneSampleTrack;

ASSERT_OFFSET(SceneSampleTrack, sample, 0x02);
ASSERT_OFFSET(SceneSampleTrack, weight, 0x1A);
ASSERT_SIZE(SceneSampleTrack, 0x28); /* the same 0x28 row as scena00's SceneSample */

/* The staged actor rows: the event scrolls to row 1 and tints row 0. */

/* The sample rows the event fades: the row count, the event flag byte and the rows. */
typedef struct SceneSampleSet {
    s8                count;
    u8                unk_01[2];
    u8                flags;
    SceneSampleTrack* tracks;
} SceneSampleSet;

ASSERT_OFFSET(SceneSampleSet, flags, 0x03);
ASSERT_OFFSET(SceneSampleSet, tracks, 0x04);
ASSERT_SIZE(SceneSampleSet, 0x8);

extern SceneSampleSet D_801F6298;

/* The four trigger cells the stage event matches: the cell, the facing and the scene flag to toggle. */
typedef struct Area108Trigger {
    u8 x;
    u8 y;
    u8 facing;
    u8 flag;
} Area108Trigger;

ASSERT_SIZE(Area108Trigger, 0x04);

/* The trigger cell count the stage event walks. */
#define AREA108_TRIGGER_COUNT 4

extern Area108Trigger D_801F63CC[];

void Area_ClearFollowerAndSelf(void);
void Area_ZombieDragonDiscEnd(void);
s32  Area_ZombieDragonDiscFade(void);
void Area_ZombieDragonDiscGrow(void);
void Area_ZombieDragonDiscHold(void);
void Area_ZombieDragonDiscShrink(void);
void Area_ZombieDragonDiscWaitCue(void);
void Area_ZombieDragonShardDrift(void);
void Area_ZombieDragonShardFly(void);
void Area_ZombieDragonShardsBurst(void);
void Area_ZombieDragonShardsStart(void);
void func_801F36E8(void);
void Area_FadeActorInit(void);
s32  func_801F4C28(void);

#endif
