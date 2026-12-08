#include "scena14_00.h"

/* D_801FC404 */
u8       g_Scenario14Handlers[4] ALIGNED(4) = {0xD8, 0x6F, 0x1F, 0x80};
Callback D_801FC408[3] ALIGNED(4)           = {(Callback)Scene_DispatchActor, (Callback)Scene_Scenario14TestStepTrigger,
                                               (Callback)Scene_Scenario14TestArriveTrigger};
u8       D_801FC414[4] ALIGNED(4)           = {0x00, 0x00, 0x00, 0x00};
