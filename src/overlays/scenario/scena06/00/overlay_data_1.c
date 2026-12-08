#include "scena06_00.h"

/* D_801FE3BC */
u8       g_PartySlotSelection[12] ALIGNED(4) = {0x1C, 0x1C, 0x30, 0x1C, 0x30, 0x28, 0x14, 0x00, 0x98, 0x72, 0x1F, 0x80};
Callback D_801FE3C8[4] ALIGNED(4)            = {(Callback)Scene_DispatchActor, (Callback)Scene_CheckRhapalaStep,
                                                (Callback)Scene_CheckNever, (Callback)Scene_CheckRhapalaCell};
/* D_801FE3D8 */
Callback g_SceneRhapalaModes[3] ALIGNED(4)   = {(Callback)Scene_InitRhapalaChapter, (Callback)Scene_ModeEnterArea,
                                                (Callback)Scene_ModeRun};
