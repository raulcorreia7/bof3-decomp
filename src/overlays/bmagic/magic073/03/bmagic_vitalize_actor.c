/* magic073: code that recurs in other battle magic overlays. */
#include "magic073_03.h"

typedef struct BMagicVitalizeSparkleStepHandlers {
    Callback steps[3];
} BMagicVitalizeSparkleStepHandlers;

static const BMagicVitalizeSparkleStepHandlers s_BMagicVitalizeSparkleStepHandlers;

#include "overlays/bmagic/shared/Effect_LaunchSparkleBurst.inc.c"

/* func_801EF06C */
MATCH static void BMagic_VitalizeActorStart(void) {
    PartyMember* battler;
    u8           slot;
    u8           index;
    u8           count;
    u8           i;

    EFFECT_LAUNCH_SPARKLE_BURST();
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_PaletteFadeIn.inc.c"

/* func_801EF4E4 */
#include "overlays/bmagic/shared/Effect_NextStepUnderTickLimit.inc.c"

/* func_801EF52C */
/* func_801EF6B8 */
#include "overlays/bmagic/shared/Effect_PoisonFade.inc.c"

/* func_801EF6B8 */

static void Effect_SparkleDrawDisc(void);
static void Effect_SparkleDrawRays(u16 angle, u16 radius);
static void Effect_SparkleDrawWedges(u16 angle, u16 radius);

/* func_801EF724 */
MATCH void BMagic_VitalizeSlotUpdate(void) {
    SYS_DISPATCH_TASK((g_BMagicEffectModeHandlers + 1), mode, D_801F21F0);
}

/* func_801EF768 */
MATCH static void BMagic_VitalizeSparkleUpdate(void) {
    BMagicVitalizeSparkleStepHandlers handlers;
    u8                                radius;

    handlers = s_BMagicVitalizeSparkleStepHandlers;
    handlers.steps[D_801F21F0->header.step]();
    if ((D_801F21F0->header.flags & BMAGIC_EFFECT_IN_USE) && D_801F21F0->header.step != 0) {
        Effect_SparkleDrawDisc();
        if (D_801F21F0->phase_0C & 0x3) {
            Effect_SparkleDrawRays(g_FrameCount >> 1, D_801F21F0->unk_06);
            radius = D_801F21F0->unk_06;
            Effect_SparkleDrawWedges((g_FrameCount >> 1) + 4, radius + (radius >> 1));
        }
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SparkleLaunch.inc.c"

/* func_801EFA64 */
MATCH static void BMagic_VitalizeSparkleSway(void) {
    s32 wave;
    u16 phase;
    u8  tick;

    BMAGIC_SWAY_ADVANCE_WORK(D_801F21F0)
}

/* func_801EFB14 */
MATCH static void BMagic_VitalizeSparkleSwayEnd(void) {
    u16 phase;
    u8  timer;

    BMAGIC_SWAY_EFFECT_WORK(D_801F21F0, BMagic_VitalizeEffectClear)
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SparkleDraw.inc.c"

/* D_801EEC04 */
const BMagicVitalizeStepHandlers g_BMagicVitalizeRunStepHandlers = {
    {BMagic_VitalizeActorStart, Effect_ReplaceSlotPaletteFade, Effect_FadePaletteIn, Effect_NextStepUnderTickLimit, Effect_FadePoisonedBattlerPalette, Effect_EndRecovery}};

/* D_801EEC1C */
static const BMagicVitalizeSparkleStepHandlers s_BMagicVitalizeSparkleStepHandlers = {{Effect_SparkleLaunch, BMagic_VitalizeSparkleSway, BMagic_VitalizeSparkleSwayEnd}};
