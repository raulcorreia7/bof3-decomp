#include "engine/slus/slus.h"

const GuestCallback g_CDStateHandlers[CD_STATE_COUNT] = {
    GUEST_CELL(CD_Idle),   GUEST_CELL(CD_SetSpeed), GUEST_CELL(CD_Seek),    GUEST_CELL(CD_OnSeek), GUEST_CELL(CD_Read),
    GUEST_CELL(CD_OnRead), GUEST_CELL(CD_Pause),    GUEST_CELL(CD_OnPause), GUEST_CELL(CD_Idle),
};

const EmiRingSteps g_EmiRingSteps = {
    {
     (uptr)func_80163230,
     (uptr)EMI_SectorCopyToScratchpad,
     (uptr)EMI_SectorDecompress,
     (uptr)EMI_SectorUploadImage,
     (uptr)EMI_VABUploadBody,
     (uptr)EMI_DoNothing,
     }
};

const u8 D_80149C78[0x18] = {
    0x08, 0x09, 0x08, 0x09, 0x08, 0x08, 0x08, 0x08, 0x08, 0x09, 0x09, 0x09,
    0x08, 0x08, 0x09, 0x09, 0x08, 0x09, 0x09, 0x09, 0x09, 0x00, 0x00, 0x00,
};
