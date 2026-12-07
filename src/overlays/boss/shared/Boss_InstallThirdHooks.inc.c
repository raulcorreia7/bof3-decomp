/* Publishes the area entry points Boss_ChooseBattleEndingSet3. */
/* func_800C1F08 (boss002), func_800C2184 (boss008), func_800C234C (boss004), func_800C26DC (boss018) */
MATCH static void Boss_InstallThirdHooks(void) {
    g_Battle.choose_ending_hook = Boss_ChooseThirdEnding;
    g_Battle.end_hook           = Boss_EndThirdBattle;
    g_Battle.boss_event_hook    = Boss_RunThirdEvent;
}
