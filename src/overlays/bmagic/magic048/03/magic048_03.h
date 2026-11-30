#ifndef OVERLAY_BMAGIC_MAGIC048_03_H
#define OVERLAY_BMAGIC_MAGIC048_03_H

/* The bmagic/magic048/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern Callback    D_801EF81C[];
extern MagicModule g_BMagicModule;
/* func_800AF3A0 */
void               Battle_StepRangeToward(VECTOR pos, s16 step);
/* func_801EF234 */
void               BMagic_DreamBreathMoteDraw(void);
/* func_801EF5C8 */
void               BMagic_DreamBreathMotePushMatrix(void);
void               func_801EF6A0(void);

#endif
