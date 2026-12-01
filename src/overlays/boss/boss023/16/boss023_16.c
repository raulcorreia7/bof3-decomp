/* boss023: one source file; the bytes show no boundary inside this image. */
#include "boss023_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

MATCH void func_800C1804(void) {
    SYS_DISPATCH_TASK((Callback*)&D_800C1A70, 1, g_Self);
}

MATCH static void func_800C1848(void) {
    if (SELF(Actor)->work[2] == 3) {
        g_BattleCurrentEnemy->script = D_800C1A4C;
    } else {
        g_BattleCurrentEnemy->script = D_800C1A40;
    }
    if (SELF(Actor)->work[2] == 3) {
        g_BattleCurrentEnemy->sound_ids = D_800C1A58;
    } else if (SELF(Actor)->work[2] == 4) {
        g_BattleCurrentEnemy->sound_ids = D_800C1A60;
    } else {
        g_BattleCurrentEnemy->sound_ids = D_800C1A68;
    }
    g_BattleCurrentEnemy->script_handler = Boss_EnemyScriptMode;
    SELF(Actor)->header.mode             = 2;
    Script_AnimStepLoop();
}

/* func_800C1934 */
MATCH static void Boss_EnemyScriptMode(s32 mode) {
    g_BossEnemyScriptModeHandlers[(u8)mode]();
}

/* func_800C196C */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C1974 */
MATCH static void Boss_DoNothing_800C1974(void) {
}

/* func_800C197C */
MATCH static void Boss_DoNothing_800C197C(void) {
}

#include "overlays/boss/shared/Boss_InstallBattleHooks.h"

MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

#include "overlays/boss/shared/Boss_ChooseBattleEndingSet3.h"
#include "overlays/boss/shared/Boss_EndBattleSet2.h"

Callback g_BossEnemyScriptModeHandlers[3] = {Boss_DoNothing, Boss_DoNothing_800C1974, Boss_DoNothing_800C197C};
