#include "engine/slus/slus.h"

#include "slus.h"

const Callback g_CDStateHandlers[CD_STATE_COUNT] = {
    CD_Idle, CD_SetSpeed, CD_Seek, CD_OnSeek, CD_Read, CD_OnRead, CD_Pause, CD_OnPause, CD_Idle,
};

const EmiRingSteps g_EmiRingSteps = {{
    (u32)func_80163230,
    (u32)EMI_SectorCopyToScratchpad,
    (u32)EMI_SectorDecompress,
    (u32)EMI_SectorUploadImage,
    (u32)EMI_VABUploadBody,
    (u32)func_80163698,
}};

#include "slus.h"

const u8 D_80149C78[0x18] = {
    0x08, 0x09, 0x08, 0x09, 0x08, 0x08, 0x08, 0x08, 0x08, 0x09, 0x09, 0x09, 0x08, 0x08, 0x09, 0x09, 0x08, 0x09, 0x09, 0x09, 0x09, 0x00, 0x00, 0x00,
};
