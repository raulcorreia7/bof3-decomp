#include "engine/slus/slus.h"

/* Returns one loader slot's disc start LBA from the file table. */
MATCH DiscLba EMI_ArchiveGetSector(EMISlotId emi_id) {
    return g_EmiSlotLbas[emi_id];
}
