/* plp349: linked actor. */
#include "plp349_00.h"
#include "engine/game/00/game_00.h"

#include "overlays/plchar/shared/PlChar_AdvancePaletteScript.h"

#include "overlays/plchar/shared/PlChar_StartFacingScript.h"

#include "overlays/plchar/shared/PlChar_ClearSlotRefIfUnused.h"

static void PlChar_SpawnLinkedActor(u8 type, s32 x, s32 y, s32 cell_code);

/* func_801CEC18 */
MATCH s32 PlChar_ProbeCellSpawnLinked(s16 x, s16 y) {
    CHAR_PROBE_CELL_CODE(PlChar_SpawnLinkedActor);
}

/* func_801CEE24 */
#include "overlays/plchar/shared/PlChar_SpawnLinkedActor.h"

/* func_801CEF10 */
MATCH static void PlChar_RunFacingTurnSubMode(void) {
    SYS_DISPATCH_TASK(g_PlCharFacingTurnSubModeHandlers, 3, g_Self);
}

MATCH static void func_801CEF54(void) {
    /* FAKE: retail reads SND_SEPlay as void(s32). */
    ((void (*)(s32))SND_SEPlay)(SELF(Actor)->script_section + 0x100);
    Script_Request(((SELF(Actor)->direction - 1) / 2) + 0x42);
    SELF(Actor)->counter = 8;
    SELF(Actor)->work[0] = 1;
}

#include "overlays/plchar/shared/PlChar_UpdateLinkedFacing.h"

#include "overlays/plchar/shared/PlChar_ClearPanelModeIfUnused.h"
