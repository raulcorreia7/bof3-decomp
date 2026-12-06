#ifndef OVERLAY_BMAGIC_MAGIC213_03_H
#define OVERLAY_BMAGIC_MAGIC213_03_H

/* The bmagic/magic213/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* g_BMagicNotingTargetStepHandlers */
/* D_801EF8A4 */
extern Callback     g_BMagicNotingTargetStepHandlers[];
extern Callback     D_801EF8B4[];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect D_801EF8C0[];
#define BMAGIC_EFFECT_SLOTS         D_801EF8C0
#define BMAGIC_EFFECT_COUNT         64
#define BMAGIC_EFFECT_SETUP_HANDLER BMagic_NotingStart
#define BMAGIC_EFFECT_START_HANDLER Effect_StartOnZeroTick
#define BMAGIC_EFFECT_SLOT_STEP     BMagic_NotingSparkleUpdate

void BMagic_NotingSparkleDraw(void);
void BMagic_NotingSparkleEnd(void);
void BMagic_NotingSparklePlace(void);
void BMagic_NotingTargetFadeDown(void);
void BMagic_NotingTargetFadeUp(void);
void BMagic_NotingTargetStart(void);
void Effect_TickOnZeroTick(void);

#endif
