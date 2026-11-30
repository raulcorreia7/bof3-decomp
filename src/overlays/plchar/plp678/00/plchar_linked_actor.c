/* plp678: linked actor. */
#include "plp678_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/PlChar_AdvancePaletteScript.h"

#include "overlays/plchar/shared/PlChar_StartFacingScript.h"

#include "overlays/plchar/shared/PlChar_ClearSlotRefIfUnused.h"

/* func_801CEC28 */
MATCH s32 PlChar_ProbeCellSpawnLinked(s16 x, s16 y) {
    CHAR_PROBE_CELL_CODE(PlChar_SpawnLinkedActor);
}

/* func_801CEE34 */
#include "overlays/plchar/shared/PlChar_SpawnLinkedActor.h"

/* func_801CEF20 */
MATCH void PlChar_RunFacingTurnSubMode(void) {
    SYS_DISPATCH_TASK(g_PlCharFacingTurnSubModeRoutines, 3, g_Self);
}

MATCH void func_801CEF64(void) {
    CHAR_START_FACING_TURN(PlChar_ProbeFacingClearance);
}

#include "overlays/plchar/shared/PlChar_ReleaseSpawnedActor.h"

#include "overlays/plchar/shared/PlChar_ClearModeIfUnused.h"
