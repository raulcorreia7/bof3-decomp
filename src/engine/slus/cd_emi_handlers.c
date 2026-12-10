#include "engine/slus/slus.h"

const GuestCallback g_CDStateHandlers[CD_STATE_COUNT] = {
    GUEST_CELL(CD_Idle),   GUEST_CELL(CD_SetSpeed), GUEST_CELL(CD_Seek),    GUEST_CELL(CD_OnSeek), GUEST_CELL(CD_Read),
    GUEST_CELL(CD_OnRead), GUEST_CELL(CD_Pause),    GUEST_CELL(CD_OnPause), GUEST_CELL(CD_Idle),
};

const EmiRingSteps g_EmiRingSteps = {
    {
     GUEST_CELL(func_80163230),
     GUEST_CELL(EMI_SectorCopyToScratchpad),
     GUEST_CELL(EMI_SectorDecompress),
     GUEST_CELL(EMI_SectorUploadImage),
     GUEST_CELL(EMI_VABUploadBody),
     GUEST_CELL(EMI_DoNothing),
     }
};

const u8 D_80149C78[0x18] = {
    0x08, 0x09, 0x08, 0x09, 0x08, 0x08, 0x08, 0x08, 0x08, 0x09, 0x09, 0x09,
    0x08, 0x08, 0x09, 0x09, 0x08, 0x09, 0x09, 0x09, 0x09, 0x00, 0x00, 0x00,
};
