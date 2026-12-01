/* magic074: the overlay's own code, ahead of the first recurring or proven edge. */
#include "magic074_03.h"

#include "overlays/bmagic/shared/Effect_LaunchSparkleBurst.h"

#include "overlays/bmagic/shared/Effect_SpawnTargetFades.h"

static void BMagic_VigorSpawn(void);

MATCH static void BMagic_VigorTask(void) {
    PartyMember* saved;
    u8           i;

    BMagic_DispatchTaskPair(BMagic_VigorSpawn, Effect_StartOnZeroTick);

    for (i = 0; i < BMAGIC_EFFECT_COUNT; i++) {
        if (BMAGIC_EFFECT_SLOTS[i].header.flags & BMAGIC_EFFECT_IN_USE) {
            saved                 = g_BattleEffectBattler;
            D_801F20DC            = &BMAGIC_EFFECT_SLOTS[i];
            g_BattleEffectBattler = BMAGIC_EFFECT_SLOTS[i].battler;
            BMagic_DispatchEffectModeAt1();
            g_BattleEffectBattler = saved;
        }
    }
}

MATCH static void BMagic_VigorSpawn(void) {
    u32 slot;
    u8  i;
    u8  battler;
    u8  count;

    EFFECT_SPAWN_TARGET_FADES(0x24, 1);
}

#include "overlays/bmagic/shared/Effect_StartOnZeroTick.h"

#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.h"

MATCH static void BMagic_VigorRunStep(void) {
    StepHandlers6 handlers;

    BMAGIC_DISPATCH_STEP_HANDLERS(g_BMagicVigorRunStepHandlers, header.step);
}
