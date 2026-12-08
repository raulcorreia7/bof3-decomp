#include "scena12_00.h"

/* D_801FD178 */
Callback g_SceneEntityDispatch[3] = {Scene_RunActorStep, Scene_RunActorStep_801F73CC, Scene_BoostCounterRun};

/* D_801FD184 */
Callback g_SceneActorStepHandlers[5] = {Scene_BoostCounterInit, Scene_StepCounter, Scene_StartScript,
                                        Scene_StepCounter_801F7410, Scene_StartScript_801F7518};

/* D_801FD198 */
Callback g_SceneActorModeHandlers[8] = {Scene_BeamStart,
                                        Scene_BeamUpdate,
                                        Scene_ClearActor,
                                        Scene_RunFrame,
                                        Scene_DispatchActor,
                                        Scene_Scenario12TestStepTrigger,
                                        Scene_Scenario12TestArriveTrigger,
                                        Scene_Scenario12TestCellTrigger};
/* D_801FD1B8 */
Callback g_SceneFrameHandlers[3]     = {Scene_ModeStart, Scene_ModeEnterArea, Scene_ModeRun};
/* D_801FD1C4 */
Callback g_SceneStateHandlers[10]    = {
    Scene_ModeIdle,     Scene_RunShipTalk,   Scene_RunBeachPrompt, Scene_ModeIdle_801F89FC, Scene_RunShipBoarding,
    Scene_RunBoostGame, Scene_RunShipLaunch, Scene_RunShipDeck,    Scene_RunShipCabins,     Scene_RunAmmonite};
