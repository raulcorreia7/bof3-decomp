/* Sets the three screen shake offsets from the effect ticker and counts the effect down. */
/* func_800A8EB8 (battle), func_800C26A4 (boss033) */
MATCH void Effect_ShakeScreen(void) {
    {
        PartyMember* work;

        work                   = SELF(PartyMember);
        work->tint.bytes.rgb.r = -(work->param.timer * 16);
        work                   = SELF(PartyMember);
        work->tint.bytes.rgb.b = -(work->param.timer * 16);
        work                   = SELF(PartyMember);
        work->tint.bytes.rgb.g = -(work->param.timer * 16);
    }
    Script_AnimStepOnce();
    {
        PartyMember* work;
        u8           old;

        work            = SELF(PartyMember);
        old             = work->arg.count;
        work->arg.count = old + 255;
        if (old == 0) {
            Effect_Reset();
        }
    }
}
