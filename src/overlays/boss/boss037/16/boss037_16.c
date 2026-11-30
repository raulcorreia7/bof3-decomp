/* boss037: one source file; the bytes show no boundary inside this image. */
#include "boss037_16.h"

/* func_800C1804 */
MATCH void Boss_RunMode(void) {
    SYS_DISPATCH_TASK(g_BossModeRoutines, 1, g_Self);
}

#include "overlays/boss/shared/Boss_InitEnemy.h"

/* func_800C18AC */
MATCH void func_800C18AC(s32 mode) {
    D_800C19D4[(u8)mode]();
}

/* func_800C18E4 */
MATCH void Boss_DoNothing(void) {
}

/* func_800C18EC */
MATCH void Boss_DoNothing_800C18EC(void) {
}

/* func_800C18F4 */
MATCH void Boss_DoNothing_800C18F4(void) {
}

#include "overlays/boss/shared/Boss_InstallBattleHooks.h"

MATCH u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

MATCH void Boss_ChooseBattleEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScenarioState.step = 28;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

MATCH void Boss_EndBattle(void) {
}
