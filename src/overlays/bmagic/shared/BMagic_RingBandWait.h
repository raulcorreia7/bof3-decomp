/* Ring band mode 0: counts the start delay (byte 0x09) down; at zero copies the position of the task, sets the radius step to BMAGIC_RING_BAND_RADIUS, clears the wave height and phase and advances header.mode. */
/* func_801EEFFC (magic055), func_801EEFFC (magic091) */
MATCH static void BMagic_RingBandWait(void) {
    u8           delay;
    PartyMember* src;
    PartyMember* work;

    delay                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = delay;
    if (delay == 0) {
        src                            = BATTLE_ACTIVE_WORK;
        work                           = SELF(PartyMember);
        work->pos.x                    = src->pos.x;
        work->pos.y                    = src->pos.y;
        work->pos.z                    = src->pos.z;
        work->arg.count                = BMAGIC_RING_BAND_RADIUS;
        SELF(PartyMember)->timer       = 0;
        SELF(PartyMember)->param.timer = 0;
        SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode + 1;
    }
}
