#include "sce15ef0_00.h"

/* D_801D1F88 */
Callback g_SceneEntityDispatch[8] ALIGNED(4) = {(Callback)Scene_Scenario15FanStart,     (Callback)Scene_Scenario15FanGrow,  (Callback)Scene_Scenario15FanHold,   (Callback)Scene_Scenario15FanPanelsIn,
                                                (Callback)Scene_Scenario15FanPanelsOut, (Callback)Scene_Scenario15FanBeams, (Callback)Scene_Scenario15FanShrink, (Callback)Scene_Scenario15FanFade};
u8       D_801D1FA8[16] ALIGNED(4)           = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
