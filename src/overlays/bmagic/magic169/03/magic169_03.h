#ifndef OVERLAY_BMAGIC_MAGIC169_03_H
#define OVERLAY_BMAGIC_MAGIC169_03_H

/* The bmagic/magic169/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern s16           D_1F800004;
/* D_801EEC04 */
extern StepHandlers4 g_BMagicBenedictionStepHandlers;
/* g_BMagicBenedictionRunStepHandlers */
/* D_801EEC14 */
extern StepHandlers6 g_BMagicBenedictionRunStepHandlers;
void                 func_800AF764(void);
/* g_BMagicBenedictionMemberModeHandlers */
/* D_801F0420 */
extern Callback      g_BMagicBenedictionMemberModeHandlers[];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect  D_801F0424[];
extern MagicModule   g_BMagicModule;
#define BMAGIC_EFFECT_SLOTS D_801F0424
#define BMAGIC_EFFECT_COUNT 80

#endif
