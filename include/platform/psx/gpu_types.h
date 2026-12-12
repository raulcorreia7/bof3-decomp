#ifndef PSX_GPU_TYPES_H
#define PSX_GPU_TYPES_H

#include "platform/types.h"

/* PS1 GPU ordering-table link word and primitive tag cell, spelled through
 * psx_uptr so libgpu.h's OT_TYPE detection picks the pointer-sized type on
 * every host. Defined before PsyQ <libgpu.h> so ClearOTag / DrawOTag use it. */
#ifndef OT_TYPE
#define OT_TYPE psx_uptr
#endif
#ifndef O_TAG
#define O_TAG psx_uptr
#endif

#endif
