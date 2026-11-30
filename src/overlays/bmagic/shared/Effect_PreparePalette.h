enum {
    BMAGIC_PALETTE_BRIGHTEN_FRAMES = 8
};

/* Prepares the selected battler palette. */
MATCH static void Effect_PreparePalette(void) {
    PartyMember** selected;

    if (--SELF(PartyMember)->arg.count == 0) {
        selected = &g_Battle.selected_actor;
        GFX_PaletteFreeFadeTarget(*selected);
        SELF(PartyMember)->timer     = GFX_PaletteAllocFade(*selected, 0, 0, 0, 1);
        SELF(PartyMember)->arg.count = BMAGIC_PALETTE_BRIGHTEN_FRAMES;
        SELF(PartyMember)->header.mode++;
    }
}
