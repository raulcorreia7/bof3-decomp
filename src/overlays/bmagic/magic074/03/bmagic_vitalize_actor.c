/* magic074: code that recurs in other battle magic overlays. */
#include "magic074_03.h"
#include "overlays/bmagic/shared/Effect_LaunchSparkleBurst.h"

/* func_801EF058 */
MATCH void BMagic_VigorActorStart(void) {
    PartyMember* battler;
    u8           slot;
    u8           index;
    u8           count;
    u8           i;

    EFFECT_LAUNCH_SPARKLE_BURST();
}

#include "overlays/bmagic/shared/Effect_ReplaceSlotPaletteFade.h"

#include "overlays/bmagic/shared/Effect_FadePaletteIn.h"

/* func_801EF4D0 */

#include "overlays/bmagic/shared/Effect_NextStepUnderTickLimit.h"

/* func_801EF518 */

#include "overlays/bmagic/shared/Effect_FadePoisonedBattlerPalette.h"

/* func_801EF6A4 */

#include "overlays/bmagic/shared/Effect_EndRecovery.h"

static void Effect_SparkleDrawDisc(void);
static void Effect_SparkleDrawRays(u16 angle, u16 radius);
static void Effect_SparkleDrawWedges(u16 angle, u16 radius);

/* func_801EF710 */
MATCH void BMagic_DispatchEffectModeAt1(void) {
    SYS_DISPATCH_TASK((g_BMagicEffectModeHandlers + 1), mode, D_801F20DC);
}

/* func_801EF754 */
MATCH static void BMagic_VigorSparkleUpdate(void) {
    StepHandlers3 handlers;
    u8            radius;

    handlers = D_801EEC1C;
    handlers.steps[D_801F20DC->header.step]();
    if ((D_801F20DC->header.flags & BMAGIC_EFFECT_IN_USE) && D_801F20DC->header.step != 0) {
        Effect_SparkleDrawDisc();
        if (D_801F20DC->phase_0C & 0x3) {
            Effect_SparkleDrawRays(g_FrameCount >> 1, D_801F20DC->unk_06);
            radius = D_801F20DC->unk_06;
            Effect_SparkleDrawWedges((g_FrameCount >> 1) + 4, radius + (radius >> 1));
        }
    }
}

#include "overlays/bmagic/shared/Effect_SparkleLaunch.h"

/* func_801EFA50 */
MATCH void BMagic_VigorSparkleSway(void) {
    s32 wave;
    u16 phase;
    u8  tick;

    BMAGIC_SWAY_ADVANCE_WORK(D_801F20DC)
}

/* func_801EFB00 */
MATCH void BMagic_VigorSparkleSwayEnd(void) {
    u16 phase;
    u8  timer;

    BMAGIC_SWAY_EFFECT_WORK(D_801F20DC, BMagic_VigorEffectClear)
}

#include "overlays/bmagic/shared/Effect_SparkleDrawRays.h"

#include "overlays/bmagic/shared/Effect_SparkleDrawWedges.h"

#include "overlays/bmagic/shared/Effect_SparkleDrawDisc.h"

StepHandlers6 g_BMagicVigorRunStepHandlers = {
    {BMagic_VigorActorStart, Effect_ReplaceSlotPaletteFade, Effect_FadePaletteIn, Effect_NextStepUnderTickLimit, Effect_FadePoisonedBattlerPalette, Effect_EndRecovery}};

StepHandlers3 D_801EEC1C = {{Effect_SparkleLaunch, BMagic_VigorSparkleSway, BMagic_VigorSparkleSwayEnd}};
