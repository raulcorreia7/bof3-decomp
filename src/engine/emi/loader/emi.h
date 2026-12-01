#ifndef OVERLAY_EMI_LOADER_H
#define OVERLAY_EMI_LOADER_H

#include "types.h"
#include "sys/cd_format.h"

void    EMI_Init(void);
void    EMI_ArchiveLoad(u32 emi_id);
DiscLba EMI_ArchiveGetSector(EMISlotId emi_id);
void    EMI_ArchiveStart(void);
void    CD_OnSync(s32 status, u8* result);
void    CD_OnReady(u8 status, u8* result);
void    EMI_SectorCopy(void);
void    EMI_ArchiveEnd(void);
bool    EMI_IsReady(void);
void    CD_Update(void);
void    CD_Idle(void);
void    CD_SetSpeed(void);
void    CD_Seek(void);
void    CD_OnSeek(void);
void    CD_Read(void);
void    CD_OnRead(void);
void    CD_Pause(void);
void    CD_OnPause(void);
void    EMI_UpdateStream(void);
void    func_80163230(void);
void    EMI_SectorDecompress(void);
void    EMI_SectorCopyToScratchpad(void);
void    EMI_SectorUploadImage(void);
void    EMI_VABUploadBody(void);
void    EMI_ReadToc(void);
void    EMI_LoadToRam(void);
void    EMI_LoadCompressed(void);
void    EMI_LoadToVRAM(void);
void    EMI_VABLoadHeader(void);
void    EMI_VABLoadBody(void);
void    EMI_LoadSE(void);
void    EMI_LoadSequence(void);
s32     EMI_NextEntry(u8 slot);
void    EMI_Update(void);
void    EMI_PartyLoadArchives(u8 member_a, u8 member_b, u8 member_c, u8 family);
void    EMI_ArchiveLoadFamily(u8 index, u8 family);
void    EMI_PartyLoadCode(u8 member_a, u8 member_b, u8 member_c);
void    EMI_PartyLoad(u8 member_a, u8 member_b, u8 member_c, u8 family);
u8      EMI_PartyFindArchive(u8 member_a, u8 member_b, u8 member_c);

#endif
