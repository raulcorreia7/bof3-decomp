#ifndef SLUS_SYSTEM_H
#define SLUS_SYSTEM_H

#include "types.h"
#include "sys/cd_format.h"
#include "common/callback.h"
#include "engine/sys/flags/flags.h"
#include "engine/input/pad/pad.h"
#include "engine/emi/loader/emi.h"
#include "engine/sys/boot/boot.h"
#include "engine/cd/lz77/lz77.h"

/* The executable's system, archive, input and decompression functions, in address order. */
/* func_8014EA80 */
void SYS_StartFrontend(void);
/* func_801501E4 */
void SYS_CopyString(u8* dest, u8* src, s32 limit);
/* func_8015AC8C */
void SYS_InitScratchpad(u8* panel);
/* func_8015B2AC */
void SYS_TransformLightVector(s16* out, s32* in);

#endif
