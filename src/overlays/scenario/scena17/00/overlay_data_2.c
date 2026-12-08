#include "scena17_00.h"

/* D_801F9728 */
const char* g_Scenario17Handlers[1] ALIGNED(4) = {(const char*)(g_CreditsText + 0xB10)};
Callback    D_801F972C[3] ALIGNED(4) = {(Callback)Scene_DispatchActor, (Callback)Scene_Scenario17TestStepTrigger,
                                        (Callback)Scene_Scenario17TestArriveTrigger};
u8          D_801F9738[4] ALIGNED(4) = {0x00, 0x00, 0x00, 0x00};
