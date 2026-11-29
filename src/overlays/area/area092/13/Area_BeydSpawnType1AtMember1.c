#include "area092_13.h"
#include "overlays/area/shared/Actor_SeedPartySlot.h"

/* Give the second party member a field actor: claim a free slot and seed its row from the member. */
/* func_801F3708 */
MATCH void Area_BeydSpawnType1AtMember1(void) {
    ACTOR_SEED_PARTY_SLOT(1, D_801F3A90, 6, 1)
}
