#ifndef OVERLAY_ACTOR_TASK_H
#define OVERLAY_ACTOR_TASK_H

#include "types.h"
#include "psx/psyq.h"
#include "sys/actor.h"
extern void Actor_SelectSprite(u32 record_index);
void        Actor_ProjectForDraw(void);
void        Actor_BuildTransformMatrix(MATRIX* matrix);
s32         Actor_GetOwner(void);
s8          Actor_StepScroll(s32 entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script, s32 flags);
s32         Actor_RiseToGround(s32 entry, s32 dir_x, s32 dir_y, s32 vz_start, s16 vz_delta);
s32         Actor_FindFreeField(void);
u16         Actor_ReadState(void);
s32         Actor_ClaimSlot(s32 raw_id, s32 raw_vx, s32 raw_selection, s32 raw_x, s32 raw_y);
s32         Actor_SpawnAt(u8 id, s32 vx, s32 selection, s32 x, s32 y, s32 z);

u8   Actor_FindFreeSpawned(void);
void Actor_Clear(void);
void Actor_Free(u8 record_index);
void Actor_ClearAll(void);
void Actor_Create(u8* request);
void Actor_DispatchAll(void);
/* Actor_SpawnFromRecord */
void Actor_SpawnFromRecord(u8* script);
void Actor_SpawnPartyFromRecord(u8* script);
s32  Actor_GetTurnStep(s32 target_facing);
/* Actor_SetSemiTransparent */
void Actor_SetSemiTransparent(void);

#endif

/* Declarations of the executable and game/00 sources: an overlay that calls these without a prototype compiles the call differently, so they are visible only after ENGINE_LOCAL_DECLS. */
#if defined(ENGINE_LOCAL_DECLS) && !defined(OVERLAY_ACTOR_TASK_H_LOCAL)
#define OVERLAY_ACTOR_TASK_H_LOCAL

s8   Actor_Run(s32 entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script, u8 landing_flags);
void Actor_PlayCueByDistance(u16 cue_id, u16 index);
u32  Actor_RunInteractions(void);
u8   Actor_TurnRandom(Actor* record);
void Actor_SetOptionFlags(u8* script);
void Actor_SpawnSceneActor(s8 actor_slot);
void Actor_ReadValue(void);
void Actor_TossRun(void);
void Actor_TossStart(void);
void Actor_TossLaunch(void);
void Actor_TossFall(void);
void Actor_ClearSelf(void);
void Actor_DrawValueDigits(s16 x, s16 y, u8 unused, u8 palette);
void Actor_StartFacingScript(void);
void Actor_TurnRampClear(s32 index);
void Actor_SpawnNoRoute(u8* script);
void Actor_SpawnBlocker(u8* script);
void Actor_SpawnAttached(u8* script);
void Actor_SpawnVoiced(u8* script);
void Actor_SpawnWithAction(u8* script);
void Actor_SpawnBattleEntry(u8* script);
void Actor_SpawnFromDefRow(u8* script);
void Actor_SpawnAttachedFixedFlags(u8* script);
void Actor_SpawnToss(u8 source_slot);

void Actor_LinkedOffsetRun(void);
void Actor_RockRun(void);
void Actor_RockStart(void);
void Actor_RockWait(void);
void Actor_RockSettle(void);
void Actor_RockEnd(void);
void Actor_RockRest(void);
void Actor_RockClaimCell(void);
void Actor_RockReleaseCamera(void);
bool Actor_RockHit(void);
void Actor_RockSetTarget(s32 step_byte);
s32  Actor_RockIsBlockedAhead(void);
s32  Actor_RockIsBlockedAtEdge(void);
s32  Actor_RockIsPointBlocked(s32 x, s32 y);
s32  Actor_RockIsCellBlocked();

/* One of the 24 shards of a broken model, + n * 0x38. */
typedef struct ShatterShard {
    Vec3S16 pos;
    u8      unk_06[0x0A];
    SVECTOR rotation; /* 0x10 */
    SVECTOR corners[4];
} ShatterShard;

ASSERT_OFFSET(ShatterShard, rotation, 0x10);
ASSERT_OFFSET(ShatterShard, corners, 0x18);
ASSERT_SIZE(ShatterShard, 0x38);

/* The dust state: the puffs' brightness and quad size. */
typedef struct ShatterDust {
    s8  brightness;
    s8  pad_01;
    s16 size;
} ShatterDust;

ASSERT_SIZE(ShatterDust, 0x4);

typedef struct ShatterPuff {
    VECTOR pos;
    VECTOR vel;
} ShatterPuff;

ASSERT_SIZE(ShatterPuff, 0x20);

/* The shatter effect's tables in the area work memory: the 24 shards, then the dust state and its eight puffs. */
typedef struct ShatterWork {
    ShatterShard shards[24]; /* 0x000, ends at 0x540 */
    ShatterDust  dust;       /* 0x540 */
    ShatterPuff  puffs[8];   /* 0x544 */
} ShatterWork;

ASSERT_OFFSET(ShatterWork, dust, 0x540);
ASSERT_OFFSET(ShatterWork, puffs, 0x544);

#define SHATTER_WORK AREA_WORK_AS(ShatterWork)

void Actor_BlockRun(void);
void Actor_BlockStart(void);
void Actor_BlockWait(void);
void Actor_BlockSlide(void);
void Actor_BlockShatter(void);
bool Actor_BlockIsPathBlocked(s32 point_x, s32 point_y);
s32  Actor_BlockIsCellSolid(s16 map_x, s16 map_y);
void Actor_BlockClaimCells(void);
void Actor_BlockReleaseCells(void);
void Actor_ShatterBuildShards(void);
void Actor_ShatterSpinShards(void);
void Actor_ShatterWriteShard(ShatterShard* quad, s16* out);
void Actor_ShatterStartDust(void);
s32  Actor_ShatterDrawPuff(s32* puff, s16 quad_size, u8 brightness);
void Actor_ShatterRunDust(void);
void Actor_FacingCheckRun(void);
void Actor_ValuePopupRun(void);
void Actor_RunTaskMode(void);
#endif
