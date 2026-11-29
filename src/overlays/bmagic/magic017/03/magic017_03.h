#ifndef OVERLAY_BMAGIC_MAGIC017_03_H
#define OVERLAY_BMAGIC_MAGIC017_03_H

/* The bmagic/magic017/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

#define MAGIC017_STEP_COUNT 10

typedef struct Magic017StepRoutines {
    Callback steps[MAGIC017_STEP_COUNT];
} Magic017StepRoutines;

extern Magic017StepRoutines D_801EEC10;

/* The battle/battle/15 sprite-cell routines, called with a battler or the effect work record. */
/* func_800AFB48 */
u32 Battle_CopyCellPalette(PartyMember* record);

#endif
