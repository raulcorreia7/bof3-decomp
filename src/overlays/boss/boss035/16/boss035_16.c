/* boss035: one source file; the bytes show no boundary inside this image. */
#include "boss035_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static void Boss_EnemyScriptModeEnemy2(s32 mode);
static void Boss_EnemyScriptModeEnemy3(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);
static u8   Boss_RunBattleEventSet2(u32 mode);
static void Boss_ChooseBattleEndingSet2(void);
static void Boss_EndBattleSet2(void);

/* func_800C181C */
MATCH static void Boss_RunMode(void) {
    SYS_DISPATCH_TASK(g_BossModeHandlers, 1, g_Self);
}

/* func_800C1860 */
MATCH static void Boss_InitEnemyAction(void) {
    Boss_StartEnemyScriptAction(D_800C1D04, Boss_EnemyScriptMode, D_800C1D1C);
}

/* func_800C18C4 */
MATCH static void Boss_EnemyScriptMode(s32 mode) {
    g_BossEnemyScriptModeHandlers[(u8)mode]();
}

/* Boss_DoNothing_800C18FC */
/* func_800C18FC */
MATCH static void Boss_DoNothing_800C18FC(void) {
}

/* func_800C1904 */
MATCH static void Boss_DoNothing(void) {
}

MATCH void func_800C190C(void) {
    u16* flags = &g_Battle.flags;

    if ((*flags & BATTLE_STATE_WINDOW_BUSY) != 0 && WINDOW_EFFECT_IDLE()) {
        g_AreaDrawFlags = 0;
        *flags &= ~BATTLE_STATE_WINDOW_BUSY;
    }
}

/* func_800C1950 */
MATCH static void Boss_RunModeEnemy2(void) {
    SYS_DISPATCH_TASK(g_BossModeEnemy2Handlers, 1, g_Self);
}

/* func_800C1994 */
MATCH static void Boss_InitEnemyActionEnemy2(void) {
    Boss_StartEnemyScriptAction(D_800C1D10, Boss_EnemyScriptModeEnemy2, D_800C1D24);
}

/* func_800C19F8 */
MATCH static void Boss_EnemyScriptModeEnemy2(s32 mode) {
    g_BossEnemyScriptEnemy2ModeHandlers[(u8)mode]();
}

MATCH static void func_800C1A30(void) {
    g_Battle.target_selector = 3;
}

/* func_800C1A44 */
MATCH static void Boss_DoNothing_800C1A44(void) {
}

/* func_800C1A4C */
MATCH static void Boss_DoNothing_800C1A4C(void) {
}

/* func_800C1A54 */
MATCH static void Boss_RunModeEnemy3(void) {
    SYS_DISPATCH_TASK(g_BossModeEnemy3Handlers, 1, g_Self);
}

/* func_800C1A98 */
MATCH static void Boss_InitEnemyActionEnemy3(void) {
    Boss_StartEnemyScriptAction(D_800C1D04, Boss_EnemyScriptModeEnemy3, D_800C1D1C);
}

/* func_800C1AFC */
MATCH static void Boss_EnemyScriptModeEnemy3(s32 mode) {
    g_BossEnemyScriptEnemy3Handlers[(u8)mode]();
}

/* func_800C1B34 */
MATCH static void Boss_DoNothing_800C1B34(void) {
}

/* func_800C1B3C */
MATCH static void Boss_DoNothing_800C1B3C(void) {
}

/* func_800C1B44 */
MATCH static void Boss_DoNothing_800C1B44(void) {
}

#include "overlays/boss/shared/Boss_InstallBattleHooks.h"

MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    switch ((u8)mode) {
        case BOSS_EVENT_RESTART_BEGIN:
            if (Battle_SlotIsBlocked(3) != 0) {
                g_Battle.outcome.result |= BATTLE_RESULT_VICTORY;
            }
            break;
        case BOSS_EVENT_ACTION_START:
            break;
        case BOSS_EVENT_TURN_END:
            break;
        case BOSS_EVENT_TICK:
            break;
        case BOSS_EVENT_EFFECTS_LOADED:
            break;
        case BOSS_EVENT_RESTART_END:
            break;
    }
    return 0;
}

MATCH static void Boss_ChooseBattleEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScenarioState.step = 21;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

#include "overlays/boss/shared/Boss_SetEndWindowBody.h"

MATCH static void Boss_EndBattle(void) {
    BOSS_SET_END_WINDOW_BODY();
}

#include "overlays/boss/shared/Boss_InstallBattleHooksSet2.h"

MATCH static u8 Boss_RunBattleEventSet2(u32 mode) {
    return 0;
}

#include "overlays/boss/shared/Boss_ChooseBattleEndingSet2.h"

MATCH static void Boss_EndBattleSet2(void) {
}
