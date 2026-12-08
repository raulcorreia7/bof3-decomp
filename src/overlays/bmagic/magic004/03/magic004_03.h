#ifndef OVERLAY_BMAGIC_MAGIC004_03_H
#define OVERLAY_BMAGIC_MAGIC004_03_H

/* The bmagic/magic004/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EEC04 */
extern BMagicEffectStepHandlers g_BMagicOverlayModeHandlers;

/* D_801EEC18 */
extern u8  D_801EFE10[];
/* D_801EFE11 */
extern u8  g_BMagicElementalStrikeTintG[];
/* D_801EFE12 */
extern u8  g_BMagicElementalStrikeTintB[];
/* D_801EFE34 */
extern u8  g_BMagicElementalStrikePlaceStepHandlers[];
/* D_801EFE40 */
extern u16 g_BMagicElementalStrikeHitCues[];

/* D_801EFE60 */
extern Callback BMagic_StepHandlers[];

void Effect_LowerTickerStepOnReady(void);
void Effect_SetDuration(void);

#endif
