/* magic167: the overlay's own code, ahead of the first recurring or proven edge. */
#include "magic167_03.h"
#if BOF3_USE_ASM
__asm__(".include \"include/match/macro.inc\"\n");
#endif

#include "overlays/bmagic/shared/Effect_DispatchMode.h"

/* Copies the selected battler's pose into the effect. */
/* func_801EEC94 */
MATCH void BMagic_LastResortStart(void) {
    PartyMember* battler;
    PartyMember* target;
    u32          first_slot;
    u8           i;
    u8           slot;

    battler                         = g_BattleSelectedActor;
    SELF(PartyMember)->facing       = battler->facing;
    SELF(PartyMember)->pos.x        = battler->pos.x;
    SELF(PartyMember)->pos.y        = battler->pos.y;
    SELF(PartyMember)->pos.z        = battler->pos.z;
    SELF(PartyMember)->param.unk_0B = 0;
    SELF(PartyMember)->unk_09       = 16;
    SELF(PartyMember)->header.mode += 1;
    first_slot                                   = Battle_AllocEffect(1, 0x47) & BYTE_MASK;
    g_BattleEffects[first_slot].target.party     = SELF(PartyMember);
    g_BattleEffects[first_slot].header.mode      = 0;
    g_BattleEffects[first_slot].arg.unk_09       = 0;
    g_BattleEffects[first_slot].pos.x            = SELF(PartyMember)->pos.x;
    g_BattleEffects[first_slot].pos.y            = SELF(PartyMember)->pos.y;
    COORD_INT(g_BattleEffects[first_slot].pos.z) = COORD_INT(SELF(PartyMember)->pos.z);
    SELF(PartyMember)->param.unk_0B += 1;
    i = 0;
    do {
        slot                               = Battle_AllocEffect(1, 0x47);
        target                             = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 1;
        g_BattleEffects[slot].unk_0B       = (i & 0x3) * 8;
        g_BattleEffects[slot].arg.unk_09   = ((i >> 2) * 40) + 17;
        g_BattleEffects[slot].target.party = target;
        g_BattleEffects[slot].pos.x        = SELF(PartyMember)->pos.x;
        g_BattleEffects[slot].pos.y        = SELF(PartyMember)->pos.y;
        g_BattleEffects[slot].pos.z        = SELF(PartyMember)->pos.z;
        SELF(PartyMember)->param.unk_0B += 1;
        i++;
    } while (i < 8);
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* func_801EEE88 */

#include "overlays/bmagic/shared/Effect_PreparePalette.h"
