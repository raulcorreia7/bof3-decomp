#include "scena03_00.h"

/* D_801FCF24 */
GuestCallback g_SceneEntityDispatch[3] ALIGNED(4) = {
    GUEST_CELL(Scene_SpawnAfterimages), GUEST_CELL(Scene_StepAfterimages), GUEST_CELL(Actor_FreePaletteFades)};
/* D_801FCF30 */
u8                    g_SceneAfterimageSetup[16] ALIGNED(4) = {0x65, 0x00, 0x03, 0x03, 0x00, 0x03, 0x00, 0x07,
                                                               0x06, 0x02, 0x00, 0xC0, 0x00, 0x00, 0x00, 0x01};
/* D_801FCF40 */
s16 g_SceneGlyphBlitX ALIGNED(4)                            = 40;
/* D_801FCF42 */
s16                   g_SceneGlyphBlitY                     = 216;
static s16            s_gap_801FCF44[6] ALIGNED(4)          = {0, 112, 64, 112, 128, 112};
/* D_801FCF50 */
GuestCallback g_SceneActorModeHandlers[3] ALIGNED(4) = {GUEST_CELL(Scene_FadePairStart), GUEST_CELL(Actor_Reveal),
                                                        GUEST_CELL(Scene_FreePaletteFades)};
/* D_801FCF5C */
u8            g_SceneFadePairSetup[20] ALIGNED(4)    = {0x01, 0x00, 0xED, 0x00, 0x03, 0x03, 0x01, 0x24, 0x01, 0x48,
                                                        0x06, 0x02, 0x00, 0x48, 0xFF, 0xFF, 0x00, 0x66, 0x61, 0x6B};
/* D_801FCF70 */
GuestCallback g_SceneBurstArmHandlers[6] ALIGNED(4)  = {
    GUEST_CELL(Scene_InitBurstArm), GUEST_CELL(Scene_ExtendBurstArm), GUEST_CELL(Scene_WidenBurstArm),
    GUEST_CELL(Scene_HoldBurstArm), GUEST_CELL(Scene_SpinBurstArm),   GUEST_CELL(Scene_CollapseBurstArm)};
/* D_801FCF88 */
GuestCallback g_SceneBurstHandlers[3] ALIGNED(4)   = {GUEST_CELL(Scene_BurstStart), GUEST_CELL(Scene_BurstSpawn),
                                                      GUEST_CELL(Scene_BurstWait)};
/* D_801FCF94 */
GuestCallback g_SceneEmitterHandlers[3] ALIGNED(4) = {GUEST_CELL(Scene_InitRayEmitter),
                                                      GUEST_CELL(Scene_StepRayEmitter), GUEST_CELL(Scene_ClearActor)};
/* D_801FCFA0 */
GuestCallback g_SceneRayHandlers[3] ALIGNED(4)     = {GUEST_CELL(Scene_RayStart), GUEST_CELL(Scene_RayDraw),
                                                      GUEST_CELL(Scene_ClearActor_801F85DC)};
/* D_801FCFAC */
GuestCallback g_SceneDiscHandlers[5] ALIGNED(4)    = {GUEST_CELL(Actor_TrackFocus), GUEST_CELL(Scene_DiscGrow),
                                                      GUEST_CELL(Scene_DiscPulse), GUEST_CELL(Area_ShrinkDisc),
                                                      GUEST_CELL(Scene_ClearActor_801F88DC)};
/* D_801FCFC0 */
ScenarioHandlers g_Scenario03Handlers ALIGNED(4)   = {
    GUEST_CELL(Scene_RunFrame),
    GUEST_CELL_AS(ScenarioRecordCallback, Scene_DispatchActor),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_CheckWyndiaStep),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_CheckWyndiaArrive),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_CheckWyndiaCell),
};
