/* area147: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area147_13.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2C04 */
MATCH static s32 Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaStepHandlers, SELF(Actor)->header.step);
}

#include "overlays/area/shared/func_801F2C48.h"

MATCH void func_801F2C48(void) {
    Actor* work;
    Actor* cell;
    Actor* actor;
    s32    entry;
    s32    pair;
    s16    screen_y;

    work                   = SELF(Actor);
    entry                  = COORD_INT(work->pos.x);
    pair                   = entry * 2;
    work->direction        = COORD_INT(work->pos.y) == 0;
    cell                   = SELF(Actor);
    COORD_INT(cell->pos.x) = AREA_PAYLOAD_FIELD(D_801F35C0, u8, 0, pair);
    COORD_INT(cell->pos.y) = AREA_PAYLOAD_FIELD(D_801F35C0, u8, 1, pair);
    COORD_INT(cell->pos.z) = AREA_PAYLOAD_FIELD(D_801F35A0, u16, 0, pair);
    cell->screen_x         = AREA_PAYLOAD_FIELD(D_801F35B0, u16, 0, pair);
    cell->sort_key         = AREA_PAYLOAD_FIELD(D_801F35D0, u8, 0, entry);
    cell->header.step += 1;
    cell->screen_y = 0;
    AREA_ENTRY_CELL_AWAY_STEP(128, 1)
    Area_Update(0);
}

#include "overlays/area/shared/WorldMap_AdvanceWhenPartyNear.h"

#include "overlays/area/shared/WorldMap_AdvanceAreaWhenPartyNear.h"

#include "overlays/area/shared/Actor_SlideScreenToEdge.h"

Callback g_AreaStepHandlers[5] = {func_801F2C48, WorldMap_AdvanceAreaWhenPartyNear, Actor_SlideScreenToEdge, Actor_AdvanceOutsidePartyCell, Area_AdvanceCountdown};
