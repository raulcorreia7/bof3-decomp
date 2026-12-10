#include "scena07_00.h"

/* D_801FDD14 */
GuestCallback g_SceneEntityDispatch[10] ALIGNED(4)   = {GUEST_CELL(Scene_RunActorStep),
                                                        GUEST_CELL(Scene_StepAreaTint),
                                                        GUEST_CELL(Scene_UpdateActorStep_801F700C),
                                                        GUEST_CELL(Scene_UpdateActorStep_801F73C4),
                                                        GUEST_CELL(Scene_UpdateActorStep_801F75F4),
                                                        GUEST_CELL(Scene_UpdateActorStep_801F786C),
                                                        GUEST_CELL(Scene_UpdateActorStep_801F79EC),
                                                        GUEST_CELL(Scene_UpdateActorStep_801F7B9C),
                                                        GUEST_CELL(Scene_UpdateActorStep_801F7D28),
                                                        GUEST_CELL(Scene_UpdateActorStep_801F7E24)};
/* D_801FDD3C */
GuestCallback g_SceneActorStepHandlers[3] ALIGNED(4) = {
    GUEST_CELL(Scene_SparkEmitterInit), GUEST_CELL(Scene_SparkEmitterRun), GUEST_CELL(Scene_SparkEmitterEnd)};
/* D_801FDD48 */
GuestCallback g_SceneAreaTintSteps[2] ALIGNED(4)  = {GUEST_CELL(Scene_InitAreaTint), GUEST_CELL(Scene_FadeAreaTint)};
/* D_801FDD50 */
GuestCallback g_SceneDropTrailSteps[8] ALIGNED(4) = {
    GUEST_CELL(Scene_InitDropTrail),     GUEST_CELL(Scene_TrailDropStep), GUEST_CELL(Scene_TrailWaitSound),
    GUEST_CELL(Scene_PanelBrightenStep), GUEST_CELL(Scene_PanelFadeStep), GUEST_CELL(Scene_HoldDropPanel),
    GUEST_CELL(Scene_EndDropPanel),      GUEST_CELL(Scene_ClearActor)};
/* D_801FDD70 */
GuestCallback g_SceneStreakSteps[3] ALIGNED(4) = {
    GUEST_CELL(Scene_EffectEmitterInit), GUEST_CELL(Scene_EffectEmitterRun), GUEST_CELL(Scene_EffectEmitterEnd)};
/* D_801FDD7C */
u8            g_SceneStreakMasks[8] ALIGNED(4)  = {0x03, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
/* D_801FDD84 */
u8            g_SceneStreakCounts[8] ALIGNED(4) = {0x01, 0x01, 0x01, 0x02, 0x03, 0x04, 0x00, 0x00};
/* D_801FDD8C */
GuestCallback g_SceneColumnSteps[4] ALIGNED(4) = {GUEST_CELL(Scene_BurstColumnStart), GUEST_CELL(Scene_BurstColumnRise),
                                                  GUEST_CELL(Scene_BurstColumnGrow), GUEST_CELL(Scene_BurstColumnLift)};
/* D_801FDD9C */
u8            g_SceneColumnMasks[8] ALIGNED(4) = {0x03, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
/* D_801FDDA4 */
u8            g_SceneColumnDeltas[8] ALIGNED(4)   = {0x01, 0x01, 0x01, 0x02, 0x03, 0x04, 0x00, 0x00};
/* D_801FDDAC */
GuestCallback g_SceneRightRingSteps[2] ALIGNED(4) = {GUEST_CELL(Scene_BurstRingsStart),
                                                     GUEST_CELL(Scene_TurnBurstRight)};
/* D_801FDDB4 */
GuestCallback g_SceneRingSparkSteps[3] ALIGNED(4) = {GUEST_CELL(Scene_InitRingSparks), GUEST_CELL(Scene_BurstRingsRun),
                                                     GUEST_CELL(Scene_RunSparksThenClear)};
/* D_801FDDC0 */
GuestCallback g_SceneLeftRingSteps[2] ALIGNED(4)  = {GUEST_CELL(Scene_BurstRingsStartAtLead),
                                                     GUEST_CELL(Scene_TurnBurstLeft)};
/* D_801FDDC8 */
GuestCallback g_SceneSphereSteps[2] ALIGNED(4) = {GUEST_CELL(Scene_InitLightSphere), GUEST_CELL(Scene_StepLightSphere)};
/* D_801FDDD0 */
GuestCallback g_SceneGlideTrailSteps[8] ALIGNED(4) = {
    GUEST_CELL(Scene_TrailPrime),         GUEST_CELL(Scene_TrailGlideStep),     GUEST_CELL(Scene_HoldGlideTrail),
    GUEST_CELL(Scene_BrightenGlidePanel), GUEST_CELL(Scene_FadeGlidePanel),     GUEST_CELL(Scene_HoldGlidePanel),
    GUEST_CELL(Scene_EndGlidePanel),      GUEST_CELL(Scene_ClearActor_801F81B4)};
/* D_801FDDF0 */
FallingSparkCell g_SceneSparkCallbacks[3] ALIGNED(4) = {
    GUEST_CELL_AS(FallingSparkCallback, Scene_SparkStepGlow),
    GUEST_CELL_AS(FallingSparkCallback, Actor_Wait),
    GUEST_CELL_AS(FallingSparkCallback, Scene_RiseSpark),
};
/* D_801FDDFC */
ScenarioHandlers g_Scenario07Handlers ALIGNED(4) = {
    GUEST_CELL(Scene_RunFrame),
    GUEST_CELL_AS(ScenarioRecordCallback, Scene_DispatchActor),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_CheckAngelStep),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_BeginGisshanFight),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_DispatchByPosition),
};
