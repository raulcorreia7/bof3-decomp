/* boss017: one source file; the bytes show no boundary inside this image. */
#include "boss017_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C1804 */
MATCH static void Boss_RunMode(void) {
    SYS_DISPATCH_TASK(g_BossModeHandlers, 1, g_Self);
}

MATCH static void func_800C1848(void) {
    EnemyBattler* work;

    work = g_BattleCurrentEnemy;
    /* FAKE: retail reads D_800C1A70 as u8[]. */
    EnemyBattler_SetScript(work, ((u8*)&D_800C1A70), Boss_EnemyScriptMode, D_800C1A94);
    ACTOR_SET_MODE(2);
    Script_AnimStepLoop();
}

/* func_800C18A0 */
MATCH static void Boss_RunStep(void) {
    SYS_DISPATCH_TASK(g_BossStepHandlers, 2, g_Self);
}

MATCH static void Boss_EndDefeat(void) {
    BOSS_END_DEFEAT();
}

/* func_800C1964 */
MATCH static void Boss_EnemyScriptMode(s32 mode) {
    g_BossEnemyScriptModeHandlers[(u8)mode]();
}

/* func_800C199C */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C19A4 */
MATCH static void Boss_DoNothing_800C19A4(void) {
}

/* func_800C19AC */
MATCH static void Boss_DoNothing_800C19AC(void) {
}

/* func_800C19B4 */
MATCH static void Boss_DoNothing_800C19B4(void) {
}

/* func_800C19BC */
MATCH static void Boss_DoNothing_800C19BC(void) {
}

#include "overlays/boss/shared/Boss_InstallBattleHooks.h"

MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

MATCH static void Boss_ChooseBattleEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScriptVars[0] = 0x14;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

MATCH static void Boss_EndBattle(void) {
    Battle_ShowActorEntry(0);
}

Callback g_BossEnemyScriptModeHandlers[3] = {Boss_DoNothing, Boss_DoNothing_800C19A4, Boss_DoNothing_800C19AC};
