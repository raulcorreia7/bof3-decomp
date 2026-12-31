#include "scena12_00.h"

/* D_801FD178 */
PORT(const)
Callback g_SceneEntityDispatch[SCENE_ENTITY_DISPATCH_COUNT] = {Scene_RunActorStep, Scene_RunCounterStep,
                                                               Scene_BoostCounterRun};

/* D_801FD184 */
PORT(const)
Callback g_SceneActorStepHandlers[SCENE_ACTOR_STEP_HANDLER_COUNT] = {Scene_BoostCounterInit, Scene_StepCounter,
                                                                     Scene_StartScript};
/* D_801FD190 */
PORT(const)
Callback g_SceneCounterStepHandlers[SCENA12_COUNTER_STEP_HANDLERS_COUNT] = {Scene_StepBoostCounter,
                                                                            Scene_StartBoostScript};

/* D_801FD198 */
PORT(const)
Callback         g_SceneActorModeHandlers[SCENE_ACTOR_MODE_HANDLER_COUNT] = {Scene_BeamStart, Scene_BeamUpdate,
                                                                             Scene_ClearActor};
/* D_801FD1A4 */
ScenarioHandlers g_Scenario12Handlers                                     = {
    Scene_RunFrame,
    Scene_DispatchActor,
    Scene_Scenario12TestStepTrigger,
    Scene_Scenario12TestArriveTrigger,
    Scene_Scenario12TestCellTrigger,
};
/* D_801FD1B8 */
PORT(const)
Callback g_SceneFrameHandlers[SCENE_FRAME_HANDLER_COUNT] = {Scene_ModeStart, Scene_ModeEnterArea, Scene_ModeRun};
/* D_801FD1C4 */
PORT(const)
Callback g_SceneStateHandlers[SCENE_STATE_HANDLER_COUNT] = {
    Scene_ModeIdle,     Scene_RunShipTalk,   Scene_RunBeachPrompt, Scene_ModeIdleSlot3, Scene_RunShipBoarding,
    Scene_RunBoostGame, Scene_RunShipLaunch, Scene_RunShipDeck,    Scene_RunShipCabins, Scene_RunAmmonite};

/* D_801FD1EC */
SCENE_ACTOR_THUNK_0(Scene_ActorIdleSlot0);
SCENE_ACTOR_THUNK_0(Scene_ActorIdleSlot1);
SCENE_ACTOR_THUNK_0(Scene_ActorIdleSlot2);
SCENE_ACTOR_THUNK_0(Scene_ActorIdleSlot3);
SCENE_ACTOR_THUNK_0(Scene_ActorIdleSlot4);
SCENE_ACTOR_THUNK_0(Scene_ActorIdleSlot5);
SCENE_ACTOR_THUNK_0(Scene_BeginShipEvent);
SCENE_ACTOR_THUNK_0(Scene_ActorIdleSlot7);
SCENE_ACTOR_THUNK_0(Scene_ActorIdleSlot8);
SCENE_ACTOR_THUNK_0(Scene_BeginShipBoarding);
SCENE_ACTOR_THUNK_0(Scene_CheckBoostCount);
SCENE_ACTOR_THUNK_0(Scene_ShowBoostCounter);
SCENE_ACTOR_THUNK_0(Scene_BeginCabinRest);
SCENE_ACTOR_THUNK_0(Scene_BeginCabinTalk);
SCENE_ACTOR_THUNK_0(Scene_BeginShipTalk);

SceneActorCallback g_SceneActorDispatch[SCENE_ACTOR_DISPATCH_COUNT] ALIGNED(4) = {
    SCENE_ACTOR_BIND(Scene_ActorIdleSlot0),  SCENE_ACTOR_BIND(Scene_ActorIdleSlot1),
    SCENE_ACTOR_BIND(Scene_ActorIdleSlot2),  SCENE_ACTOR_BIND(Scene_ActorIdleSlot3),
    SCENE_ACTOR_BIND(Scene_ActorIdleSlot4),  SCENE_ACTOR_BIND(Scene_ActorIdleSlot5),
    SCENE_ACTOR_BIND(Scene_BeginShipEvent),  SCENE_ACTOR_BIND(Scene_ActorIdleSlot7),
    SCENE_ACTOR_BIND(Scene_ActorIdleSlot8),  SCENE_ACTOR_BIND(Scene_BeginShipBoarding),
    SCENE_ACTOR_BIND(Scene_CheckBoostCount), SCENE_ACTOR_BIND(Scene_ShowBoostCounter),
    SCENE_ACTOR_BIND(Scene_BeginCabinRest),  SCENE_ACTOR_BIND(Scene_BeginCabinTalk),
    SCENE_ACTOR_BIND(Scene_BeginShipTalk)};
/* D_801FD228 */
u8 g_SceneTriggerCells[SCENA12_TRIGGER_CELLS_COUNT] ALIGNED(4) = {0x88, 0x09, 0x59, 0x87, 0x02, 0x88, 0x09,
                                                                  0x5A, 0x87, 0x02, 0x88, 0x09, 0x5B, 0x87,
                                                                  0x02, 0xBC, 0x0F, 0x3B, 0x01, 0x02};
s8 (*g_SceneTriggerHandlers[SCENA12_TRIGGER_HANDLERS_COUNT])(void) ALIGNED(4) = {
    (s8 (*)(void))(void (*)(void))Scene_CheckBoostConsole,
    (s8 (*)(void))(void (*)(void))Scene_CheckBoostConsole,
    (s8 (*)(void))(void (*)(void))Scene_CheckBoostConsole,
    (s8 (*)(void))(void (*)(void))Scene_ToggleShipSwitch,
};

/* D_801FD24C */
PORT(const)
Callback g_Scenario12RunHandlers[SCENARIO_12_RUN_HANDLER_COUNT] = {
    Scene_JoinAdultNinaMomo, Scene_JoinAdultNina, Scene_JoinMomo,     Scene_JoinAdultNinaMomoSlot3,
    Scene_JoinMomoWithGarr,  Scene_JoinMomoSlot5, Scene_JoinMomoPeco, Scene_JoinPeco,
    Scene_JoinReiGarr,       Party_JoinGarrMomo,
};

/* D_801FD274 */
PORT(const)
Callback g_Scenario12DispatchHandlers[SCENARIO_12_DISPATCH_HANDLER_COUNT] = {
    Scene_RemoveRei, Scene_RemoveGarr, Scene_RemovePeco, Scene_RemoveMomo, Scene_RemoveAdultNina,
};
