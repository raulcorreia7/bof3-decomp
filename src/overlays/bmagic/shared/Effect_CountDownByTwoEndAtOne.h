/* Counts the work counter at byte 0x09 down by 2 and raises the timer at byte 0x0A on odd frames; when the counter reaches 1 the active battler's effect ticker byte drops by one and the effect work record is cleared. */
/* func_801EF738 (magic144), func_801EFA24 (magic092) */
<<<<<<< HEAD:src/overlays/bmagic/shared/Effect_CountDownByTwoFinishAtOne.h
MATCH static void Effect_CountDownByTwoFinishAtOne(void) {
    SELF(PartyMember)->arg.count -= 2;
||||||| afff912381:src/overlays/bmagic/shared/Effect_CountDownByTwoFinishAtOne.h
MATCH static void Effect_CountDownByTwoFinishAtOne(void) {
    SELF(PartyMember)->unk_09 -= 2;
=======
MATCH static void Effect_CountDownByTwoEndAtOne(void) {
    SELF(PartyMember)->unk_09 -= 2;
>>>>>>> public/main:src/overlays/bmagic/shared/Effect_CountDownByTwoEndAtOne.h
    if (g_FrameCount & 1) {
        SELF(PartyMember)->timer += 1;
    }
    if (SELF(PartyMember)->arg.count == 1) {
        BATTLE_ACTIVE_WORK->param.tick -= 1;
        SELF(PartyMember)->header.flags = 0;
        SELF(PartyMember)->header.mode  = 0;
        SELF(PartyMember)->header.step  = 0;
        SELF(PartyMember)->sub.step     = 0;
        SELF(PartyMember)->pick.work    = 0;
    }
}
