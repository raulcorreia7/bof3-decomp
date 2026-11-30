/* Sets the three screen shake offsets from the effect ticker and counts the effect down. */
/* func_800A8EB8 (battle), func_800C26A4 (boss033) */
MATCH void Effect_ShakeScreen(void) {
    {
        PartyMember* self;

        self         = SELF(PartyMember);
        self->unk_5D = -(self->param.tick * 16);
        self         = SELF(PartyMember);
        self->unk_5F = -(self->param.tick * 16);
        self         = SELF(PartyMember);
        self->unk_5E = -(self->param.tick * 16);
    }
    Script_AnimStepOnce();
    {
        PartyMember* self;
        u8           old;

        self            = SELF(PartyMember);
        old             = self->arg.count;
        self->arg.count = old + 255;
        if (old == 0) {
            Effect_Reset();
        }
    }
}
