/* Copies the coordinates and height span of the g_BattleEffectBattler into the effect work, clears the flag bit 0x40 of the work flags, clears the effect timer (work byte 0x09) and advances the effect step (work byte 0x02). */
/* func_801F0034 (magic144), func_801F0320 (magic092) */
MATCH void Effect_AppearAtTarget(void) {
    PartyMember* work;
    PartyMember* actor;
    s32          z;

    SELF(PartyMember)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    work              = SELF(PartyMember);
    actor             = g_BattleEffectBattler;
    work->pos.x.fixed = actor->pos.x.fixed;
    work->pos.y.fixed = actor->pos.y.fixed;
    z                 = actor->pos.z.fixed;
    work->arg.count   = 0;
    work->pos.z.fixed = z;
    SELF(PartyMember)->header.step += 1;
}
