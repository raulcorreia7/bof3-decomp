MATCH static void Effect_BrightenPalette(void) {
    g_PaletteFades[SELF(PartyMember)->timer].offset.r++;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g++;
    g_PaletteFades[SELF(PartyMember)->timer].offset.b++;
    if (--SELF(PartyMember)->arg.count == 0) {
        SELF(PartyMember)->header.mode++;
    }
}
