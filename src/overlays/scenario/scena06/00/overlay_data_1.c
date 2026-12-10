#include "scena06_00.h"

/* D_801FE3BC */
u8 g_PartySlotSelection[8] ALIGNED(4)            = {0x1C, 0x1C, 0x30, 0x1C, 0x30, 0x28, 0x14, 0x00};
/* D_801FE3C4 */
ScenarioHandlers g_Scenario06Handlers ALIGNED(4) = {
    GUEST_CELL(Scene_RunFrame),
    GUEST_CELL_AS(ScenarioRecordCallback, Scene_DispatchActor),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_CheckRhapalaStep),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_CheckNever),
    GUEST_CELL_AS(ScenarioTestCallback, Scene_CheckRhapalaCell),
};
/* D_801FE3D8 */
GuestCallback g_SceneRhapalaModes[3] ALIGNED(4) = {GUEST_CELL(Scene_InitRhapalaChapter),
                                                   GUEST_CELL(Scene_ModeEnterArea), GUEST_CELL(Scene_ModeRun)};
