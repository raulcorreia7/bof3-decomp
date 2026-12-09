#include "scena10_00.h"

/* D_801FE8F4 */
GuestCallback g_SceneFrameHandlers[3] = {GUEST_CELL(Scene_ModeStart), GUEST_CELL(Scene_ModeEnterArea),
                                         GUEST_CELL(Scene_ModeRun)};

/* D_801FE900 */
GuestCallback g_SceneStateHandlers[14] = {GUEST_CELL(Scene_ModeIdle),
                                          GUEST_CELL(Scene_RunGarrFlashback),
                                          GUEST_CELL(Scene_RunDeisMeeting),
                                          GUEST_CELL(Scene_RunGuildDock),
                                          GUEST_CELL(Scene_RunShipParts),
                                          GUEST_CELL(Scene_RunAnglerFight),
                                          GUEST_CELL(Scene_RunSeaVoyage),
                                          GUEST_CELL(Scene_RunZigVoyage),
                                          0,
                                          0,
                                          GUEST_CELL(Scene_RunCaveTrigger),
                                          GUEST_CELL(Scene_RunTowerEntry),
                                          GUEST_CELL(Scene_RunTidalCaves),
                                          GUEST_CELL(Scene_RunGaistDuel)};

/* D_801FE938 */
u8  g_SceneDockNpcSpawn[20]  = {0x01, 0x01, 0xEB, 0x00, 0x03, 0x03, 0x00, 0x55, 0x00, 0x08,
                                0x04, 0x02, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00};
/* D_801FE94C */
s8  g_SceneShakeOffsets[4]   = {0, 1, 0, -1};
/* D_801FE950 */
u8  g_SceneAnglerCharIds[4]  = {0x04, 0x08, 0x05, 0x06};
/* D_801FE954 */
u16 g_SceneAnglerMessages[4] = {0x0022, 0x0024, 0x0023, 0x0025};
/* D_801FE95C */
u8  g_SceneDeisCharIds[5]    = {0x02, 0x08, 0x04, 0x05, 0x06};
/* D_801FE964 */
u16 g_SceneDeisMessages[5]   = {0x0003, 0x0004, 0x0005, 0x0006, 0x0007};
/* D_801FE970 */
u8  g_SceneDockCharIds[3]    = {0x08, 0x05, 0x02};
/* D_801FE974 */
u16 g_SceneDockMessages[3]   = {0x0010, 0x0011, 0x0012};
