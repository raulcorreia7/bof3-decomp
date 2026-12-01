#ifndef OVERLAY_BMAGIC_MAGIC158_03_H
#define OVERLAY_BMAGIC_MAGIC158_03_H

/* The bmagic/magic158/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The angle cell the effect's sine and cosine pair share. */
extern s16          D_1F800004;
/* The tint rows the effect picks from: three bytes (red, green, blue) each. */
extern u8           D_801EF76C[];
extern Callback     D_801EF788[];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect D_801EF794[];
#define BMAGIC_EFFECT_SLOTS         D_801EF794
#define BMAGIC_EFFECT_COUNT         64
#define BMAGIC_EFFECT_SPAWN_COUNT   16
#define BMAGIC_EFFECT_SETUP_HANDLER func_801EED04
#define BMAGIC_EFFECT_START_HANDLER Effect_MarkDamagedOnZeroTick
#define BMAGIC_EFFECT_SLOT_STEP     BMagic_DispatchEffectMode
/* func_801EF2F0 */
void BMagic_MonopolizeStarSetMatrix(void);

#endif
