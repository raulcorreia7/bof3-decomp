/* magic082: the overlay's own code, ahead of the first recurring or proven edge. */
#include "magic082_03.h"

#include "overlays/bmagic/shared/Effect_DispatchMode.inc.c"

/* func_801EEC94 */
MATCH static void BMagic_SteroidsStart(void) {
    u8           i;
    u8           slot;
    PartyMember* actor;
    u16*         dest;
    u16*         src;

    actor                     = g_Battle.selected_actor;
    SELF(PartyMember)->facing = actor->facing;
    WorldPos_Copy(&SELF(PartyMember)->pos, &actor->pos);
    SELF(PartyMember)->pick.variant = BMagic_StatBuffSelectAbility();
    SELF(PartyMember)->param.timer  = 0;
    SELF(PartyMember)->arg.count    = 16;
    SELF(PartyMember)->header.mode += 1;
    slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 5);
    {
        PartyMember* work;

        work                               = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 0;
        g_BattleEffects[slot].target.party = work;
        g_BattleEffects[slot].pick.variant = SELF(PartyMember)->pick.variant;
        g_BattleEffects[slot].arg.count    = 0;
    }
    {
        PartyMember* work;

        work                        = SELF(PartyMember);
        g_BattleEffects[slot].pos.x = work->pos.x;
        g_BattleEffects[slot].pos.y = work->pos.y;
        g_BattleEffects[slot].pos.z = work->pos.z;
        work->param.timer += 1;
    }
    for (i = 0; i < 4; i++) {
        PartyMember* work;

        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 5);
        work                               = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 1;
        g_BattleEffects[slot].target.party = work;
        g_BattleEffects[slot].pick.variant = SELF(PartyMember)->pick.variant;
        g_BattleEffects[slot].param.timer  = i * 8;
        g_BattleEffects[slot].arg.count    = i * 8 + 1;
        g_BattleEffects[slot].timer        = SELF(PartyMember)->arg.count;
        SELF(PartyMember)->param.timer += 1;
    }
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    for (; i < 16; i++) {
        dest[i]      = src[i];
        dest[i + 16] = src[i + 16];
    }
    g_GfxPalettePending = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

#include "overlays/bmagic/shared/Effect_ReplacePaletteFade.inc.c"
