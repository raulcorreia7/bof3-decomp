#ifndef OVERLAY_STATE_MODE_H
#define OVERLAY_STATE_MODE_H

#include "types.h"
#include "sys/actor.h"
void Game_ClearScriptActive(void);

void       Game_RunCampMenu(void);
void       Game_LoadCampMenu(void);
void       Game_RunMain(void);
void       Game_NewGame(void);
void       Game_RequestAreaChange(u16 area_id, u32 entry_x, u32 entry_y, u8 entry_facing);
void       Game_ScenarioUpdate(void);
void       Game_ScenarioDispatchRecord(Actor* record);
s8         Game_ScenarioCall(u16 handler_arg0, u16 handler_arg1);
void       Game_UpdateScene(void);
/* Game_ReadCommand */
s32        Game_ReadCommand(u8* command_stream);
/* Game_ProjectWorldPoint */
void       Game_ProjectWorldPoint(const void* world_position, void* screen_xy, void* projection);
/* Game_GetInput */
bool       Game_GetInput(void);
void       Game_RewardZenny(s32 zenny);
/* Game_FindPartyMemberAt */
s8         Game_FindPartyMemberAt(s32 pos_x, s32 pos_y, s32 range_mode);
/* func_8015C088; int with no value returned (see its definition) */
extern s32 Game_SetScriptActive(void);

#endif

/* Declarations of the executable and game/00 sources: an overlay that calls these without a prototype compiles the call differently, so they are visible only after ENGINE_LOCAL_DECLS. */
#if defined(ENGINE_LOCAL_DECLS) && !defined(OVERLAY_STATE_MODE_H_LOCAL)
#define OVERLAY_STATE_MODE_H_LOCAL

void Game_UpdateAreaLoad(void);
void Game_UpdateField(void);
void Game_MenuUpdate(void);
void Game_MenuLoad(void);
void Game_MenuReturn(void);
void Game_UpdateBattle(void);
void Game_ScrollToParty(void);
void Game_ReturnFromBattle(void);
void Game_CameraLookUpdate(void);
void Game_CameraLookEnd(void);
void Game_ShopUpdate(void);
void Game_ShopLoadOverlay(void);
void Game_ShopReturn(void);
void Game_FishingUpdate(void);
void Game_FishingEnd(void);
void Game_FishingReturn(void);
void Game_AbilityMenuUpdate(void);
void Game_AbilityMenuLoad(void);
void Game_AbilityMenuReturn(void);
void Game_ShisuUpdate(void);
void Game_ShisuLoad(void);
void Game_ShisuReturn(void);
void Game_SceneCameraUpdate(void);
void Game_RunScene(void);
void Game_SceneCameraOrbit(void);
void Game_SceneCameraEnd(void);
void Game_UpdateClock(void);
void Game_EaseCameraToRest(void);
void Game_RunSceneFrame(void);
void Game_MenuUpdateFrame(void);
void Game_AbilityMenuUpdateFrame(void);
void Game_ShisuUpdateFrame(void);
void Game_FadeDispatchWhite(void);
void Game_FadeStartWhite(void);
void Game_FadeDispatchBlack(void);
void Game_FadeStartBlack(void);
s8   Game_CallArea(s32 handler_x, s32 handler_y);
void Game_LeaderSwitchRun(void);
void Game_LeaderSwitchEnd(void);
void Game_MenuRequest(void);
void Game_MenuWaitClose(void);
bool Game_LeaderSwitchRequest(void);
bool Game_MenuRequestField(void);
bool Game_CameraLookRequest(void);
bool Game_SceneCameraRequest(void);
s8   Game_FindRockAhead(s32 route_index, s32 route_flags);
bool Game_RequestPersonalAction(void);
bool Game_RequestRockKick(s32 walk_speed);
bool Game_RequestGarrPush(void);
s32  Game_HasVitalItem(u8** cursor);
s32  Game_HasPartyFlag(u8** cursor);
void Game_EnterArea(u16 area_id, u32 entry_x, u32 entry_y, u8 entry_facing);
void Game_LeaderSwitchGather(void);
void Game_LeaderSwitchSpinDarken(void);
void Game_LeaderSwitchSpinRestore(void);

#endif
