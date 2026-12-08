/* Copies the 0x74 bytes of the active battler's work record into a queued effect slot: a party row below BATTLE_PARTY_CHARACTERS_COUNT, else an enemy row. */
/* func_801EFD4C (magic003), func_801EFAD4 (magic008) */

static inline void Effect_CopyActiveBattlerToSlot(u32 slot) {
    Cpy116* dest;
    Cpy116* src;
    u32              offset;
    u8               battler;

    battler = g_Battle.active_battler;
    if (battler < BATTLE_PARTY_CHARACTERS_COUNT) {
        src   = (Cpy116*)&g_Game.members[battler];
        dest  = (Cpy116*)&g_BattleEffects[slot & BYTE_MASK];
        *dest = *src;
    } else {
        offset = (battler - BATTLE_PARTY_CHARACTERS_COUNT) * BATTLE_ENEMY_STRIDE;
        dest   = (Cpy116*)&g_BattleEffects[slot & BYTE_MASK];
        *dest  = *(Cpy116*)((u8*)g_BattleEnemyBattlers + offset);
    }
}
