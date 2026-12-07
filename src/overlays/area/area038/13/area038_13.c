/* area038: one source file; the bytes show no boundary inside this image. */
#include "area038_13.h"

/* func_801F2C04 */
MATCH static s32 Area_ClearCellColumn(void) {
    Area_CellSetColumn(0xC, 0x1E, 0x1C, 0x1D, 0);
}

MATCH static void func_801F2C4C(void) {
    Area_CellSetColumn(0xC, 0x1E, 0x1C, 0x1D, 0xC0);
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

MATCH static void func_801F2C94(void) {
    if (g_PartyFieldOrder[1] != CHAR_ID_RYU_YOUNG) {
        return;
    }
    ACTOR_SEED_PARTY_SLOT(1, D_801F302C, 6, 3)
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

MATCH static void func_801F2E60(void) {
    if (g_PartyFieldOrder[2] != CHAR_ID_RYU_YOUNG) {
        return;
    }
    ACTOR_SEED_PARTY_SLOT(2, D_801F302C, 6, 3)
}
