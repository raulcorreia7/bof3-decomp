#include "scena08_00.h"

/* D_801FE970 */
GuestCallback g_SceneStateHandlers[12] ALIGNED(4) = {
    GUEST_CELL(Scene_ModeIdle),      GUEST_CELL(Scene_RunAdultAwakening), GUEST_CELL(Scene_EnterDaunaMine),
    GUEST_CELL(Scene_RunMineDragon), GUEST_CELL(Scene_RunMineWages),      GUEST_CELL(Scene_RunMineDeparture),
    GUEST_CELL(Scene_OgreRoadRun),   GUEST_CELL(Scene_RunMcNeilRest),     GUEST_CELL(Scene_RunHouseMemory),
    GUEST_CELL(Scene_RunManorVisit), GUEST_CELL(Scene_RunSynCity),        GUEST_CELL(Scene_RunMikbaFight)};
/* D_801FE9A0 */
u8             g_SceneReunionRecords[32] ALIGNED(4) = {0x61, 0x02, 0x03, 0x03, 0x00, 0x2F, 0x05, 0x20, 0x04, 0x02, 0x00,
                                                       0x48, 0x00, 0x03, 0x02, 0x01, 0x65, 0x04, 0x03, 0x03, 0x00, 0x07,
                                                       0x00, 0x0B, 0x04, 0x02, 0x00, 0x40, 0x00, 0x00, 0x01, 0x02};
/* D_801FE9C0 */
SceneActorCell g_SceneActorDispatch[3] ALIGNED(4)   = {
    GUEST_CELL_AS(SceneActorCallback, Scene_BeginMcNeilTalk),
    GUEST_CELL_AS(SceneActorCallback, Scene_BeginMcNeilRest),
    GUEST_CELL_AS(SceneActorCallback, Scene_BeginSynCity),
};

/* D_801FE9CC */
GuestCallback g_Scenario08RunHandlers[7] = {
    GUEST_CELL(Scene_SetPartyWhelp),
    GUEST_CELL(Scene_SetPartyRyuAdult),
    GUEST_CELL(Party_JoinGarr),
    GUEST_CELL(Party_LoadRyuGarr),
    GUEST_CELL(Scene_SetPartyRyuAdultGarrNinaAdult),
    GUEST_CELL(Party_JoinRyuNinaReiAdult),
    GUEST_CELL(Party_LoadRyuNinaRei),
};

/* D_801FE9E8 */
GuestCallback g_Scenario08DispatchHandlers[1] = {
    GUEST_CELL(Party_RemoveGarr),
};
/* D_801FE9EC */
u16 g_SceneRippleWaves[64] ALIGNED(4) = {
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
u8                    scena08_00_data[4] ALIGNED(4)     = {0x00, 0x00, 0x00, 0x00};
/* D_801FEA70 */
u8 g_SceneSavedFacing ALIGNED(4)                        = 0x00;
/* D_801FEA74 */
s32 g_SceneSavedPosX  ALIGNED(4)                        = 0;
/* D_801FEA78 */
s32 g_SceneSavedPosY  ALIGNED(4)                        = 0;
/* D_801FEA7C */
u8                    g_SceneReunionOrder[2] ALIGNED(4) = {0x00, 0x00};
