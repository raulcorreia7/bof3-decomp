#include "scena17_00.h"

/* D_801F973C */
GuestCallback g_SceneEndingStartHandlers[3] = {GUEST_CELL(Scene_EnterSaveArea), GUEST_CELL(Scene_EndingSaveSnapshot),
                                               GUEST_CELL(Scene_EndingRunStage)};
/* D_801F9748 */
GuestCallback g_SceneEndingStageHandlers[4] = {GUEST_CELL(Scene_ModeIdle_801F78D8), GUEST_CELL(Scene_EndingRunFlyover),
                                               GUEST_CELL(Scene_EndingRunCredits), GUEST_CELL(Scene_ModeRun)};
/* D_801F9758 */
GuestCallback g_EndingFlyoverSteps[16]      = {
    GUEST_CELL(Scene_EndingBeginFlyover), GUEST_CELL(Scene_EndingWaitBGM),      GUEST_CELL(Scene_EndingWaitThenPlayBGM),
    GUEST_CELL(Scene_EndingStartPan),     GUEST_CELL(Scene_EndingFadeSnapshot), GUEST_CELL(Scene_EndingPanApproach),
    GUEST_CELL(Scene_EndingTiltCamera),   GUEST_CELL(Scene_EndingPanDunes),     GUEST_CELL(Scene_EndingDropCamera),
    GUEST_CELL(Scene_EndingRiseCamera),   GUEST_CELL(Scene_EndingZoomDesert),   GUEST_CELL(Scene_EndingClimbOverlook),
    GUEST_CELL(Scene_EndingWaitWalk),     GUEST_CELL(Scene_EndingRiseSky),      GUEST_CELL(Scene_EndingFadeSky),
    GUEST_CELL(Scene_EndingEndFlyover)};
/* D_801F9798 */
GuestCallback g_EndingCreditsSteps[3] = {GUEST_CELL(Scene_StartEndingXA), GUEST_CELL(Scene_WaitEndingXA),
                                         GUEST_CELL(Scene_EndingRollRun)};

/* D_801F97A4 */
GuestCallback g_SceneStateHandlers[13] = {
    GUEST_CELL(Scene_EpilogueBegin),      GUEST_CELL(Scene_EpilogueWaitFade),   GUEST_CELL(Scene_EpilogueOpenIris),
    GUEST_CELL(Scene_EpilogueHoldSprout), GUEST_CELL(Scene_EpilogueWaitSprout), GUEST_CELL(Scene_EpilogueExpandIris),
    GUEST_CELL(Scene_EpilogueFadeIris),   GUEST_CELL(Scene_EpilogueFadeEmblem), GUEST_CELL(Scene_EpilogueHoldEmblem),
    GUEST_CELL(Scene_EpilogueWaitExit),   GUEST_CELL(Scene_EndingStopBGM),      GUEST_CELL(Scene_EndingStartFrontend),
    GUEST_CELL(Scene_EndingOpenSaveMenu)};
