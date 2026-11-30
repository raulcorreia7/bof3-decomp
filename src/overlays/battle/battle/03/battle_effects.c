/* The effect slots and the battler, magic and boss effect runners. */
#include "battle_03.h"

/* Dispatches each active queued slot through its selected handler.
 */
/* func_801E5824 */
MATCH void Battle_UpdateEffects(void) {
    BattleEffectModeRoutines handlers;
    Callback*                funcs;
    BattleEffect*            effect;
    PartyMember*             target;
    s32                      i;

    handlers = g_BattleEffectModeRoutines;
    i        = 0;
    funcs    = handlers.modes;
    effect   = g_BattleEffects;
    do {
        if (g_BattleEffects[i].header.flags != 0u) {
            target     = g_BattleEffects[i].target.party;
            D_801EC2E0 = effect;
            SELF_SET(effect);
            g_BattleEffectBattler = target;
            funcs[effect->unk_06]();
        }
        effect++;
        i += 1;
    } while (i < BATTLE_EFFECT_COUNT);
}

/* Queued-slot entries (stride 0x78). */

/* func_801E590C */
MATCH u32 Battle_AllocEffect(u32 mode, u32 effect_type) {
    u8 index;

    for (index = 0u; index < BATTLE_EFFECT_COUNT; index++) {
        if ((g_BattleEffects[index].header.flags & 0x1u) == 0u) {
            g_BattleEffects[index].header.flags |= 1u;
            g_BattleEffects[index].unk_06      = mode;
            g_BattleEffects[index].effect_type = effect_type;
            return index;
        }
    }
    return 0xFFu;
}

/* func_801E5988 */
MATCH void Effect_Reset(void) {
    ((u8*)(D_801EC2E0))[0x00] = 0u;
    ((u8*)(D_801EC2E0))[0x05] = 0u;
    ((u8*)(D_801EC2E0))[0x06] = 0u;
    ((u8*)(D_801EC2E0))[0x01] = 0u;
    ((u8*)(D_801EC2E0))[0x02] = 0u;
    ((u8*)(D_801EC2E0))[0x03] = 0u;
    ((u8*)(D_801EC2E0))[0x04] = 0u;
    ((u8*)(D_801EC2E0))[0x48] = 0u;
    ((u8*)(D_801EC2E0))[0x5D] = 0u;
    ((u8*)(D_801EC2E0))[0x5E] = 0u;
    ((u8*)D_801EC2E0)[0x5F]   = 0u;
}

/* Queued-slot entries (stride 0x78) whose key-state bytes are cleared. */

/* func_801E5A38 */
MATCH void Battle_ClearEffectSlots(void) {
    u8 index;

    index = 0u;
    do {
        u32 n;

        n = index;
        index += 1u;
        g_BattleEffects[n].header.flags = 0u;
        g_BattleEffects[n].effect_type  = 0u;
        g_BattleEffects[n].unk_06       = 0u;
        g_BattleEffects[n].header.mode  = 0u;
        g_BattleEffects[n].header.step  = 0u;
        g_BattleEffects[n].unk_03       = 0u;
        g_BattleEffects[n].unk_04       = 0u;
        g_BattleEffects[n].unk_48       = 0u;
        g_BattleEffects[n].unk_5D       = 0u;
        g_BattleEffects[n].unk_5E       = 0u;
        g_BattleEffects[n].unk_5F       = 0u;
    } while (index < BATTLE_EFFECT_COUNT);
}

/* func_801E5AEC */
MATCH void Battle_DoNothing_801E5AEC(void) {
}

/* func_801E5AF4 */
MATCH void Battle_RunBattlerEffect(void) {
    BattleBattlerEffectStepRoutines table = g_BattleBattlerEffectStepRoutines;

    table.steps[D_801EC2E0->effect_type]();
}

/* func_801E5B8C */
MATCH void Battle_RunMagicEffect(void) {
    BattleMagicEffectStepRoutines table;

    table = g_BattleMagicEffectStepRoutines;
    table.steps[D_801EC2E0->effect_type]();
}

/* func_801E5C1C */
MATCH void Battle_RunBossEffect(void) {
    BattleBossEffectStepRoutines handlers;

    handlers = g_BattleBossEffectStepRoutines;
    handlers.steps[D_801EC2E0->effect_type]();
}
