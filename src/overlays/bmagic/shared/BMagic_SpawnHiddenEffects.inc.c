/* Clears the effect slot table, copies the selected battler's pose into the effect and spawns the image's hidden child effects. */
/* BMagic_SpawnHiddenEffects (magic158), BMagic_SpawnHiddenEffects (magic166) */
/* func_801EED04 */
MATCH static void BMagic_SpawnHiddenEffects(void) {
    PartyMember* battler;
    PartyMember* work;
    u8           i;
    u8           none;
    u8           slot;

    for (i = 0; i < BMAGIC_EFFECT_COUNT; i++) {
        BMAGIC_EFFECT_SLOTS[i].header.flags = 0;
        BMAGIC_EFFECT_SLOTS[i].header.mode  = 0;
        BMAGIC_EFFECT_SLOTS[i].header.step  = 0;
    }
    battler                   = g_BattleSelectedActor;
    SELF(PartyMember)->facing = battler->facing;
    /* kept: the facing store makes retail reread the work cell; one local for the whole copy merges the two loads. */
    work                      = SELF(PartyMember);
    work->pos.x               = battler->pos.x;
    work->pos.y               = battler->pos.y;
    work->pos.z               = battler->pos.z;
    work->param.timer         = 0;
    SELF(PartyMember)->header.mode++;
    /* kept: the GAME_NONE local holds 0xFF in a callee-saved register across the spawn loop; the literal is reloaded each pass. */
    for (i = 0, none = GAME_NONE; i < BMAGIC_EFFECT_SPAWN_COUNT; i++) {
        slot = BMagic_AllocEffect();
        if (slot != none) {
            BMAGIC_EFFECT_SLOTS[slot].target.party = SELF(PartyMember);
            BMAGIC_EFFECT_SLOTS[slot].param.timer  = i;
            BMAGIC_EFFECT_SLOTS[slot].header.flags |= BMAGIC_EFFECT_IN_USE | ACTOR_FLAG_HIDDEN;
            BMAGIC_EFFECT_SLOTS[slot].arg.count = RANDOM_MASK(0x1F) + 1;
            SELF(PartyMember)->param.timer++;
        }
    }
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}
