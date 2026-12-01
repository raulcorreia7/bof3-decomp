#ifndef OVERLAY_ACTOR_MOTION_H
#define OVERLAY_ACTOR_MOTION_H

#include "types.h"
#include "sys/actor.h"

void Actor_ClearVelocity(void);
s8   Actor_MovementInit(s32 entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script, s32 flags);
s8   Actor_MovementStep(s32 entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script, u8 flags);
void Actor_ApplyVelocity(void);
/* Actor_MovementUpdate */
void Actor_MovementUpdate(void);
/* Actor_IsInRange */
u8   Actor_IsInRange(s32 pos_x, s32 pos_y, s16 z, s32 reach, Actor* record);
/* Actor_FindInRange */
s8   Actor_FindInRange(s32 pos_x, s32 pos_y, s32 range_mode);

#endif

/* Declarations of the executable and game/00 sources: an overlay that calls these without a prototype compiles the call differently, so they are visible only after ENGINE_LOCAL_DECLS. */
#if defined(ENGINE_LOCAL_DECLS) && !defined(OVERLAY_ACTOR_MOTION_H_LOCAL)
#define OVERLAY_ACTOR_MOTION_H_LOCAL

void Actor_RunWander(Actor* record);
void Actor_RunFlee(Actor* entity);
void Actor_RunChase(Actor* record);
void Actor_RunWanderHome(Actor* record);
void Actor_RunRoute(void* entity);
void Actor_RunRequestScript(u8* record);
bool Actor_IsAheadInHomeBox(Actor* actor);
s32  Actor_PaceFree(s32 unused, s32 divisor, s32 flag_bits);
s32  Actor_PaceByPartyStep(Actor* value_a, s32 value_b, u8 flag_bits);
s32  Actor_PaceByPartyStepDouble(Actor* value_a, s32 value_b, u8 flag_bits);
s32  Actor_PaceByPartyStepBit1(s32 value_a, s32 value_b, s32 flag_bits);
void Actor_RunRouteWait(void* record);
void Actor_StartRouteWait(void* unused);
void Actor_RunMode(s32 step_index);
u8   Actor_FindFreeFacing(Actor* entity);
u8   Actor_PickFleeFacing(Actor* actor);
u8   Actor_PickChaseFacing(Actor* entity);
u8   Actor_PickFacingByLeaderDistance(Actor* entity, u8 route_step);
void Actor_RunAttach(void* work_index);
bool Actor_IsAheadOccupied(Actor* record);
void Actor_RunTurn(Actor* entity);

void Actor_ResetMotion(void);
void Actor_RequestRoute(u8 route_index);
void Actor_SnapFacing(u8 first_facing, u8 second_facing, u8 facing);
void Actor_Move(void);
#endif
