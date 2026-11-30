/* Darkens the palette fade row indexed by the effect timer (work byte 0x0A) by one on each colour channel. */
/* func_801EF1A0 (magic162), func_801EF1A0 (magic168) */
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
