#include "sce15ef1_00.h"

/* D_801D3954 */
GuestCallback g_Scenario15DissolveModes[6] = {
    GUEST_CELL(Scene_Scenario15DissolveSpawnCopy),  GUEST_CELL(Scene_Scenario15DissolveCapture),
    GUEST_CELL(Scene_Scenario15DissolveSampleDots), GUEST_CELL(Scene_Scenario15DissolveScatterDots),
    GUEST_CELL(Scene_Scenario15DissolveStepDots),   GUEST_CELL(Scene_ClearActor)};
/* D_801D396C */
GuestCallback g_Scenario15RingModes[4] = {GUEST_CELL(Scene_Scenario15RingStart), GUEST_CELL(Scene_Scenario15RingGrow),
                                          GUEST_CELL(Scene_Scenario15RingRewind),
                                          GUEST_CELL(Scene_Scenario15RingShrink)};

/* D_801D397C */
GuestCallback g_Scenario15ReformModes[11] = {
    GUEST_CELL(Scene_Scenario15DissolveSpawnCopy),  GUEST_CELL(Scene_Scenario15DissolveCapture),
    GUEST_CELL(Scene_Scenario15DissolveSampleDots), GUEST_CELL(Scene_Scenario15DissolveScatterDots),
    GUEST_CELL(Scene_Scenario15DissolveStepDots),   GUEST_CELL(Scene_Scenario15ReformSpawnCopy),
    GUEST_CELL(Scene_Scenario15ReformCapture),      GUEST_CELL(Scene_Scenario15ReformSampleDots),
    GUEST_CELL(Scene_Scenario15ReformScatterDots),  GUEST_CELL(Scene_Scenario15ReformGatherDots),
    GUEST_CELL(Scene_ClearActor_801D369C)};

AreaSpawnSlot D_801D39A8[16] = {0};
