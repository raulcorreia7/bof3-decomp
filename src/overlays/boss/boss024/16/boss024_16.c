/* boss024: one source file; the bytes show no boundary inside this image. */
#include "boss024_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static void func_800C1998(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);
static u8   Boss_RunBattleEventSet2(u32 mode);
static void Boss_ChooseBattleEndingSet2(void);
static void Boss_EndBattleSet2(void);

/* func_800C1804 */
MATCH static void Boss_RunMode(void) {
    SYS_DISPATCH_TASK(g_BossModeRoutines, 1, g_Self);
}

/* func_800C1848 */
MATCH static void Boss_InitEnemyScript(void) {
    Boss_StartEnemyScript(D_800C1B44, Boss_EnemyScriptMode, D_800C1B50);
}

/* func_800C18A0 */
MATCH static void Boss_EnemyScriptMode(s32 mode) {
    g_BossEnemyScriptModeRoutines[(u8)mode]();
}

/* func_800C18D8 */
MATCH static void Boss_DoNothing(void) {
}

/* func_800C18E0 */
MATCH static void Boss_DoNothing_800C18E0(void) {
}

/* func_800C18E8 */
MATCH static void Boss_DoNothing_800C18E8(void) {
}

/* func_800C18F0 */
MATCH void func_800C18F0(void) {
    SYS_DISPATCH_TASK(D_800C1B94, 1, g_Self);
}

#include "overlays/boss/shared/func_800C1934.h"

/* func_800C1998 */
MATCH static void func_800C1998(s32 mode) {
    D_800C1BC4[(u8)mode]();
}

/* func_800C19D0 */
MATCH static void Boss_DoNothing_800C19D0(void) {
}

/* func_800C19D8 */
MATCH static void Boss_DoNothing_800C19D8(void) {
}

/* func_800C19E0 */
MATCH static void Boss_DoNothing_800C19E0(void) {
}

#include "overlays/boss/shared/Boss_InstallBattleHooks.h"

MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

MATCH static void Boss_ChooseBattleEnding(void) {
    volatile u8* status;
    u8           bits;

    status = &g_Battle.outcome.result;
    bits   = *status;
    if (bits & BATTLE_RESULT_VICTORY) {
        g_ScriptVars[0] = 5;
        *status         = bits | BATTLE_RESULT_NO_BGM;
        g_SndBGMId      = 0x44;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

MATCH static void Boss_EndBattle(void) {
    func_800AC934(3);
}

#include "overlays/boss/shared/Boss_InstallBattleHooksSet2.h"

MATCH static u8 Boss_RunBattleEventSet2(u32 mode) {
    return 0;
}

#include "overlays/boss/shared/Boss_ChooseBattleEndingSet2.h"

MATCH static void Boss_EndBattleSet2(void) {
}
