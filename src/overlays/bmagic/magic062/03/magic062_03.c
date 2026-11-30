/* magic062: the overlay's own code, ahead of the first recurring or proven edge. */
#include "magic062_03.h"
#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif
#include "menu/clock.h"

#include "overlays/bmagic/shared/Effect_DispatchMode.h"

/* func_801EEC94 */
MATCH void BMagic_CelerityStart(void) {
    PartyMember* actor;
    u16*         dst;
    u16*         src;
    PartyMember* owner;
    PartyMember* spawner;
    u8           i;
    u8           slot;

    actor                           = g_Battle.selected_actor;
    SELF(PartyMember)->facing       = actor->facing;
    SELF(PartyMember)->pos.x.fixed  = actor->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed  = actor->pos.y.fixed;
    SELF(PartyMember)->pos.z.fixed  = actor->pos.z.fixed;
    SELF(PartyMember)->param.unk_0B = 0;
    SELF(PartyMember)->unk_09       = 16;
    SELF(PartyMember)->header.mode += 1;
    slot                               = Battle_AllocEffect(1, 74);
    owner                              = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].arg.unk_09   = 0;
    g_BattleEffects[slot].target.party = owner;
    g_BattleEffects[slot].pos.x.fixed  = SELF(PartyMember)->pos.x.fixed;
    g_BattleEffects[slot].pos.y.fixed  = SELF(PartyMember)->pos.y.fixed;
    g_BattleEffects[slot].pos.z.fixed  = SELF(PartyMember)->pos.z.fixed;
    SELF(PartyMember)->param.unk_0B += 1;
    for (i = 0; i < 4; i++) {
        slot                               = Battle_AllocEffect(1, 74);
        spawner                            = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 1;
        g_BattleEffects[slot].unk_0B       = i * 8;
        g_BattleEffects[slot].unk_04       = i;
        g_BattleEffects[slot].arg.unk_09   = i * 8 + 1;
        g_BattleEffects[slot].target.party = spawner;
        g_BattleEffects[slot].unk_0A       = SELF(PartyMember)->unk_09;
        SELF(PartyMember)->param.unk_0B += 1;
    }
    BMAGIC_POINT_AT_PALETTE_ROW(dst, src, i);
    for (; i < 16; i++) {
        dst[i]      = src[i];
        dst[i + 16] = src[i + 16];
    }
    g_GfxPalettePending = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
}

#include "overlays/bmagic/shared/Effect_ReplacePaletteFade.h"
