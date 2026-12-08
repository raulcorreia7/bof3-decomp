#include "scena03_00.h"

Callback           g_SceneStateHandlers[9] ALIGNED(4)      = {(Callback)Scene_ModeIdle,        (Callback)Scene_RunMyrnegAwakening, (Callback)Scene_RunMyrnegEntry,
                                                              (Callback)Scene_RunCastlePrison, (Callback)Scene_WyndiaLowerRun,     (Callback)Scene_RunGenmelArrival,
                                                              (Callback)Scene_RunBoumoreClimb, (Callback)Scene_RunBoumoreBurst,    (Callback)Scene_RunBoumoreWarp};
s8                 g_SceneSlowTremorSteps[4] ALIGNED(4)    = {-1, 0, 1, 0};
s8                 g_SceneFastTremorSteps[2] ALIGNED(4)    = {-1, 1};
SceneActorCallback g_SceneActorDispatch[9] ALIGNED(4)      = {(SceneActorCallback)Scene_WyndiaLowerBegin,  (SceneActorCallback)Scene_FindFirstKid,      (SceneActorCallback)Scene_FindSecondKid,
                                                              (SceneActorCallback)Scene_FindThirdKid,      (SceneActorCallback)Scene_FindFourthKid,     (SceneActorCallback)Scene_GiveFlier,
                                                              (SceneActorCallback)Scene_ModeIdle_801FC688, (SceneActorCallback)Scene_BeginBoumoreClimb, (SceneActorCallback)Scene_BeginBoumoreBurst};
u8                 g_SceneWyndiaCellTriggers[8] ALIGNED(4) = {0x63, 0x23, 0x4F, 0x01, 0x01, 0x00, 0x00, 0x00};
