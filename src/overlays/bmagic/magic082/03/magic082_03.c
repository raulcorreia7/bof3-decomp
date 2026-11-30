/* magic082: the overlay's own code, ahead of the first recurring or proven edge. */
#include "magic082_03.h"
#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

#include "overlays/bmagic/shared/Effect_DispatchMode.h"

/* func_801EEC94 */
MATCH void BMagic_SteroidsStart(void) {
    u8           i;
    u8           slot;
    PartyMember* actor;
    u16*         dst;
    u16*         src;

    actor                     = g_Battle.selected_actor;
    SELF(PartyMember)->facing = actor->facing;
    WorldPos_Copy(&SELF(PartyMember)->pos, &actor->pos);
    SELF(PartyMember)->unk_04       = BMagic_SteroidsPickVariant();
    SELF(PartyMember)->param.unk_0B = 0;
    SELF(PartyMember)->unk_09       = 16;
    SELF(PartyMember)->header.mode += 1;
    slot = Battle_AllocEffect(1, 5);
    {
        PartyMember* work;

        work                               = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 0;
        g_BattleEffects[slot].target.party = work;
        g_BattleEffects[slot].unk_04       = SELF(PartyMember)->unk_04;
        g_BattleEffects[slot].arg.unk_09   = 0;
    }
    {
        PartyMember* work;

        work                        = SELF(PartyMember);
        g_BattleEffects[slot].pos.x = work->pos.x;
        g_BattleEffects[slot].pos.y = work->pos.y;
        g_BattleEffects[slot].pos.z = work->pos.z;
        work->param.unk_0B += 1;
    }
    for (i = 0; i < 4; i++) {
        PartyMember* work;

        slot                               = Battle_AllocEffect(1, 5);
        work                               = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 1;
        g_BattleEffects[slot].target.party = work;
        g_BattleEffects[slot].unk_04       = SELF(PartyMember)->unk_04;
        g_BattleEffects[slot].unk_0B       = i * 8;
        g_BattleEffects[slot].arg.unk_09   = i * 8 + 1;
        g_BattleEffects[slot].unk_0A       = SELF(PartyMember)->unk_09;
        SELF(PartyMember)->param.unk_0B += 1;
    }
    BMAGIC_POINT_AT_PALETTE_ROW(dst, src, i);
    for (; i < 16; i++) {
        dst[i]      = src[i];
        dst[i + 16] = src[i + 16];
    }
    g_GfxPalettePending = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

#include "overlays/bmagic/shared/Effect_ReplacePaletteFade.h"
