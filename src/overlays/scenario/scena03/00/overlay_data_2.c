#include "scena03_00.h"

/* D_801FCFE0 */
GuestCallback g_SceneStateHandlers[9] ALIGNED(4) = {
    GUEST_CELL(Scene_ModeIdle),        GUEST_CELL(Scene_RunMyrnegAwakening), GUEST_CELL(Scene_RunMyrnegEntry),
    GUEST_CELL(Scene_RunCastlePrison), GUEST_CELL(Scene_WyndiaLowerRun),     GUEST_CELL(Scene_RunGenmelArrival),
    GUEST_CELL(Scene_RunBoumoreClimb), GUEST_CELL(Scene_RunBoumoreBurst),    GUEST_CELL(Scene_RunBoumoreWarp)};
/* D_801FD004 */
s8             g_SceneSlowTremorSteps[4] ALIGNED(4)    = {-1, 0, 1, 0};
/* D_801FD008 */
s8             g_SceneFastTremorSteps[2] ALIGNED(4)    = {-1, 1};
/* D_801FD00C */
SceneActorCell g_SceneActorDispatch[9] ALIGNED(4)      = {GUEST_CELL_AS(SceneActorCallback, Scene_WyndiaLowerBegin),
                                                          GUEST_CELL_AS(SceneActorCallback, Scene_FindFirstKid),
                                                          GUEST_CELL_AS(SceneActorCallback, Scene_FindSecondKid),
                                                          GUEST_CELL_AS(SceneActorCallback, Scene_FindThirdKid),
                                                          GUEST_CELL_AS(SceneActorCallback, Scene_FindFourthKid),
                                                          GUEST_CELL_AS(SceneActorCallback, Scene_GiveFlier),
                                                          GUEST_CELL_AS(SceneActorCallback, Scene_ModeIdle_801FC688),
                                                          GUEST_CELL_AS(SceneActorCallback, Scene_BeginBoumoreClimb),
                                                          GUEST_CELL_AS(SceneActorCallback, Scene_BeginBoumoreBurst)};
/* D_801FD030 */
u8             g_SceneWyndiaCellTriggers[8] ALIGNED(4) = {0x63, 0x23, 0x4F, 0x01, 0x01, 0x00, 0x00, 0x00};
