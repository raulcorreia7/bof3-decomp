/* Runs func_800AC934 for battle slots 0, 1 and 2. */
/* Boss_EndBattle (boss023 0x800C1A10, boss030 0x800C1A84) */
/* func_800C1A10 (boss023), func_800C1A84 (boss030) */
MATCH static void Boss_EndBattle(void) {
    Battle_ClearActorEntry(0);
    Battle_ClearActorEntry(1);
    Battle_ClearActorEntry(2);
}
