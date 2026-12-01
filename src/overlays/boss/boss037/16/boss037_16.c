/* boss037: one source file; the bytes show no boundary inside this image. */
#include "boss037_16.h"

static void func_800C18AC(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

/* func_800C1804 */
MATCH static void Boss_RunMode(void) {
    SYS_DISPATCH_TASK(g_BossModeHandlers, 1, g_Self);
}

#include "overlays/boss/shared/Boss_InitEnemy.h"

/* func_800C18AC */
MATCH static void func_800C18AC(s32 mode) {
    D_800C19D4[(u8)mode]();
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

#include "overlays/boss/shared/Boss_InstallBattleHooks.h"

MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

MATCH static void Boss_ChooseBattleEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScenarioState.step = 28;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

MATCH static void Boss_EndBattle(void) {
}

Callback D_800C19D4[3] = {Boss_DoNothing, Boss_DoNothing_800C18EC, Boss_DoNothing_800C18F4};
