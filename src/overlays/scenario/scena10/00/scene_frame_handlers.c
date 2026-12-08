#include "scena10_00.h"

/* D_801FE8F4 */
Callback g_SceneFrameHandlers[3] = {Scene_ModeStart, Scene_ModeEnterArea, Scene_ModeRun};

/* D_801FE900 */
Callback g_SceneStateHandlers[14] = {Scene_ModeIdle,
                                     Scene_RunGarrFlashback,
                                     Scene_RunDeisMeeting,
                                     Scene_RunGuildDock,
                                     Scene_RunShipParts,
                                     Scene_RunAnglerFight,
                                     Scene_RunSeaVoyage,
                                     Scene_RunZigVoyage,
                                     0,
                                     0,
                                     Scene_RunCaveTrigger,
                                     Scene_RunTowerEntry,
                                     Scene_RunTidalCaves,
                                     Scene_RunGaistDuel};

/* D_801FE938 */
u8 g_SceneDockNpcSpawn[68] = {0x01, 0x01, 0xEB, 0x00, 0x03, 0x03, 0x00, 0x55, 0x00, 0x08, 0x04, 0x02, 0x00, 0x00,
                              0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0xFF, 0x04, 0x08, 0x05, 0x06,
                              0x22, 0x00, 0x24, 0x00, 0x23, 0x00, 0x25, 0x00, 0x02, 0x08, 0x04, 0x05, 0x06, 0x00,
                              0x00, 0x00, 0x03, 0x00, 0x04, 0x00, 0x05, 0x00, 0x06, 0x00, 0x07, 0x00, 0x00, 0x00,
                              0x08, 0x05, 0x02, 0x00, 0x10, 0x00, 0x11, 0x00, 0x12, 0x00, 0x00, 0x00};
