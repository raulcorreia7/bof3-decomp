/* magic073: the overlay's own code, ahead of the first recurring or proven edge. */
#include "magic073_03.h"

#include "overlays/bmagic/shared/Effect_LaunchSparkleBurst.h"

#include "overlays/bmagic/shared/Effect_SpawnTargetFades.h"

static void BMagic_VitalizeSpawn(void);
static void func_801EEF50(void);

/* func_801EEC28 */
MATCH static void BMagic_VitalizeTask(void) {
    PartyMember* saved;
    u8           i;

    BMagic_DispatchTaskPair(BMagic_VitalizeSpawn, func_801EEF50);

    for (i = 0; i < BMAGIC_EFFECT_COUNT; i++) {
        if (BMAGIC_EFFECT_SLOTS[i].header.flags & BMAGIC_EFFECT_IN_USE) {
            saved                 = g_BattleEffectBattler;
            D_801F21F0            = &BMAGIC_EFFECT_SLOTS[i];
            g_BattleEffectBattler = BMAGIC_EFFECT_SLOTS[i].battler;
            BMagic_DispatchEffectModeAt1();
            g_BattleEffectBattler = saved;
        }
    }
}

/* func_801EED18 */
MATCH static void BMagic_VitalizeSpawn(void) {
    u32 slot;
    u8  i;
    u8  battler;
    u8  count;

    EFFECT_SPAWN_TARGET_FADES(0x26, 0);
}

MATCH static void func_801EEF50(void) {
    u16* flags;

    if (SELF(PartyMember)->param.tick == 0 && func_801F04A4() == 0) {
        BATTLE_RAISE_STATE(BATTLE_STATE_EFFECT_PLAYING);
        Effect_Reset();
    }
}

/* func_801EEFB0 */

#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.h"

MATCH void func_801EEFF4(void) {
    StepHandlers6 handlers;

    BMAGIC_DISPATCH_STEP_HANDLERS(D_801EEC04, header.step);
}
