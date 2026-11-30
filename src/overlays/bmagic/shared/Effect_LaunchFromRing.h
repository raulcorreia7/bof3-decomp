/* Counts the effect down; at zero it places the effect on a ring of 22 units around its battler, at the angle in the work byte 0x0B, and launches it upward (rise 0x40, gravity -4, a 12-frame timer). */
/* Effect_LaunchFromRing (magic062, magic082, magic083) */
MATCH static void Effect_LaunchFromRing(void) {
    s16*         angle_cell;
    PartyMember* member;
    PartyMember* battler;
    u8           angle;
    s32          dy;

    if (--SELF(PartyMember)->arg.count == 0) {
        angle_cell                     = &D_1F800004;
        angle                          = SELF(PartyMember)->param.tick & 0x1F;
        *angle_cell                    = angle << 7;
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + ((rsin(angle << 7) * 0xB0) >> 3);
        dy                             = (rcos(*angle_cell) * 0xB0) >> 3;
        battler                        = g_BattleEffectBattler;
        member                           = SELF(PartyMember);
        member->pos.y.fixed              = battler->pos.y.fixed + dy;
        member->pos.z.fixed              = battler->pos.z.fixed;
        member->work[2]                  = 0x40;
        member->work[5]                  = -4;
        member->arg.count                = 0;
        SELF(PartyMember)->timer       = 0xC;
        SELF(PartyMember)->work[0]     = 1;
        SELF(PartyMember)->work[1]     = 0;
        SELF(PartyMember)->header.step += 1;
    }
}
