#ifndef OVERLAY_BMAGIC_MAGIC087_03_H
#define OVERLAY_BMAGIC_MAGIC087_03_H

/* The bmagic/magic087/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801F0530 */
extern Callback g_BMagicSilenceOrbitHandlers[];

extern Callback     D_801F0540[];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect D_801F054C[];
extern MagicModule  g_BMagicModule;
#define BMAGIC_EFFECT_SLOTS         D_801F054C
#define BMAGIC_EFFECT_COUNT         80
#define BMAGIC_EFFECT_SETUP_HANDLER BMagic_SilenceStart
#define BMAGIC_EFFECT_START_HANDLER Effect_MarkDamagedOnZeroTick
#define BMAGIC_EFFECT_SLOT_STEP     BMagic_DispatchEffectModeAt6
/* The shade step of the square's outline for each value of the frame counter (unk_04). */

/* func_801EF580 */

/* func_801F0014 */

#endif
