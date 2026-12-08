#include "scena03_00.h"

Callback              g_SceneEntityDispatch[3] ALIGNED(4)    = {(Callback)Scene_SpawnAfterimages, (Callback)Scene_StepAfterimages, (Callback)Actor_FreePaletteFades};
u8                    g_SceneAfterimageSetup[16] ALIGNED(4)  = {0x65, 0x00, 0x03, 0x03, 0x00, 0x03, 0x00, 0x07, 0x06, 0x02, 0x00, 0xC0, 0x00, 0x00, 0x00, 0x01};
s16 g_SceneGlyphBlitX ALIGNED(4)                             = 40;
static s16            s_gap_801FCF42                         = 216;
static s16            s_gap_801FCF44[6] ALIGNED(4)           = {0, 112, 64, 112, 128, 112};
Callback              g_SceneActorModeHandlers[3] ALIGNED(4) = {(Callback)Scene_FadePairStart, (Callback)Actor_Reveal, (Callback)Scene_FreePaletteFades};
u8                    g_SceneFadePairSetup[20] ALIGNED(4)    = {0x01, 0x00, 0xED, 0x00, 0x03, 0x03, 0x01, 0x24, 0x01, 0x48, 0x06, 0x02, 0x00, 0x48, 0xFF, 0xFF, 0x00, 0x66, 0x61, 0x6B};
Callback              g_SceneBurstArmHandlers[6] ALIGNED(4)  = {(Callback)Scene_InitBurstArm, (Callback)Scene_ExtendBurstArm, (Callback)Scene_WidenBurstArm,
                                                                (Callback)Scene_HoldBurstArm, (Callback)Scene_SpinBurstArm,   (Callback)Scene_CollapseBurstArm};
Callback              g_SceneBurstHandlers[3] ALIGNED(4)     = {(Callback)Scene_BurstStart, (Callback)Scene_BurstSpawn, (Callback)Scene_BurstWait};
Callback              g_SceneEmitterHandlers[3] ALIGNED(4)   = {(Callback)Scene_InitRayEmitter, (Callback)Scene_StepRayEmitter, (Callback)Scene_ClearActor};
Callback              g_SceneRayHandlers[3] ALIGNED(4)       = {(Callback)Scene_RayStart, (Callback)Scene_RayDraw, (Callback)Scene_ClearActor_801F85DC};
Callback              g_SceneDiscHandlers[10] ALIGNED(4)     = {(Callback)Actor_TrackFocus,          (Callback)Scene_DiscGrow,       (Callback)Scene_DiscPulse,     (Callback)Area_ShrinkDisc,
                                                                (Callback)Scene_ClearActor_801F88DC, (Callback)Scene_RunFrame,       (Callback)Scene_DispatchActor, (Callback)Scene_CheckWyndiaStep,
                                                                (Callback)Scene_CheckWyndiaArrive,   (Callback)Scene_CheckWyndiaCell};
