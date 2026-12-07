/* Raises BATTLE_STATE_WINDOW_BUSY and sets UI mode 4 for a boss battle end hook. Kept as a statement macro: the inline form does not match. */
/* Boss_EndBattleSet2, Boss_EndBattle */
#define BOSS_SET_END_WINDOW_BODY()                \
    u16* flags;                                   \
    BATTLE_RAISE_STATE(BATTLE_STATE_WINDOW_BUSY); \
    UI_ModeSet(4)
