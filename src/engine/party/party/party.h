#ifndef OVERLAY_PARTY_PARTY_H
#define OVERLAY_PARTY_PARTY_H

#include "types.h"

u8          Party_CountOrder(u8 order);
u8          Party_CountOrder(u8 mode);
/* The executable's character, item and party functions, in address order. */
extern void Party_BattlersHide(void);
u8          Party_CountAbilities(u8 character_index, u8 ability_type, u8 mode);
bool        Party_SpendZenny(u32 amount, s32 unused);
s32         Party_AddZenny(s32 amount, s32 skip_earned);
void        Party_MemberLoadSprite(s32 character_id, s32 party_slot);
void        Party_BattlersBuild(u32 order);
/* Party_LoadPalettes */
void        Party_LoadPalettes(void);
s32         Party_MemberJoin(s32 char_id);
/* Party_MemberRemove */
void        Party_MemberRemove(s32 character_id);
/* Party_TickConfusion */
void        Party_TickConfusion(void);
/* func_80166AE4: type table for (source slot, group, table type) */
u8*         Party_GetAbilities(u32 formation_index, u32 ability_type, u32 mode);
void        Party_BattlersClearState(s32 character_index);

#endif

/* Declarations of the executable and game/00 sources: an overlay that calls these without a prototype compiles the call differently, so they are visible only after ENGINE_LOCAL_DECLS. */
#if defined(ENGINE_LOCAL_DECLS) && !defined(OVERLAY_PARTY_PARTY_H_LOCAL)
#define OVERLAY_PARTY_PARTY_H_LOCAL

void Party_BattlersShow(void);
void Party_BattlersReset(void);
void Party_BattlersClearActive(void);
bool Party_CanSwitchLeader(void);
void Party_MemberSwap(u32 slot_a, u32 slot_b, u32 skip_state);
void Party_BattlersSwapRows(s32 slot_a, s32 slot_b, s32 skip_state);
void Party_RunLeader(void);
void Party_RunMoveStep(void);
void Party_ScriptWalkRun(void);
void Party_ScriptWalkAlign(void);
void Party_ScriptWalkRead(void);
void Party_ScriptWalkMove(void);
void Party_ScriptWalkWaitMessage(void);
void Party_ScriptWalkFadeOut(void);
void Party_ScriptWalkFadeIn(void);
void Party_AttachRun(void);
void Party_FadeInRun(void);
void Party_FadeInStart(void);
void Party_FadeInWait(void);
void Party_JumpRun(void);
void Party_JumpStart(void);
void Party_JumpLaunch(void);
void Party_JumpTravel(void);
void Party_JumpFall(void);
void Party_JumpLand(void);
void Party_LadderTransitRun(void);
void Party_LadderUpRun(void);
void Party_LadderUpGrab(void);
void Party_LadderUpLeave(void);
void Party_LadderUpEnter(void);
void Party_LadderUpClimb(void);
void Party_LadderUpDismount(void);
void Party_LadderUpExitBegin(void);
void Party_LadderUpExit(void);
void Party_LadderDownRun(void);
void Party_LadderDownApproachBegin(void);
void Party_LadderDownApproach(void);
void Party_LadderDownTurn(void);
void Party_LadderDownTurnWait(void);
void Party_LadderDownLower(void);
void Party_LadderDownLeave(void);
void Party_LadderDownEnter(void);
void Party_LadderDownDescend(void);
void Party_LadderDownDismount(void);
void Party_LadderWaitFadeIn(void);
void Party_WalkTransitRun(void);
void Party_WalkExitBegin(void);
void Party_WalkExit(void);
void Party_WalkEnterBegin(void);
void Party_WalkEnterFadeWait(void);
void Party_WalkEnter(void);
void Party_CellWalkRun(void);
void Party_CellWalkStart(void);
void Party_CellWalkMove(void);
void Party_CellWalkEnd(void);
void Party_FallThroughRun(void);
void Party_FallThroughStart(void);
void Party_FallThroughSpin(void);
void Party_FloorDamageRun(void);
void Party_FloorDamageStart(void);
void Party_FloorDamageBlink(void);
void Party_RunFollower(void);
s32  Party_StartCellWalk(void);
s32  Party_StartFallThrough(void);
void Party_FloorDamageApply(u8 damage_index);
void Party_FlashDamage(s32 color_index);
s32  Party_StartFloorDamage(s32 wanted_code, s32 damage_index, s32 find_facing);

void Party_RunFrame(void);
s32  Party_MemberAdd(u8 character_id);

#endif
