#include "scena08_00.h"

/* D_801FE894 */
GuestCallback g_SceneEntityDispatch[3] ALIGNED(4)     = {GUEST_CELL(Scene_BillboardEmitterInit),
                                                         GUEST_CELL(Scene_BillboardEmitterRun),
                                                         GUEST_CELL(Scene_BillboardEmitterEnd)};
/* D_801FE8A0 */
GuestCallback g_SceneActorModeHandlers[12] ALIGNED(4) = {
    GUEST_CELL(Scene_SparkleStart),       GUEST_CELL(Scene_SparkleGrow),
    GUEST_CELL(Scene_SparkleWait),        GUEST_CELL(Scene_SparkleShrink),
    GUEST_CELL(Scene_SparkleRingTighten), GUEST_CELL(Scene_SparkleRingGrow),
    GUEST_CELL(Scene_SmallSparkleStart),  GUEST_CELL(Scene_SmallSparkleGrow),
    GUEST_CELL(Scene_SmallSparkleWait),   GUEST_CELL(Scene_SmallSparkleRingTighten),
    GUEST_CELL(Scene_StartRippleDisc),    GUEST_CELL(Scene_SparkleRingShrink)};
/* D_801FE8D0 */
GuestCallback g_SceneBillboardModes[2] ALIGNED(4) = {GUEST_CELL(Scene_RunActorStep), GUEST_CELL(Scene_StepSweepTrail)};
/* D_801FE8D8 */
GuestCallback g_SceneActorStepHandlers[3] ALIGNED(4) = {
    GUEST_CELL(Scene_SparkEmitterInit), GUEST_CELL(Scene_SparkEmitterRun), GUEST_CELL(Scene_SparkEmitterEnd)};
/* D_801FE8E4 */
GuestCallback g_SceneSweepTrailSteps[6] ALIGNED(4) = {
    GUEST_CELL(Scene_StartTrailSweep),   GUEST_CELL(Scene_AdvanceTrailSweep), GUEST_CELL(Scene_ResetTrailSweep),
    GUEST_CELL(Scene_RetractTrailSweep), GUEST_CELL(Scene_HoldTrailSweep),    GUEST_CELL(Scene_FadeTrailSweep)};
/* D_801FE8FC */
FallingSparkCell g_SceneAdultSparkSteps[3] ALIGNED(4) = {
    GUEST_CELL_AS(FallingSparkCallback, Scene_SparkStepGlow),
    GUEST_CELL_AS(FallingSparkCallback, Actor_Wait),
    GUEST_CELL_AS(FallingSparkCallback, Scene_SparkStepFly),
};
/* D_801FE908 */
GuestCallback g_SceneVignetteModes[2] ALIGNED(4) = {GUEST_CELL(Scene_HoldMineVignette), GUEST_CELL(Scene_ClearActor)};
/* D_801FE910 */
GuestCallback g_SceneShadowLeapModes[10] ALIGNED(4) = {
    GUEST_CELL(Scene_WaitShadowLeap),  GUEST_CELL(Scene_StartShadowArc),  GUEST_CELL(Scene_StepShadowWest),
    GUEST_CELL(Scene_StepShadowSouth), GUEST_CELL(Scene_StartShadowExit), GUEST_CELL(Scene_StepShadowExit),
    GUEST_CELL(Scene_StartFarmShadow), GUEST_CELL(Scene_StepFarmShadow),  GUEST_CELL(Scene_StartMikbaShadow),
    GUEST_CELL(Scene_StepMikbaShadow)};
/* D_801FE938 */
GuestCallback g_SceneSlashLineModes[6] ALIGNED(4) = {
    GUEST_CELL(Scene_InitSlashLine),        GUEST_CELL(Scene_SweepSlashLine), GUEST_CELL(Scene_CloseSlashLine),
    GUEST_CELL(Scene_StepAdvanceActorMode), GUEST_CELL(Scene_EndSlashLine),   GUEST_CELL(Scene_ClearActor_801F9F6C)};
/* D_801FE950 */
ScenarioHandlers g_Scenario08Handlers ALIGNED(4) = {
    GUEST_CELL(Scene_RunFrame),
    GUEST_CELL_AS(ScenarioRecordCallback, Scene_DispatchActor),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_CheckAdultStep),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_CheckAdultArrive),
    0,
};
