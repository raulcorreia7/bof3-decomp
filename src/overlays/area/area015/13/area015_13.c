/* area015: one source file; the bytes show no boundary inside this image. */
#include "area015_13.h"

/* func_801F2C04 */
MATCH static void Area_SetEncounterRatesByFlag(void) {
    if (D_80146871 & 0x1) {
        g_EncounterZones[g_GameAreaId][1].rate = 2;
        g_EncounterZones[g_GameAreaId][2].rate = 2;
    } else {
        g_EncounterZones[g_GameAreaId][1].rate = 0;
        g_EncounterZones[g_GameAreaId][2].rate = 0;
    }
}

/* func_801F2CB8 */
MATCH static void UI_MessageAnswerSelectValue(void) {
    Area_WorldMapSelectAnswerValue(0xFFFFu, 100, 101);
}

/* func_801F2CF8 */
MATCH static void Area_EnableAllDrawFlags(void) {
    g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SubCameraOffsetY20.inc.c"

#include "overlays/area/shared/Area_AddCameraOffsetY20.inc.c"

#include "overlays/area/shared/Area_ResetCameraOffsetY.inc.c"

/* func_801F2D78 */
#include "overlays/area/shared/Area_RunSubStep.inc.c"

#include "common/util.h"
#include "menu/gameui.h"

MATCH static void func_801F2DBC(void) {
    s32 index;

    index                = (g_FrameCount & 0x2) >> 1;
    SELF(Actor)->counter = RANDOM_MASK(7);
    index                = index * 2;
    Script_Request(D_801F40F8[index]);
    SELF(Actor)->mirror  = D_801F40F9[index];
    SELF(Actor)->vars[1] = 1;
    g_ScriptState->cursor -= 2;
}

MATCH static void func_801F2E60(void) {
    if (SELF(Actor)->counter-- == 0) {
        SELF(Actor)->vars[1] = 0;
    }
    if (g_ScenarioState.timer == 0) {
        SELF(Actor)->vars[1] = 0;
        SELF(Actor)->counter = 0;
    } else {
        g_ScriptState->cursor -= 2;
    }
}

/* func_801F2EE8 */
MATCH static void Area_UpdateSubStep_801F2EE8(void) {
    SYS_DISPATCH_BYTE(D_801F40FC, SELF(Actor)->vars[1]);
}

#include "common/util.h"
#include "menu/gameui.h"

MATCH static void func_801F2F2C(void) {
    s32 index;

    index                = (g_FrameCount & 0x2) >> 1;
    SELF(Actor)->counter = RANDOM_MASK(7);
    index                = index * 2;
    Script_Request(D_801F40F8[index + 12]);
    SELF(Actor)->mirror  = D_801F40F9[index + 12];
    SELF(Actor)->vars[1] = 1;
    g_ScriptState->cursor -= 2;
}
