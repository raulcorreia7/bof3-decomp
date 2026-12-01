#ifndef OVERLAY_SYS_FLAGS_H
#define OVERLAY_SYS_FLAGS_H

#include "types.h"

void SYS_SetFlag(void* bits, u8 bit_index);
void SYS_ClearFlag(void* bits, u8 bit_index);
s32  SYS_TestFlag(void* bits, s32 bit_index);
void SYS_ToggleFlag(void* bits, u8 bit_index);

#endif
