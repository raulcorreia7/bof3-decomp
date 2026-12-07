/* Chooses the battle ending: on a victory result sets the scenario continuation and runs the victory path, else runs the defeat path. */
/* func_800C1AD4 (boss014), func_800C1AF0 (boss024), func_800C1CB0 (boss035), func_800C1E4C (boss036) */
MATCH static void Boss_ChooseBattleEndingSet2(void) {
    if (g_Battle.outcome.result & BATTLE_RESULT_VICTORY) {
        g_ScenarioState.sub_step = 5;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}
