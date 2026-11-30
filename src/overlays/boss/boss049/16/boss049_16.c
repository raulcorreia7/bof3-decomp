/* boss049: one source file; the bytes show no boundary inside this image. */
#include "boss049_16.h"

static void func_800C18AC(s32 mode);
static void func_800C19A4(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);
static u8   Boss_RunBattleEventSet2(u32 mode);
static void Boss_ChooseBattleEndingSet2(void);
static void Boss_EndBattleSet2(void);

/* func_800C1804 */
MATCH static void Boss_RunMode(void) {
    SYS_DISPATCH_TASK(g_BossModeHandlers, 1, g_Self);
}

#include "overlays/boss/shared/Boss_InitEnemy2.h"

/* func_800C18AC */
MATCH static void func_800C18AC(s32 mode) {
    D_800C1B60[(u8)mode]();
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

/* func_800C18FC */
MATCH void func_800C18FC(void) {
    SYS_DISPATCH_TASK(D_800C1B6C, 1, g_Self);
}

#include "overlays/boss/shared/Boss_InitEnemy3.h"

/* func_800C19A4 */
MATCH static void func_800C19A4(s32 mode) {
    D_800C1B9C[(u8)mode]();
}

/* Boss_DoNothing_800C19DC */
/* func_800C19DC */
MATCH static void Boss_DoNothing_800C19DC(void) {
}

/* func_800C19E4 */
MATCH static void Boss_DoNothing_800C19E4(void) {
}

/* func_800C19EC */
MATCH static void Boss_DoNothing_800C19EC(void) {
}

#include "overlays/boss/shared/Boss_InstallBattleHooks.h"

MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

#include "overlays/boss/shared/Boss_ChooseBattleEnding.h"

MATCH static void Boss_EndBattle(void) {
}

#include "overlays/boss/shared/Boss_InstallBattleHooksSet2.h"

MATCH static u8 Boss_RunBattleEventSet2(u32 mode) {
    return 0;
}

MATCH static void Boss_ChooseBattleEndingSet2(void) {
    if BATTLE_IS_VICTORY () {
        g_ScenarioState.step = 10;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

MATCH static void Boss_EndBattleSet2(void) {
}
