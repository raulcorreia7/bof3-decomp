/* area118: code that recurs in other area overlays. */
#include "area118_13.h"
#include "overlays/area/shared/Area_FindTriggerBox.h"

MATCH static u8 func_801F4C08(u8 member) {
    AREA_FIND_TRIGGER_BOX_DO(member, D_801F5994, 0);
}

#include "overlays/area/shared/Area_TriggerWalkSync.inc.c"

MATCH void func_801F4CD0(void) {
    AREA_TRIGGER_WALK_SYNC_FLAGGED(func_801F4C08, D_801F5994, D_801F5998, D_801F5999);
}

MATCH s32 func_801F502C(s32 x, s32 y) {
    AREA_TOGGLE_TRIGGER_SWITCH(x, y, D_801F59E0, D_801F59E1, D_801F59E2, D_801F59E3);
}
