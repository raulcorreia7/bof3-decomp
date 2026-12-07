/* func_800C1934 */
MATCH static void Boss_EnemyInitStep(void) {
    EnemyBattler* work;

    work                 = g_BattleCurrentEnemy;
    work->script         = BOSS_ENEMY_SCRIPT;
    work->script_handler = Boss_RunPartnerScript;
    work->turn.action_flags.value |= BATTLER_ACTION_OWN_MODE;
    work->sound_ids = BOSS_ENEMY_STEP_DATA;
    ACTOR_SET_MODE(2);
    Script_AnimStepLoop();
}
