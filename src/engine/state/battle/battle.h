#ifndef OVERLAY_STATE_BATTLE_H
#define OVERLAY_STATE_BATTLE_H

#include "types.h"

void Game_BattleStartScripted(u8 mode_byte);

#endif

/* Declarations of the executable and game/00 sources: an overlay that calls these without a prototype compiles the call differently, so they are visible only after ENGINE_LOCAL_DECLS. */
#if defined(ENGINE_LOCAL_DECLS) && !defined(OVERLAY_STATE_BATTLE_H_LOCAL)
#define OVERLAY_STATE_BATTLE_H_LOCAL

void Game_BattleTurnToEncounter(void);
void Game_BattleLoadPartySprites(void);
void Game_BattleWalkToEncounter(void);
void Game_BattleLoadArchive(void);
void Game_BattleBeginEntrance(void);
void Game_BattleQueueEncounterTurns(void);
bool Game_BattleLoadPartyScripts(void);
bool Game_BattleWalkMembersIn(void);
void Game_BattlePlaceMembers(void);
void Game_BattleSetEncounterSpot(s32 x, s32 y, s32 party_slot);
bool Game_BattleIsPartyInPlace(void);
void Game_BattleScrollToLeader(void);
void Game_BattleRunPartyAnims(void);
void Game_BattlePlaceFieldMembers(void);

void Game_BattleStartEncounter(s32 origin_x, s32 origin_y, s32 scroll_mode);

#endif
