#include "scena15_00.h"

/* D_801FE6EC */
SceneActorCell g_SceneActorDispatch[12] ALIGNED(4) = {GUEST_CELL_AS(SceneActorCallback, Scene_ShowEntityMessage),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_ShowEntityMessage),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_ShowEntityMessage),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_ShowEntityMessage),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_ShowEntityMessage),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_BeginDaunaVision),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_TalkReiRoom),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_TalkGarrRoom),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_TalkNinaRoom),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_TalkMomoRoom),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_TalkPecoRoom),
                                                      GUEST_CELL_AS(SceneActorCallback, Scene_AdvanceActorScript)};
/* D_801FE71C */
u8             g_CampCharacterIds[8] ALIGNED(4)    = {0x08, 0x04, 0x02, 0x05, 0x06, 0x0A, 0x0A, 0x0A};
/* D_801FE724 */
GuestCallback  g_Scenario15RunHandlers[4]          = {
    GUEST_CELL(Party_ReplaceWithRyuReiGarr),
    GUEST_CELL(Party_JoinReiGarr),
    GUEST_CELL(Scene_SetPartyRyuAdultNinaAdultGarr),
    GUEST_CELL(Scene_SetPartyRyuAdultNinaAdultRei),
};

/* D_801FE734 */
GuestCallback g_Scenario15DispatchHandlers[1] = {
    GUEST_CELL(Scene_ModeIdle_801FE574),
};
/* D_801FE738 */
Vec3S32 g_SceneBandVelocity ALIGNED(4)        = {0, 0, 0};
static u8                   s_gap_801FE744[4] = {0x00, 0x00, 0x00, 0x00};
/* D_801FE748 */
u8 g_SceneActorSlot         ALIGNED(4)        = 0x00;
/* D_801FE74C */
u8 g_ScenePulseTimer        ALIGNED(4)        = 0x00;
/* D_801FE750 */
u8 g_SceneShakeActive       ALIGNED(4)        = 0x00;
/* D_801FE754 */
u8 g_SceneShakeShift        ALIGNED(4)        = 0x00;
