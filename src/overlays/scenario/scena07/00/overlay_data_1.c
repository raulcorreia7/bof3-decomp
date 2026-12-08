#include "scena07_00.h"

Callback g_SceneEntityDispatch[10] ALIGNED(4)   = {(Callback)Scene_RunActorStep,
                                                   (Callback)Scene_StepAreaTint,
                                                   (Callback)Scene_UpdateActorStep_801F700C,
                                                   (Callback)Scene_UpdateActorStep_801F73C4,
                                                   (Callback)Scene_UpdateActorStep_801F75F4,
                                                   (Callback)Scene_UpdateActorStep_801F786C,
                                                   (Callback)Scene_UpdateActorStep_801F79EC,
                                                   (Callback)Scene_UpdateActorStep_801F7B9C,
                                                   (Callback)Scene_UpdateActorStep_801F7D28,
                                                   (Callback)Scene_UpdateActorStep_801F7E24};
Callback g_SceneActorStepHandlers[3] ALIGNED(4) = {(Callback)Scene_SparkEmitterInit, (Callback)Scene_SparkEmitterRun, (Callback)Scene_SparkEmitterEnd};
Callback g_SceneAreaTintSteps[2] ALIGNED(4)     = {(Callback)Scene_InitAreaTint, (Callback)Scene_FadeAreaTint};
Callback g_SceneDropTrailSteps[8] ALIGNED(4)    = {(Callback)Scene_InitDropTrail, (Callback)Scene_TrailDropStep, (Callback)Scene_TrailWaitSound, (Callback)Scene_PanelBrightenStep,
                                                   (Callback)Scene_PanelFadeStep, (Callback)Scene_HoldDropPanel, (Callback)Scene_EndDropPanel,   (Callback)Scene_ClearActor};
Callback g_SceneStreakSteps[3] ALIGNED(4)       = {(Callback)Scene_EffectEmitterInit, (Callback)Scene_EffectEmitterRun, (Callback)Scene_EffectEmitterEnd};
u8       g_SceneStreakMasks[8] ALIGNED(4)       = {0x03, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
u8       g_SceneStreakCounts[8] ALIGNED(4)      = {0x01, 0x01, 0x01, 0x02, 0x03, 0x04, 0x00, 0x00};
Callback g_SceneColumnSteps[4] ALIGNED(4)       = {(Callback)Scene_BurstColumnStart, (Callback)Scene_BurstColumnRise, (Callback)Scene_BurstColumnGrow, (Callback)Scene_BurstColumnLift};
u8       g_SceneColumnMasks[8] ALIGNED(4)       = {0x03, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
u8       g_SceneColumnDeltas[8] ALIGNED(4)      = {0x01, 0x01, 0x01, 0x02, 0x03, 0x04, 0x00, 0x00};
Callback g_SceneRightRingSteps[2] ALIGNED(4)    = {(Callback)Scene_BurstRingsStart, (Callback)Scene_TurnBurstRight};
Callback g_SceneRingSparkSteps[3] ALIGNED(4)    = {(Callback)Scene_InitRingSparks, (Callback)Scene_BurstRingsRun, (Callback)Scene_RunSparksThenClear};
Callback g_SceneLeftRingSteps[2] ALIGNED(4)     = {(Callback)Scene_BurstRingsStartAtLead, (Callback)Scene_TurnBurstLeft};
Callback g_SceneSphereSteps[2] ALIGNED(4)       = {(Callback)Scene_InitLightSphere, (Callback)Scene_StepLightSphere};
Callback g_SceneGlideTrailSteps[8] ALIGNED(4)   = {(Callback)Scene_TrailPrime,     (Callback)Scene_TrailGlideStep, (Callback)Scene_HoldGlideTrail, (Callback)Scene_BrightenGlidePanel,
                                                   (Callback)Scene_FadeGlidePanel, (Callback)Scene_HoldGlidePanel, (Callback)Scene_EndGlidePanel,  (Callback)Scene_ClearActor_801F81B4};
void (*g_SceneSparkCallbacks[8])(FallingSpark* spark) ALIGNED(4) = {(void (*)(FallingSpark* spark))Scene_SparkStepGlow,     (void (*)(FallingSpark* spark))Actor_Wait,
                                                                    (void (*)(FallingSpark* spark))Scene_RiseSpark,         (void (*)(FallingSpark* spark))Scene_RunFrame,
                                                                    (void (*)(FallingSpark* spark))Scene_DispatchActor,     (void (*)(FallingSpark* spark))Scene_CheckAngelStep,
                                                                    (void (*)(FallingSpark* spark))Scene_BeginGisshanFight, (void (*)(FallingSpark* spark))Scene_DispatchByPosition};
