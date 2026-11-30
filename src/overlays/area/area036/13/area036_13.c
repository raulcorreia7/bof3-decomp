/* area036: one source file; the bytes show no boundary inside this image. */
#include "area036_13.h"

#include "area/map.h"

MATCH static void Area_EnterWyndiaTeleporter(void) {
    Game_RequestAreaChange(AREA_ID_WYNDIA_BASEMENT_TELEPORTER, TO_COORD(70), TO_COORD(52), AREA_ENTRY_MAP_LOADING | FACING_UP);
}

#include "overlays/area/shared/Actor_RunAreaStep.h"

/* func_801F2C64 */
MATCH static s32 Area_TestStepTrigger(s32 x, s32 y) {
    return Area_StepIntoTrigger(x, y, 0x23);
}

/* func_801F2D18 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaModeHandlers, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Actor_SnapToGround.h"

static void Area_DrawLightPillar(s32* pos);
#include "overlays/area/shared/Area_DrawLinkedLightPillar.h"
#include "overlays/area/shared/Area_DrawLightPillar.h"
