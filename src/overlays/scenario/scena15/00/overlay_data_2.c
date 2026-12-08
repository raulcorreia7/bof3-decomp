#include "scena15_00.h"

SceneActorCallback g_SceneActorDispatch[12] ALIGNED(4) = {(SceneActorCallback)Scene_ShowEntityMessage, (SceneActorCallback)Scene_ShowEntityMessage, (SceneActorCallback)Scene_ShowEntityMessage,
                                                          (SceneActorCallback)Scene_ShowEntityMessage, (SceneActorCallback)Scene_ShowEntityMessage, (SceneActorCallback)Scene_BeginDaunaVision,
                                                          (SceneActorCallback)Scene_TalkReiRoom,       (SceneActorCallback)Scene_TalkGarrRoom,      (SceneActorCallback)Scene_TalkNinaRoom,
                                                          (SceneActorCallback)Scene_TalkMomoRoom,      (SceneActorCallback)Scene_TalkPecoRoom,      (SceneActorCallback)Scene_AdvanceActorScript};
u8                 g_CampCharacterIds[8] ALIGNED(4)    = {0x08, 0x04, 0x02, 0x05, 0x06, 0x0A, 0x0A, 0x0A};
Callback D_801FE724[5] ALIGNED(4) = {(Callback)Party_ReplaceWithRyuReiGarr, (Callback)Party_JoinReiGarr, (Callback)Scene_SetPartyRyuAdultNinaAdultGarr, (Callback)Scene_SetPartyRyuAdultNinaAdultRei,
                                     (Callback)Scene_ModeIdle_801FE574};
Vec3S32 g_SceneBandVelocity ALIGNED(4)        = {0, 0, 0};
static u8                   s_gap_801FE744[4] = {0x00, 0x00, 0x00, 0x00};
u8 g_SceneActorSlot         ALIGNED(4)        = 0x00;
u8 g_ScenePulseTimer        ALIGNED(4)        = 0x00;
u8 g_SceneShakeActive       ALIGNED(4)        = 0x00;
u8 g_SceneShakeShift        ALIGNED(4)        = 0x00;
