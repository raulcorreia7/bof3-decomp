#include "scena10_00.h"

/* D_801FE97C */
SceneActorCell g_SceneActorDispatch[10] ALIGNED(4) = {GUEST_CELL_AS(SceneActorCallback, Scene_SetupDockParty),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_SetupPartsParty),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_BeginDeisMeeting),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_BeginDockBriefing),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_UnlockPartsHunt),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_PickUpItem),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_BeginShipLaunch),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_BeginShipReturn),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_AdvanceVoyageStep),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_MarkVoyageFlag)};
u8             D_801FE9A4[4] ALIGNED(4)            = {0x00, 0x00, 0x00, 0x00};
GuestCallback  D_801FE9A8[2] ALIGNED(4)            = {
    GUEST_CELL(Scene_BeginCaveTrigger),
    GUEST_CELL(Scene_BeginGaistTalk),
};

/* D_801FE9B0 */
GuestCallback g_Scenario10RunHandlers[6] = {
    GUEST_CELL(Scene_JoinPartyRyuAdultGarrNinaAdult),
    GUEST_CELL(Party_LoadRyuMomo),
    GUEST_CELL(Party_JoinNinaAdult),
    GUEST_CELL(Party_JoinMomo),
    GUEST_CELL(Party_RestoreSavedMembers),
    GUEST_CELL(Scene_RebuildRyuGarrParty),
};

/* D_801FE9C8 */
GuestCallback g_Scenario10DispatchHandlers[4] = {
    GUEST_CELL(Party_RemoveMomo),
    GUEST_CELL(Scene_RemoveMomo),
    GUEST_CELL(Party_KeepOnlyRyuAdult),
    GUEST_CELL(Scene_StashPartyExceptRyuAdult),
};
/* D_801FE9D8 */
u8 g_SceneCameraActorSlot ALIGNED(4) = 0x00;
/* D_801FE9DC */
u8 g_SceneCameraShaking   ALIGNED(4) = 0x00;
