/* Releases the battle effect target when the timer expires. */
/* func_801EF324 (magic097), func_801EF334 (magic098) */
MATCH static void Effect_ReleaseTarget(void) {
    u8 count;

    SELF(PartyMember)->param.tick += 1;
    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
            Battle_MarkDamaged((SELF(PartyMember)->sub.battler + 3) & BYTE_MASK);
            GFX_PaletteFreeFadeTarget(&g_BattleEnemyBattlers[SELF(PartyMember)->sub.battler]);
            Battle_FadePoisonedBattler((SELF(PartyMember)->sub.battler + 3) & BYTE_MASK);
        } else {
            Battle_MarkDamaged(SELF(PartyMember)->sub.battler);
            GFX_PaletteFreeFadeTarget((EnemyBattler*)&g_Game.members[SELF(PartyMember)->sub.battler]);
            Battle_FadePoisonedBattler(SELF(PartyMember)->sub.battler);
        }
        SELF(PartyMember)->header.step += 1;
    }
}
