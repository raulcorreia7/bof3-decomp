/* boss030: one source file; the bytes show no boundary inside this image. */
#include "boss030_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static void Boss_EnemyScriptMode2(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C1804 */
MATCH static void Boss_RunMode(void) {
    SYS_DISPATCH_TASK(g_BossModeHandlers, 1, g_Self);
}

/* func_800C1848 */
MATCH static void Boss_InitEnemyScript(void) {
    Boss_StartEnemyScript(D_800C1AB4, Boss_EnemyScriptMode, D_800C1ACC);
}

/* func_800C18A0 */
MATCH static void Boss_EnemyScriptMode(s32 mode) {
    g_BossEnemyScriptModeHandlers[(u8)mode]();
}

/* func_800C18D8 */
MATCH void Boss_DoNothing(void) {
}

/* func_800C18E0 */
MATCH void Boss_DoNothing_800C18E0(void) {
}

/* func_800C18E8 */
MATCH void Boss_DoNothing_800C18E8(void) {
}

/* func_800C18F0 */
MATCH void func_800C18F0(void) {
    SYS_DISPATCH_TASK(D_800C1B18, 1, g_Self);
}

MATCH static void func_800C1934(void) {
    Boss_StartEnemyScript(D_800C1AC0, Boss_EnemyScriptMode2, D_800C1AD4);
}

/* func_800C198C */
MATCH static void Boss_EnemyScriptMode2(s32 mode) {
    D_800C1B48[(u8)mode]();
}

/* Boss_DoNothing_800C19C4 */
/* func_800C19C4 */
MATCH void Boss_DoNothing_800C19C4(void) {
}

/* func_800C19CC */
MATCH void Boss_DoNothing_800C19CC(void) {
}

/* func_800C19D4 */
MATCH void Boss_DoNothing_800C19D4(void) {
}

#include "overlays/boss/shared/Boss_InstallBattleHooks.h"

MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

MATCH static void Boss_ChooseBattleEnding(void) {
    u8* visit_count;

    if BATTLE_IS_VICTORY () {
        visit_count = &g_ScriptVars[0];
        (*visit_count)++;
        g_ScenarioState.step = 0xC;
        Battle_EndVictory();
        g_SndBGMId = 0x5A;
    } else {
        Battle_EndDefeat();
    }
}

#include "overlays/boss/shared/Boss_EndBattleSet2.h"

u8 g_BossEnemyScript[12] = {0x05, 0x85, 0x03, 0x83, 0x04, 0x84, 0x02, 0x82, 0x00, 0x80, 0x00, 0x00};

u8 D_800C1AC0[12] = {0x80, 0x00, 0x82, 0x02, 0x83, 0x03, 0x82, 0x02, 0x80, 0x00, 0x00, 0x00};

u16 g_BossEnemyActions[4] = {0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF};

u16 D_800C1AD4[4] = {0x0600, 0xFFFF, 0xFFFF, 0xFFFF};

Callback g_BossModeHandlers[12] = {Boss_InitEnemyScript, Battle_EnemyDoNothing, Battle_EnemyRequestStance, Battle_EnemyRunIdle,       Battle_EnemyModeStartAction, Battle_EnemyRunStrike,
                                   Battle_EnemyRunHit,   Battle_EnemyRunCast,   Battle_EnemyRunAction,     Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,       func_801E5288};

Callback g_BossEnemyScriptModeHandlers[3] = {Boss_DoNothing, Boss_DoNothing_800C18E0, Boss_DoNothing_800C18E8};

Callback D_800C1B18[12] = {func_800C1934,      Battle_EnemyDoNothing, Battle_EnemyRequestStance, Battle_EnemyRunIdle,       Battle_EnemyModeStartAction, Battle_EnemyRunStrike,
                           Battle_EnemyRunHit, Battle_EnemyRunCast,   Battle_EnemyRunAction,     Battle_EnemyRunEscapeStep, Battle_EnemyDoNothing,       func_801E5288};

Callback D_800C1B48[3] = {Boss_DoNothing_800C19C4, Boss_DoNothing_800C19CC, Boss_DoNothing_800C19D4};
