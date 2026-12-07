/* The CD read and the executable load. */
#include "engine/slus/slus.h"
#include "common/copy.h"

/* Starts one disc read sized from a byte count and waits until the read finishes or returns a terminal status. */
/* func_8014E0A8 */
MATCH static s32 SYS_ReadCD(s32 size, void* buffer, s32 sectors) {
    s32 sector_count;
    s32 status;

    sector_count = size + 0x7FF;
    if (sector_count < 0) {
        sector_count = size + 0xFFE;
    }

    CdRead(sector_count >> 11, buffer, sectors);

    while (1) {
        status = CdReadSync(1, NULL);
        if (status <= 0) {
            return status;
        }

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

    current_path = path;
    sectors      = 0x80;
    attempts     = 0;
    exe_size     = &g_LogoHeader.exec.t_size;

    for (;;) {
        if (CdSearchFile(&file, (char*)current_path) != NULL) {
            CdControl(CdlSetloc, (u_char*)&file, NULL);
            if (SYS_ReadCD(EMI_SECTOR_SIZE, g_SysSectorBuffer, sectors) == 0) {
                Cpy16* s = (Cpy16*)g_SysSectorBuffer;
                Cpy16* d = (Cpy16*)&g_LogoHeader;
                Cpy16* e = s + 8;
                u32    w0;
                u32    w1;

                do {
                    *d++ = *s++;
                } while (s != e);

                w0      = s->w[0];
                w1      = s->w[1];
                d->w[0] = w0;
                d->w[1] = w1;
                /* FAKE: barrier orders word-copy ahead of CD call. */
                FAKE_ORDER_FENCE();

                CdIntToPos(CdPosToInt(&file.pos) + 1, &file.pos);
                CdControlB(CdlSetloc, (u_char*)&file, NULL);

                if (SYS_ReadCD(exe_size[0], (void*)exe_size[-1], sectors) == 0) {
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
