/* Copies the 0x74 bytes of the active battler's work record into a queued effect slot: a party row below BATTLE_PARTY_CHARACTERS_COUNT, else an enemy row. */
/* func_801EFD4C (magic003), func_801EFAD4 (magic008) */

static inline void Effect_CopyActiveBattlerToSlot(u32 slot) {
    BattleWorkImage* dest;
    BattleWorkImage* src;
    u32              offset;
    u8               battler;

    battler = g_Battle.active_battler;
    if (battler < BATTLE_PARTY_CHARACTERS_COUNT) {
        src  = (BattleWorkImage*)&g_Game.members[battler];
        dest  = (BattleWorkImage*)&g_BattleEffects[slot & BYTE_MASK];
        *dest = *src;
    } else {
        offset = (battler - BATTLE_PARTY_CHARACTERS_COUNT) * BATTLE_ENEMY_STRIDE;
        dest    = (BattleWorkImage*)&g_BattleEffects[slot & BYTE_MASK];
        *dest   = *(BattleWorkImage*)((u8*)g_BattleEnemyBattlers + offset);
    }
}
