#include "sce15ef0_00.h"

/* D_801D1F88 */
GuestCallback g_SceneEntityDispatch[8] ALIGNED(4) = {
    GUEST_CELL(Scene_Scenario15FanStart),     GUEST_CELL(Scene_Scenario15FanGrow),
    GUEST_CELL(Scene_Scenario15FanHold),      GUEST_CELL(Scene_Scenario15FanPanelsIn),
    GUEST_CELL(Scene_Scenario15FanPanelsOut), GUEST_CELL(Scene_Scenario15FanBeams),
    GUEST_CELL(Scene_Scenario15FanShrink),    GUEST_CELL(Scene_Scenario15FanFade)};
u8 D_801D1FA8[16] ALIGNED(4) = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
