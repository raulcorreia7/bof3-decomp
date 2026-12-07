/* boss037: one source file; the bytes show no boundary inside this image. */
#include "boss037_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C1804 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

#include "overlays/boss/shared/Boss_InitEnemy.inc.c"

/* func_800C18AC */
MATCH static void Boss_EnemyScriptMode(s32 mode) {
    g_BossEnemyScriptModeHandlers[(u8)mode]();
}

/* func_800C18E4 */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C18EC */
MATCH static void Boss_DoNothing_800C18EC(void) {
}

/* func_800C18F4 */
MATCH static void Boss_DoNothing_800C18F4(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_InstallBattleHooks.inc.c"

/* func_800C1934 */
MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

/* func_800C193C */
MATCH static void Boss_ChooseBattleEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScenarioState.sub_step = 28;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C1988 */
MATCH static void Boss_EndBattle(void) {
}

/* D_800C19D4 */
Callback g_BossEnemyScriptModeHandlers[3] = {Boss_DoNothing, Boss_DoNothing_800C18EC, Boss_DoNothing_800C18F4};
