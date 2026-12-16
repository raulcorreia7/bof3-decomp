#ifndef OVERLAY_BMAGIC_MAGIC074_03_H
#define OVERLAY_BMAGIC_MAGIC074_03_H

/* The bmagic/magic074/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

typedef StepHandlers6 BMagicVigorStepHandlers;

ASSERT_PSX_SIZE(BMagicVigorStepHandlers, 0x18);

/* D_801EEC04 */
extern const BMagicVigorStepHandlers g_BMagicVigorRunStepHandlers;
extern BMagicEffect*                 g_BMagicSparkle;

/* func_801EF710 */
void BMagic_VigorSlotUpdate(void);
/* func_801F0440 */
void BMagic_VigorEffectClear(void);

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
extern u8 g_BMagicSparkleDelays[];
/* The colour rows of each type. */
#define EFFECT_SPARKLE_COLORS g_BMagicSparkleColors
extern u8 g_BMagicSparkleColors[][4][3];

void Effect_SparkleLaunch(void);

void Effect_EndRecovery(void);
void Effect_FadePaletteIn(void);
void Effect_FadePoisonedBattlerPalette(void);
void Effect_NextStepUnderTickLimit(void);
void Effect_ReplaceSlotPaletteFade(void);

void BMagic_VigorRunStep(void);
void BMagic_VigorSparkleUpdate(void);

#define BMAGIC_VIGOR_SLOT_MODE_COUNT 1
/* D_801F0558 */
extern Callback g_BMagicVigorSlotModeHandlers[BMAGIC_VIGOR_SLOT_MODE_COUNT];

#endif
