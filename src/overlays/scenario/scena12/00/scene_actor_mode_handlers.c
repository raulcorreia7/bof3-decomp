#include "scena12_00.h"

/* D_801FD178 */
GuestCallback g_SceneEntityDispatch[3] = {GUEST_CELL(Scene_RunActorStep), GUEST_CELL(Scene_RunActorStep_801F73CC),
                                          GUEST_CELL(Scene_BoostCounterRun)};

/* D_801FD184 */
GuestCallback g_SceneActorStepHandlers[3]   = {GUEST_CELL(Scene_BoostCounterInit), GUEST_CELL(Scene_StepCounter),
                                               GUEST_CELL(Scene_StartScript)};
/* D_801FD190 */
GuestCallback g_SceneCounterStepHandlers[2] = {GUEST_CELL(Scene_StepCounter_801F7410),
                                               GUEST_CELL(Scene_StartScript_801F7518)};

/* D_801FD198 */
GuestCallback    g_SceneActorModeHandlers[3] = {GUEST_CELL(Scene_BeamStart), GUEST_CELL(Scene_BeamUpdate),
                                                GUEST_CELL(Scene_ClearActor)};
/* D_801FD1A4 */
ScenarioHandlers g_Scenario12Handlers        = {
    GUEST_CELL(Scene_RunFrame),
    GUEST_CELL_AS(ScenarioRecordCallback, Scene_DispatchActor),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_Scenario12TestStepTrigger),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_Scenario12TestArriveTrigger),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_Scenario12TestCellTrigger),
};
/* D_801FD1B8 */
GuestCallback g_SceneFrameHandlers[3]  = {GUEST_CELL(Scene_ModeStart), GUEST_CELL(Scene_ModeEnterArea),
                                          GUEST_CELL(Scene_ModeRun)};
/* D_801FD1C4 */
GuestCallback g_SceneStateHandlers[10] = {GUEST_CELL(Scene_ModeIdle),        GUEST_CELL(Scene_RunShipTalk),
                                          GUEST_CELL(Scene_RunBeachPrompt),  GUEST_CELL(Scene_ModeIdle_801F89FC),
                                          GUEST_CELL(Scene_RunShipBoarding), GUEST_CELL(Scene_RunBoostGame),
                                          GUEST_CELL(Scene_RunShipLaunch),   GUEST_CELL(Scene_RunShipDeck),
                                          GUEST_CELL(Scene_RunShipCabins),   GUEST_CELL(Scene_RunAmmonite)};
