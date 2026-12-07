/* Fades the palette of the poisoned battler and advances the step when the counter ends; verify every image after a change. */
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
        func_80196718(battler);
        Battle_FadePoisonedBattler(SELF(PartyMember)->pick.vars);
        SELF(PartyMember)->header.step++;
    }
}

/* Finishes the effect on its targets. */
MATCH void Effect_EndRecovery(void) {
    if (SELF(PartyMember)->param.timer == 0) {
        g_BattleEffectBattler->param.timer -= 1;
        Battle_MarkDamaged(SELF(PartyMember)->pick.vars);
        Effect_Reset();
    }
}
