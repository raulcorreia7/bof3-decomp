/* magic106: the overlay's own code, ahead of the first recurring or proven edge. */
#include "magic106_03.h"

static void BMagic_DeathUpdateMode(void);

static void BMagic_DeathStart(void);

/* func_801EEC04 */
MATCH static void BMagic_DeathTask(void) {
    PartyMember* saved;
    PartyMember* swap;
    s32          count;

    BMagic_DispatchTaskPair(BMagic_DeathStart, Effect_MarkDamagedOnZeroTick);
    count = 0;
    do {
        if (g_BMagicDeathOrbits[(u8)count << 5] & 0x1) {
            saved                 = g_BattleEffectBattler;
            swap                  = D_801EFA14[(u8)count].owner;
            g_BMagicOrbit         = (BMagicOrbit*)(g_BMagicDeathOrbits + ((u8)count << 5));
            g_BattleEffectBattler = swap;
            BMagic_DeathUpdateMode();
            g_BattleEffectBattler = saved;
        }
        count += 1;
    } while ((u8)count < 96);
}

/* func_801EECE4 */
MATCH static void BMagic_DeathStart(void) {
    PartyMember* work;
    u8           i;
    u32          row;
    u8           growth;
    u8           slot;

    for (i = 0; i < 96; i++) {
        g_BMagicDeathOrbits[i << 5]       = 0;
        g_BMagicDeathOrbits[(i << 5) + 1] = 0;
        g_BMagicDeathOrbits[(i << 5) + 2] = 0;
    }
    work                         = SELF(PartyMember);
    work->pos.x.fixed            = g_Battle.selected_actor->pos.x.fixed;
    work->pos.y.fixed            = g_Battle.selected_actor->pos.y.fixed;
    work->pos.z.fixed            = g_Battle.selected_actor->pos.z.fixed + TO_COORD(256);
    work->param.timer            = 0;
    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->header.mode += 1;
    for (i = 0; i < 96; i++) {
        slot                          = BMagic_DeathSparkAlloc();
        row                           = slot << 5;
        D_801EFA14[slot].owner        = SELF(PartyMember);
        g_BMagicDeathOrbits[row + 1]  = 0;
        g_BMagicDeathOrbits[row + 4]  = i;
        growth                        = ((i >> 1) & 0x70) + RANDOM_MASK(0xF) + 1;
        g_BMagicDeathOrbits[row + 10] = growth;
        g_BMagicDeathOrbits[row + 8]  = 0x40 - growth;
        SELF(PartyMember)->param.timer += 1;
    }
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEEE0 */
MATCH static void BMagic_DeathUpdateMode(void) {
    BMagicOrbit* work;

    work = g_BMagicOrbit;
    CALL_GUEST(D_801EF9C0[work->header.mode])();
}

/* func_801EEF24 */
MATCH void BMagic_DeathUpdateStep(void) {
    SYS_DISPATCH_BYTE_CELL(g_BMagicDeathSparkStepHandlers, g_BMagicOrbit->header.step);
    if (g_BMagicOrbit->header.flags != 0 && g_BMagicOrbit->header.step != 0) {
        Effect_SetOrbitModelMatrix();
        BMagic_DeathDrawSpark();
        PopMatrix();
    }
}
