#ifndef OVERLAY_BMAGIC_MAGIC056_03_H
#define OVERLAY_BMAGIC_MAGIC056_03_H

/* The bmagic/magic056/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The effects the task starts: header.mode picks the routine g_BMagicEffectModeHandlers runs; mode 1 runs the dome too. */
typedef enum BMagicSacrificeEffectMode {
    BMAGIC_SACRIFICE_EFFECT_DOME   = 0,
    BMAGIC_SACRIFICE_EFFECT_SHADOW = 2,
    BMAGIC_SACRIFICE_EFFECT_CLONE  = 3
} BMagicSacrificeEffectMode;

/* D_801EEC10 */
/* D_801F0754 */
/* func_800AFB48 */
u8 Battle_CopyCellPalette(PartyMember* battler);

/* D_801F0760 */

void Effect_PrimeTintOnScriptReady(void);
void Effect_CopyBattlerCoords(void);
void Effect_CopyBattlerCoords_801EFAD8(void);
void Effect_CountDownTimerCapped(void);
void Effect_CountUpAndStepAt30(void);

#endif
