#ifndef OVERLAY_BMAGIC_MAGIC073_03_H
#define OVERLAY_BMAGIC_MAGIC073_03_H

/* The bmagic/magic073/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

typedef StepHandlers6 BMagicVitalizeStepHandlers;

ASSERT_PSX_SIZE(BMagicVitalizeStepHandlers, 0x18);

/* D_801EEC04 */
extern const BMagicVitalizeStepHandlers g_BMagicVitalizeRunStepHandlers;
extern BMagicEffect*                    g_BMagicSparkle;

/* func_801F04A4 */
u8 BMagic_VitalizeCountBusy(void);

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BMagicEffect g_BMagicSparkles[];
#define BMAGIC_EFFECT_SLOTS    g_BMagicSparkles
#define BMAGIC_EFFECT_COUNT    160

/* The sparkle record being updated, its launch offset row and the shortest rise per type. */
#define EFFECT_SPARKLE_TASK    g_BMagicSparkle
#define EFFECT_SPARKLE_OFFSETS g_BMagicSparkleOffsets
#define EFFECT_SPARKLE_RISE    g_BMagicSparkleRises
extern Pos2 g_BMagicSparkleOffsets[];
extern u8   g_BMagicSparkleRises[];
/* The sparkle count of each type, and the launch delay step between its groups of four. */
#define EFFECT_SPARKLE_COUNTS g_BMagicSparkleCounts
#define EFFECT_SPARKLE_DELAYS g_BMagicSparkleDelays
extern u8 g_BMagicSparkleCounts[];
extern u8 g_BMagicSparkleDelays[];
/* The colour rows of each type. */
#define EFFECT_SPARKLE_COLORS g_BMagicSparkleColors
extern u8 g_BMagicSparkleColors[][4][3];

void Effect_SparkleLaunch(void);

void BMagic_VitalizeSlotUpdate(void);
void Effect_EndRecovery(void);
void Effect_FadePaletteIn(void);
void Effect_FadePoisonedBattlerPalette(void);
void Effect_NextStepUnderTickLimit(void);
void Effect_ReplaceSlotPaletteFade(void);

/* func_801F0454 */
void BMagic_VitalizeEffectClear(void);

void BMagic_VitalizeRunStep(void);
void BMagic_VitalizeSparkleUpdate(void);

#define BMAGIC_VITALIZE_SLOT_MODE_COUNT 1
/* D_801F066C */
extern Callback g_BMagicVitalizeSlotModeHandlers[BMAGIC_VITALIZE_SLOT_MODE_COUNT];

#endif
