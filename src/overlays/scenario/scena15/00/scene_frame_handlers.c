#include "scena15_00.h"

/* D_801FE66C */
PORT(const)
Callback g_SceneFrameHandlers[SCENE_FRAME_HANDLER_COUNT] = {Scene_ModeStart, Scene_ModeEnterArea, Scene_ModeRun};

/* D_801FE678 */
PORT(const)
Callback g_SceneStateHandlers[SCENE_STATE_HANDLER_COUNT] = {
    Scene_ModeIdle,         Scene_RunDesertGuide,      Scene_RunSampleFight, Scene_RunStationVisions,
    Scene_CharacterSwapRun, Scene_TeepoMyriaFightsRun, Scene_RunMyriaBattle};

/* D_801FE694 */
u8 g_MyriaActorSpawns[SCENA15_MYRIA_ACTOR_SPAWNS_COUNT] = {
    0x00, 0x03, 0x04, 0x00, 0x03, 0x03, 0x00, 0x32, 0x00, 0x29, 0x04, 0x02, 0x00, 0x48, 0xFF, 0xFF, 0x08, 0x00,
    0x03, 0x07, 0x00, 0x03, 0x03, 0x05, 0x33, 0x05, 0x29, 0x04, 0x02, 0x00, 0x48, 0xFF, 0xFF, 0x09, 0x00, 0x03,
    0x08, 0x00, 0x03, 0x03, 0x05, 0x35, 0x05, 0x28, 0x04, 0x02, 0x00, 0x58, 0xFF, 0xFF, 0x0A, 0x00};
/* D_801FE6C8 */
u8 g_MyriaPartySpawns[SCENA15_MYRIA_PARTY_SPAWNS_COUNT] = {
    0x67, 0x04, 0x03, 0x03, 0x05, 0x33, 0x05, 0x25, 0x04, 0x02, 0x00, 0x40, 0x00, 0x00, 0x06, 0x01,
    0x67, 0x02, 0x03, 0x03, 0x05, 0x33, 0x05, 0x27, 0x04, 0x02, 0x00, 0x42, 0x00, 0x00, 0x07, 0x02};
/* D_801FE6E8 */
s8 g_SceneShakeOffsets[SCENE_SHAKE_OFFSET_COUNT] = {0, 1, 0, -1};

/* D_801FE6EC */
SCENE_ACTOR_THUNK_1(Scene_ShowEntityMessage, Actor*);
SCENE_ACTOR_THUNK_0(Scene_BeginDaunaVision);
SCENE_ACTOR_THUNK_1(Scene_TalkReiRoom, void*);
SCENE_ACTOR_THUNK_1(Scene_TalkGarrRoom, void*);
SCENE_ACTOR_THUNK_1(Scene_TalkNinaRoom, void*);
SCENE_ACTOR_THUNK_1(Scene_TalkMomoRoom, void*);
SCENE_ACTOR_THUNK_1(Scene_TalkPecoRoom, void*);
SCENE_ACTOR_THUNK_1(Scene_AdvanceActorScript, void*);

SceneActorCallback g_SceneActorDispatch[SCENE_ACTOR_DISPATCH_COUNT] ALIGNED(4) = {
    SCENE_ACTOR_BIND(Scene_ShowEntityMessage), SCENE_ACTOR_BIND(Scene_ShowEntityMessage),
    SCENE_ACTOR_BIND(Scene_ShowEntityMessage), SCENE_ACTOR_BIND(Scene_ShowEntityMessage),
    SCENE_ACTOR_BIND(Scene_ShowEntityMessage), SCENE_ACTOR_BIND(Scene_BeginDaunaVision),
    SCENE_ACTOR_BIND(Scene_TalkReiRoom),       SCENE_ACTOR_BIND(Scene_TalkGarrRoom),
    SCENE_ACTOR_BIND(Scene_TalkNinaRoom),      SCENE_ACTOR_BIND(Scene_TalkMomoRoom),
    SCENE_ACTOR_BIND(Scene_TalkPecoRoom),      SCENE_ACTOR_BIND(Scene_AdvanceActorScript)};
/* D_801FE71C */
u8 g_CampCharacterIds[SCENA15_CAMP_CHARACTER_IDS_COUNT] ALIGNED(4) = {0x08, 0x04, 0x02, 0x05, 0x06, 0x0A, 0x0A, 0x0A};
/* D_801FE724 */
PORT(const)
Callback g_Scenario15RunHandlers[SCENARIO_15_RUN_HANDLER_COUNT] = {
    Party_ReplaceWithRyuReiGarr,
    Party_JoinReiGarr,
    Scene_SetPartyRyuAdultNinaAdultGarr,
    Scene_SetPartyRyuAdultNinaAdultRei,
};

/* D_801FE734 */
PORT(const)
Callback g_Scenario15DispatchHandlers[SCENARIO_15_DISPATCH_HANDLER_COUNT] = {
    Scene_DispatchIdle,
};
/* D_801FE738 */
Vec3S32 g_SceneBandVelocity ALIGNED(4)                              = {0, 0, 0};
static u8                   s_gap_801FE744[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
/* D_801FE748 */
u8 g_SceneActorSlot         ALIGNED(4)                              = 0x00;
/* D_801FE74C */
u8 g_ScenePulseTimer        ALIGNED(4)                              = 0x00;
/* D_801FE750 */
u8 g_SceneShakeActive       ALIGNED(4)                              = 0x00;
/* D_801FE754 */
u8 g_SceneShakeShift        ALIGNED(4)                              = 0x00;
