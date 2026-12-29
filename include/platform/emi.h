#ifndef PLATFORM_EMI_H
#define PLATFORM_EMI_H

#include "platform/attributes.h"
#include "platform/config.h"
#include "platform/types.h"
#include "platform/psx/hw.h"

/*
 * Native 64-bit SE bank loading seam for EMI_LoadSE.
 *
 * Retail PS1 writes the 32-bit guest address of g_EmiBanks[bank].se_records
 * into g_EmiStream.load_arg and copies each 2048-byte sector through
 * EMI_SectorCopy(). On 64-bit hosts se_records holds an unpacked host/arena
 * PsxAddress that may lie outside the 32-bit guest arena, so native builds
 * read sectors directly into the unpacked destination buffer.
 *
 * Under MATCHING=1 these seams expand to retail code so EMI_LoadSE compiles
 * byte-identically to retail PS1.
 */
#if MATCHING

  #define Fix_LogoDriveReady()         (CdInit(), 1)
  #define Fix_LogoWait()               CdReadSync(0, 0)
  #define Fix_LogoSectorReady()        (CdReady(0, 0), 1)
  #define Fix_RequireEmi(valid, error) ((void)0)
  #define Fix_WaitVAB()                                     \
      while ((s16)SsVabTransCompleted(SS_IMMEDIATE) == 0) { \
      }
  #define Fix_StartDiscRead(count, buffer, mode)                                CdRead(count, buffer, mode)
  #define Fix_LogoLoaded(path)                                                  (SYS_LoadExe(path), 1)
  #define Fix_SeekExe(command)                                                  ((command), 1)

  #define Port_GuardEmiLoadSE(se_dest, step, bytes_left, ring_slot, get_sector) ((void)0)
  #define Port_EmiLoadSESetArg(load_arg, se_records)                            ((load_arg) = (u32)(se_records))

#else

  /* A failed transfer must release the busy flag and let the archive retry. */
  #define Fix_RequireEmi(valid, error)      \
      do {                                  \
          if (!(valid)) {                   \
              g_EmiReadStatus    = (error); \
              g_EmiStream.state  = 0;       \
              g_EmiVABUploadBusy = 0;       \
              return;                       \
          }                                 \
      } while (0)

/* SS_IMMEDIATE polls a DMA fence. Only a positive reply permits bank reuse. */
FIX_HELPER static inline int Fix_VABReady(s16 (*poll)(s16), s16 mode) {
    u32 remaining = 0x100000;
    s16 result;
    do {
        result = poll(mode);
    } while (result == 0 && --remaining);
    return result > 0;
}

  #define Fix_WaitVAB() Fix_RequireEmi(Fix_VABReady(SsVabTransCompleted, SS_IMMEDIATE), 2)
  #define Fix_StartDiscRead(count, buffer, mode) \
      do {                                       \
          if (!CdRead(count, buffer, mode))      \
              return -1;                         \
      } while (0)
  #define Fix_LogoLoaded(path)  (SYS_LoadExe(path) == 0)
  #define Fix_SeekExe(command)  (command)

/* A PS-X EXE loads whole sectors into cached main RAM. */
FIX_HELPER static inline int Fix_ExeFits(const char* key, u32 addr, u32 size, u32 entry, u32 file_size) {
    const u32 ram_end = BIOS_KERNEL_BASE + 0x200000u;
    u32       i;
    for (i = 0; i < 8; ++i) {
        if (key[i] != "PS-X EXE"[i])
            return 0;
    }
    return addr > BIOS_KERNEL_END && addr < ram_end && !(addr & 3) && size != 0 && size <= ram_end - addr &&
           !(size & 0x7FF) && size + 0x800u <= file_size && entry >= addr && entry - addr < size && !(entry & 3);
}

/* The CD reports the sectors remaining. A long transfer may progress across many frames. */
FIX_HELPER static inline int Fix_ReadStalled(s32 status, s32* last, u32* frames, u32 limit) {
    if (*last < 0 || status < *last) {
        *last   = status;
        *frames = 0;
    }
    return ++*frames > limit;
}

/* The logo must take ownership of an idle drive before installing stream callbacks. */
FIX_HELPER static inline int Fix_DiscIdle(int (*poll)(int, u8*), int (*vsync)(int), u32 limit) {
    s32 last   = -1;
    u32 frames = 0;
    s32 status;
    while ((status = poll(1, NULL)) > 0) {
        if (Fix_ReadStalled(status, &last, &frames, limit))
            return 0;
        vsync(0);
    }
    return status == 0;
}

  #define Fix_LogoDriveReady()  (CdInit() && Fix_DiscIdle(CdReadSync, VSync, EMI_STREAM_TIMEOUT_FRAMES))
  #define Fix_LogoWait()        ((void)0)
  #define Fix_LogoSectorReady() (CdReady(1, 0) == CdlDataReady)
  #define PSX_EMI_SECTOR_BYTES  0x800u
  #define PSX_EMI_SECTOR_WORDS  0x200u

PORT_HELPER static inline void Port_EmiLoadSE(u8* se_dest, u32* step, volatile u32* bytes_left, void* ring_slot,
                                              int (*get_sector)(void*, int)) {
    u8* dest          = se_dest + (*step * PSX_EMI_SECTOR_BYTES);
    u32 transfer_size = *bytes_left;

    if (transfer_size > PSX_EMI_SECTOR_BYTES) {
        *bytes_left = transfer_size - PSX_EMI_SECTOR_BYTES;
        get_sector(dest, (int)PSX_EMI_SECTOR_WORDS);
    } else {
        u32 transfer_words = (transfer_size + 3u) >> 2;

        get_sector(dest, (int)transfer_words);
        if (transfer_words != PSX_EMI_SECTOR_WORDS) {
            get_sector(ring_slot, (int)(PSX_EMI_SECTOR_WORDS - transfer_words));
        }
        *bytes_left = 0;
    }
    *step += 1;
}

  #define Port_GuardEmiLoadSE(se_dest, step, bytes_left, ring_slot, get_sector)       \
      do {                                                                            \
          Port_EmiLoadSE((se_dest), (step), (bytes_left), (ring_slot), (get_sector)); \
          return;                                                                     \
      } while (0)
  #define Port_EmiLoadSESetArg(load_arg, se_records) ((void)(load_arg), (void)(se_records))

#endif

#endif
