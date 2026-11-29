#include "battle_03.h"

/* func_801E6FB0 */
MATCH void Battle_RunAilmentActor(void) {
    u8 slot;
    /* FAKE: enemy slot pinned to v0 so the product takes v1; pure-C best 95.10%, a 20-minute search found nothing. */
    FAKE_REG(s32, enemy_slot, "v0");
    u16 flags;
    u8  id;

    if ((g_Battle.flags & BATTLE_STATE_EFFECT_LOADING) &&
        ((g_BattleEffectBattler->slot == g_Battle.active_battler) ||
         ((LOBU(g_Battle.action_type) == BATTLE_ACTION_ABILITY) && ((LOHU(g_Battle.action_id) == ABILITY_ACCESSION) || (LOHU(g_Battle.action_id) == ABILITY_TEMPTATION))))) {
        SELF(PartyMember)->header.mode += 1;
        return;
    }
    if (SELF(PartyMember)->timer == 0) {
        id = Battle_NextAilment();
        if (id == GAME_NONE) {
            Effect_Reset();
            return;
        }
        SELF(PartyMember)->unk_27 = 0xFF;
        SELF(PartyMember)->timer  = 60;
        if (SELF(PartyMember)->param.unk_0B != id) {
            Script_Select(s_BattleBattlerStepIds[id]);
            SELF(PartyMember)->param.unk_0B = id;
        }
    } else {
        SELF(PartyMember)->timer -= 1;
    }
    slot = g_BattleEffectBattler->slot;
    if (BATTLER_IS_PLAYER(slot)) {
        flags = g_Game.members[slot].chr.status;
    } else {
        enemy_slot = slot - 3;
        flags      = g_BattleEnemyBattlers[enemy_slot].status;
    }
    if ((flags & (STATUS_BLIND | STATUS_SILENCED | STATUS_SLEEPING)) == 0) {
        SELF(PartyMember)->header.mode = 0;
    }
    func_801E8DD8();
    Script_AnimStepLoop();
    Area_AddActor();
    if ((Battle_SlotIsBlocked(g_BattleEffectBattler->slot) & BYTE_MASK) && !ACTOR_IN_USE(*g_BattleEffectBattler)) {
        SELF(PartyMember)->header.mode = 0;
    }
}
