/* Task mode 3: once fewer than EFFECT_SPARKLE_FEW_LEFT sparkles are alive, reloads the timer with 8 and advances header.mode. */
/* func_801EF158 (magic162, magic168), func_801EF15C (magic070, magic071, magic072) */
MATCH static void Effect_SparkleWait(void) {
    BMagic_AdvanceEffectStep(EFFECT_SPARKLE_FEW_LEFT);
}

/* Darkens the palette fade row indexed by the effect timer (work byte 0x0A) by one on each colour channel. */
/* func_801EF1A0 (magic162, magic168), func_801EF1A4 (magic070, magic071, magic072) */
MATCH static void Effect_FadePaletteOut(void) {
    g_PaletteFades[SELF(PartyMember)->timer].offset.r--;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g--;
    g_PaletteFades[SELF(PartyMember)->timer].offset.b--;
    if (--SELF(PartyMember)->arg.count == 0) {
        GFX_PaletteFreeFadeTarget(g_Battle.selected_actor);
        Battle_FadePoisonedBattler(g_Battle.target_selector);
        SELF(PartyMember)->header.mode++;
    }
}
