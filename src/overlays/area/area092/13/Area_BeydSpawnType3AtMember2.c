#include "area092_13.h"
#include "overlays/area/shared/Actor_SeedPartySlot.h"

/* Give the third party member a field actor: claim a free slot and seed its row from the member. */
/* func_801F33AC */
MATCH void Area_BeydSpawnType3AtMember2(void) {
    ACTOR_SEED_PARTY_SLOT(2, D_801F3A88, 6, 3)
}
