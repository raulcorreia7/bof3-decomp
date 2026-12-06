/* Task mode 2: lowers the disc radius step while fewer than 4 rings are live and the shade level while fewer than 3; once the shade level and the live ring count (byte 0x0B) are zero marks the battlers damaged and resets the effect. */
/* func_801EEEA8 (magic055), func_801EEEA8 (magic091) */
MATCH static void BMagic_RingEnd(void) {
    if (SELF(PartyMember)->param.timer < 4u) {
        if (SELF(PartyMember)->arg.count != 0) {
            SELF(PartyMember)->arg.count--;
        }
    }
    if (SELF(PartyMember)->param.timer < 3u) {
        if (SELF(PartyMember)->timer != 0) {
            SELF(PartyMember)->timer--;
        }
    }
    if ((PARTY_MEMBER_WORD_08(SELF(PartyMember)) & 0xFFFF0000u) == 0) {
        Battle_MarkDamaged(g_Battle.target_selector);
        g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
        Effect_Reset();
    }
}
