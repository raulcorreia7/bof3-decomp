#ifndef OVERLAY_BMAGIC_MAGIC129_03_H
#define OVERLAY_BMAGIC_MAGIC129_03_H

/* The bmagic/magic129/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"
#include "battle/bmagic.h"

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
/* D_801F05B8 */
extern BattleEffect g_BMagicHolocaustEffects[];
#define BMAGIC_EFFECT_SLOTS g_BMagicHolocaustEffects
#define BMAGIC_EFFECT_COUNT 64

/* The two staged screen points: the target (+0x04) and the start (+0x00). */
extern s16 D_1F800008[];

void Effect_RequestTargetOnTimerZero(void);
void Effect_CountUpTimerByTwoAndStep(void);

#endif
