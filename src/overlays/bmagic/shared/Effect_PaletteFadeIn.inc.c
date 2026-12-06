/* When the effect timer reaches zero, frees the palette fade of the battler that slot byte 0x04 names (party slots first, then enemy slots), allocates a new one, stores its index in the timer, restarts the effect timer at 8 and advances the effect step. */
/* func_801EF2DC (magic073), func_801EF2C8 (magic074) */
MATCH void Effect_ReplaceSlotPaletteFade(void) {
    void* battler;
    u8    slot;
    u8    count;

    slot = SELF(PartyMember)->pick.vars;
    if (slot < BATTLE_PARTY_CHARACTERS_COUNT) {
        battler = &g_Game.members[slot];
    } else {
        battler = &g_BattleEnemyBattlers[slot - BATTLE_PARTY_CHARACTERS_COUNT];
    }

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        GFX_PaletteFreeFadeTarget(battler);
        SELF(PartyMember)->timer     = GFX_PaletteAllocFade(battler, 0, 0, 0, 1);
        SELF(PartyMember)->arg.count = 8;
        SELF(PartyMember)->header.step += 1;
    }
}

/* Brightens the palette fade row indexed by the effect timer (work byte 0x0A) by one on each colour channel; when the effect ticker (work byte 0x09) reaches zero it advances the effect step. */
/* func_801EF3D4 (magic073), func_801EF3C0 (magic074) */
MATCH void Effect_FadePaletteIn(void) {
    g_PaletteFades[SELF(PartyMember)->timer].offset.r++;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g++;
    g_PaletteFades[SELF(PartyMember)->timer].offset.b++;
    if (--SELF(PartyMember)->arg.count == 0) {
        SELF(PartyMember)->header.step++;
    }
}
