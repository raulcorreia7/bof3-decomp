/* area148: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area148_13.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2C5C */
MATCH void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(D_801F4FC4, SELF(Actor)->header.step);
}

#include "overlays/area/shared/func_801F2C48.h"

MATCH void func_801F2CA0(void) {
    Actor* work;
    Actor* cell;
    Actor* actor;
    s32    entry;
    s32    pair;
    s16    screen_y;
    work                     = SELF(Actor);
    entry                    = work->pos.x.part.integer;
    pair                     = entry * 2;
    work->direction          = work->pos.y.part.integer == 0;
    cell                     = SELF(Actor);
    cell->pos.x.part.integer = AREA_PAYLOAD_FIELD(D_801F4FC4, u8, 0x40, pair);
    cell->pos.y.part.integer = AREA_PAYLOAD_FIELD(D_801F4FC4, u8, 0x41, pair);
    cell->pos.z.part.integer = AREA_PAYLOAD_FIELD(D_801F4FC4, u16, 0x14, pair);
    cell->gravity            = AREA_PAYLOAD_FIELD(D_801F4FC4, s32, 0x2C, entry * 4);
    cell->screen_x           = AREA_PAYLOAD_FIELD(D_801F4FC4, u16, 0x20, pair);
    cell->unk_32             = AREA_PAYLOAD_FIELD(D_801F4FC4, u8, 0x4C, entry);
    cell->header.step += 1;
    cell->screen_y = 0;
    AREA_ENTRY_CELL_AWAY_STEP(128, 1)
    Area_Update(0);
}

#include "overlays/area/shared/WorldMap_AdvanceWhenPartyNear.h"

#include "overlays/area/shared/WorldMap_AdvanceAreaWhenPartyNear.h"

#include "overlays/area/shared/Actor_SlideScreenToEdge.h"
