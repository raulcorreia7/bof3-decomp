#include "scena08_00.h"

/* D_801FE970 */
Callback           g_SceneStateHandlers[12] ALIGNED(4)  = {(Callback)Scene_ModeIdle,       (Callback)Scene_RunAdultAwakening, (Callback)Scene_EnterDaunaMine, (Callback)Scene_RunMineDragon,
                                                           (Callback)Scene_RunMineWages,   (Callback)Scene_RunMineDeparture,  (Callback)Scene_OgreRoadRun,    (Callback)Scene_RunMcNeilRest,
                                                           (Callback)Scene_RunHouseMemory, (Callback)Scene_RunManorVisit,     (Callback)Scene_RunSynCity,     (Callback)Scene_RunMikbaFight};
/* D_801FE9A0 */
u8                 g_SceneReunionRecords[32] ALIGNED(4) = {0x61, 0x02, 0x03, 0x03, 0x00, 0x2F, 0x05, 0x20, 0x04, 0x02, 0x00, 0x48, 0x00, 0x03, 0x02, 0x01,
                                                           0x65, 0x04, 0x03, 0x03, 0x00, 0x07, 0x00, 0x0B, 0x04, 0x02, 0x00, 0x40, 0x00, 0x00, 0x01, 0x02};
/* D_801FE9C0 */
SceneActorCallback g_SceneActorDispatch[11] ALIGNED(4)  = {
    (SceneActorCallback)Scene_BeginMcNeilTalk,     (SceneActorCallback)Scene_BeginMcNeilRest, (SceneActorCallback)Scene_BeginSynCity, (SceneActorCallback)Scene_SetPartyWhelp,
    (SceneActorCallback)Scene_SetPartyRyuAdult,    (SceneActorCallback)Party_JoinGarr,        (SceneActorCallback)Party_LoadRyuGarr,  (SceneActorCallback)Scene_SetPartyRyuAdultGarrNinaAdult,
    (SceneActorCallback)Party_JoinRyuNinaReiAdult, (SceneActorCallback)Party_LoadRyuNinaRei,  (SceneActorCallback)Party_RemoveGarr};
/* D_801FE9EC */
u16                   g_SceneRippleWaves[64] ALIGNED(4) = {0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
                                                           0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
                                                           0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
                                                           0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
u8                    scena08_00_data[4] ALIGNED(4)     = {0x00, 0x00, 0x00, 0x00};
/* D_801FEA70 */
u8 g_SceneSavedFacing ALIGNED(4)                        = 0x00;
/* D_801FEA74 */
s32 g_SceneSavedPosX  ALIGNED(4)                        = 0;
/* D_801FEA78 */
s32 g_SceneSavedPosY  ALIGNED(4)                        = 0;
/* D_801FEA7C */
u8                    g_SceneReunionOrder[2] ALIGNED(4) = {0x00, 0x00};
