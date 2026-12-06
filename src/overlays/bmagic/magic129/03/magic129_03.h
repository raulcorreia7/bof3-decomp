#ifndef OVERLAY_BMAGIC_MAGIC129_03_H
#define OVERLAY_BMAGIC_MAGIC129_03_H

/* The bmagic/magic129/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"
#include "battle/bmagic.h"

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
/* g_BMagicHolocaustBeamStepHandlers */
/* D_801F05B8 */
extern Callback     g_BMagicHolocaustBeamStepHandlers[];
extern BattleEffect D_801F05D8[];
#define BMAGIC_EFFECT_SLOTS D_801F05D8
#define BMAGIC_EFFECT_COUNT 64

/* The two staged screen points: the target (+0x04) and the start (+0x00). */
extern s16                 D_1F800008[];
/* D_801EEC04 */
extern const StepHandlers3 g_BMagicHolocaustStepHandlers;

void BMagic_HolocaustStart(void);
void Effect_RequestTargetOnTimerZero(void);
void BMagic_HolocaustBeamAim(void);
void BMagic_HolocaustBeamEnd(void);
void BMagic_HolocaustBeamSpawnSparks(void);
void BMagic_HolocaustSparkEnd(void);
void BMagic_HolocaustSparkPlace(void);
void BMagic_HolocaustSparkRise(void);
void BMagic_HolocaustSparkUpdate(void);
void Effect_CountUpTimerByTwoAndStep(void);

void BMagic_HolocaustBeamUpdate(void);

#endif
