#ifndef OVERLAY_AREA_COLLISION_H
#define OVERLAY_AREA_COLLISION_H

#include "types.h"

s16         Area_HeightSample(s32 x, s32 y);
/* Area_HeightGet */
s32         Area_HeightGet(s32 x, s32 y, u8 mode);
extern void Area_HeightEnableOffset(void);
s16         Area_HeightRead(s32 x, s32 y);
s16         Area_HeightReadStep(s32 x, s32 y, u8 mode);
void        Area_HeightSet(s32 x, s32 y, u8 value);
void        Area_HeightSyncScroll(void);

#endif

/* Declarations of the executable and game/00 sources: an overlay that calls these without a prototype compiles the call differently, so they are visible only after ENGINE_LOCAL_DECLS. */
#if defined(ENGINE_LOCAL_DECLS) && !defined(OVERLAY_AREA_COLLISION_H_LOCAL)
#define OVERLAY_AREA_COLLISION_H_LOCAL

s8   Area_IsStepBlocked(s32 handler_x, s32 handler_y);
s32  Area_CellIsBlocked(s16 cell_x, s16 cell_y);
void Area_Climb(void);
void Area_ClimbMount(void);
void Area_ClimbMountApproachBeginStep(void);
void Area_ClimbMountApproachStep(void);
void Area_ClimbMountTurnStep(void);
void Area_ClimbMountTurnWaitStep(void);
void Area_ClimbMountLowerStep(void);
void Area_ClimbLadder(void);
void Area_ClimbDismount(void);
void Area_ClimbDismountBeginStep(void);
void Area_ClimbDismountRiseStep(void);
void Area_ClimbDismountExitBeginStep(void);
void Area_ClimbDismountExitStep(void);
void Area_ClimbFollower(void);
void Area_ClimbFollowerLadder(void);
void Area_ClimbStartGrab(void);
void Area_ClimbMountApproachBegin(void);
s32  Area_ClimbMountApproach(void);
bool Area_ClimbMountTurn(void);
bool Area_ClimbMountTurnWait(void);
s32  Area_ClimbMountLower(void);
void Area_ClimbDismountBegin(void);
s32  Area_ClimbDismountRise(void);
bool Area_ClimbDismountExitBegin(void);
s32  Area_ClimbDismountExit(void);
void Area_ClimbUp(void);
void Area_ClimbDown(void);
void Area_ClimbJumpOff(void);

#endif
