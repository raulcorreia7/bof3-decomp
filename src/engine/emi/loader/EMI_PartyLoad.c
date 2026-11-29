#include "engine/slus/slus.h"

/* Loads the party's character data for the three members. */
MATCH void EMI_PartyLoad(u8 member_a, u8 member_b, u8 member_c, u8 family) {
    u8  slot;
    s32 hint;

    slot = EMI_PartyFindArchive(member_a, member_b, member_c);
    hint = g_EmiLoadedCharacterIndex;
    if (family != 0u) {
        if (hint != slot) {
            goto rearm;
        }
        return;
    }
    if (hint == (slot | 0x80u)) {
        return;
    }
rearm:
    EMI_ArchiveLoadFamily(slot, family);
}
