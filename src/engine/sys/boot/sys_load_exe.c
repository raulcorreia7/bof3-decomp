/* The CD read and the executable load. */
#include "engine/slus/slus.h"
#include "platform/emi.h"

/* Starts one disc read sized from a byte count and waits until the read finishes or returns a terminal status. */
/* func_8014E0A8 */
MATCH static s32 SYS_ReadCD(s32 size, void* buffer, s32 sectors) {
    s32 sector_count;
    s32 status;
    PORT(s32 last = -1;)
    PORT(u32 frames = 0;)

    ReturnValueIfNull(buffer, -1);
    sector_count = size + 0x7FF;
    if (sector_count < 0) {
        sector_count = size + 0xFFE;
    }

    Fix_StartDiscRead(sector_count >> 11, buffer, sectors);

    while (1) {
        status = CdReadSync(1, NULL);
        if (status <= 0) {
            return status;
        }

        PORT(if (Fix_ReadStalled(status, &last, &frames, EMI_STREAM_TIMEOUT_FRAMES)) return -1;)
        VSync(0);
    }
}

/* Reads one EXE file into RAM in two sector-sized steps and copies the first staged header block into the boot scratch area. */
/* func_8014E0FC */
MATCH s32 SYS_LoadExe(const char* path) {
    const char* current_path;
    s32         sectors;
    s32         attempts;
    u32*        exe_size;
    CdlFILE     file;
    u32*        src;
    u32*        dest;

    ReturnValueIfNull(path, -1);
    current_path = path;
    sectors      = 0x80;
    attempts     = 0;
    exe_size     = &g_LogoHeader.exec.t_size;

    for (;;) {
        if (CdSearchFile(&file, (char*)current_path) != NULL) {
            if (Fix_SeekExe(CdControl(CdlSetloc, (u8*)&file, NULL)) &&
                SYS_ReadCD(EMI_SECTOR_SIZE, g_SysSectorBuffer, sectors) == 0) {
                Port_LoadRecord(struct XF_HDR, g_LogoHeader, g_SysSectorBuffer);
                PORT(if (!Fix_ExeFits(g_LogoHeader.key, g_LogoHeader.exec.t_addr, *exe_size, g_LogoHeader.exec.pc0,
                                      file.size)) return -1;)
                CdIntToPos(CdPosToInt(&file.pos) + 1, &file.pos);
                if (Fix_SeekExe(CdControlB(CdlSetloc, (u8*)&file, NULL)) &&
                    SYS_ReadCD(exe_size[0], MEM_PTR(void, PORT_EXPR(exe_size[-1], g_LogoHeader.exec.t_addr)),
                               sectors) == 0) {
                    attempts += 1;
                    return 0;
                }
            }
        }

        attempts += 1;
        if (attempts >= 10) {
            return -1;
        }
    }
}
