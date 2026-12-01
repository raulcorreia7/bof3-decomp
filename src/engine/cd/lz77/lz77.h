#ifndef OVERLAY_CD_LZ77_H
#define OVERLAY_CD_LZ77_H

#include "types.h"

void LZ77_DecodeBegin(u8* dest);
s32  LZ77_DecodeStep(void);

#endif
