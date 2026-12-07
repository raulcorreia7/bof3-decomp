/* func_801EEEE0 (magic086), func_801EEF38 (magic167), func_801EEF68 (magic062), func_801EEFB4 (magic082), func_801EEFDC (magic099), func_801EF00C (magic076), func_801EF048 (magic162, magic168), func_801EF04C (magic070, magic071, magic072) */
MATCH void Effect_BrightenPalette(void) {
    g_PaletteFades[SELF(PartyMember)->timer].offset.r++;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g++;
    g_PaletteFades[SELF(PartyMember)->timer].offset.b++;
    if (--SELF(PartyMember)->arg.count == 0) {
        SELF(PartyMember)->header.mode++;
    }
}
