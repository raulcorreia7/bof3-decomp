/* area146: one source file; the bytes show no boundary inside this image. */
#include "area146_13.h"
#include "area/map.h"

/* area146's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH static s32 Area_EnterRelayPointPortal(void) {
    Game_RequestAreaChange(AREA_ID_RELAY_POINT_A_PORTAL, TO_COORD(12) + COORD_HALF, TO_COORD(88), AREA_ENTRY_MAP_LOADING | FACING_UP);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ActorRunAreaStep.inc.c"

MATCH static void func_801F2C68(void) {
    g_Game.current->status.field.flags.unsigned_value &= 0xFE;
    SELF(Actor)->draw_layer = g_AreaDrawMode;
}

/* Script condition: g_GameCellType is 1, scene flag 0x33 is set, the high halves of
 * x and y fall in 0x44..0x46 and 0x2A..0x2C and g_Game.members[0].facing is 0, 6 or 7; the
 * match clears the first script variable and calls Scene_SetupParty(0). */
MATCH s32 func_801F2C9C(s32 x, s32 y) {
    if (g_GameCellType == 1 && SYS_TestFlag(g_SceneEventFlags, 51) != 0 && (FIX_INT(x) - 68) < 3U) {
        if ((FIX_INT(y) - 42) < 3U && (g_Game.members[0].facing == FACING_UP_LEFT || (g_Game.members[0].facing - 6) < 2U)) {
            *g_ScriptVars = 0;
            Scene_SetupParty(0);
            return 1;
        }
    }
    return 0;
}

/* func_801F2D50 */
MATCH static void Area_ContainerYardStartEvent2CSelection4(void) {
    Scene_StartEvent(0x2C, 0);
    g_SceneEventState.selection = 4;
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2D90 */
#include "overlays/area/shared/Area_RunMode.inc.c"

#include "overlays/area/shared/Area_ActorSnapToGround.inc.c"

static void Area_DrawLightPillar(s32* pos);

#include "overlays/area/shared/Area_DrawActorLightPillar.inc.c"

#include "overlays/area/shared/Area_DrawLightPillar.inc.c"
