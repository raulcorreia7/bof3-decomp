#ifndef PSX_GPU_TYPES_H
#define PSX_GPU_TYPES_H

#include "platform/types.h"

/* PS1 GPU ordering-table link word and primitive tag cell.
 * Defined before PsyQ <libgpu.h> so ClearOTag / DrawOTag pick up OT_TYPE. */
#ifndef OT_TYPE
typedef uptr OT_TYPE;
#define OT_TYPE OT_TYPE
#endif
#ifndef O_TAG
typedef uptr O_TAG;
#define O_TAG O_TAG
#endif

#endif
