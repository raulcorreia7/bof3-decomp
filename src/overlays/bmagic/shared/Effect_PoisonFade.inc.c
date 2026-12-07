/* Fades the palette of the poisoned battler and advances the step when the counter ends; verify every image after a change. */
/* func_801EF518 (magic074), func_801EF52C (magic073) */
MATCH void Effect_FadePoisonedBattlerPalette(void) {
    u8           unk04;
    PartyMember* battler;

    unk04 = SELF(PartyMember)->pick.vars;
    if (unk04 < 3) {
        battler = &g_Game.members[unk04];
    } else {
        battler = (PartyMember*)((EnemyBattler*)g_BattleEnemies + unk04);
    }
    g_PaletteFades[SELF(PartyMember)->timer].offset.r--;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g--;
    g_PaletteFades[SELF(PartyMember)->timer].offset.b--;
    if (--SELF(PartyMember)->arg.count == 0) {
        GFX_PaletteFreeFadeTarget(battler);
        Battle_FadePoisonedBattler(SELF(PartyMember)->pick.vars);
        SELF(PartyMember)->header.step++;
    }
}

/* Finishes the effect on its targets. */
/* func_801EF6A4 (magic074), func_801EF6B8 (magic073) */
MATCH void Effect_EndRecovery(void) {
    if (SELF(PartyMember)->param.timer == 0) {
        g_BattleEffectBattler->param.timer -= 1;
        Battle_MarkDamaged(SELF(PartyMember)->pick.vars);
        Effect_Reset();
    }
}
