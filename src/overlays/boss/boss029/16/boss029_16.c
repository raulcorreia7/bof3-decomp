/* boss029: one source file; the bytes show no boundary inside this image. */
#include "boss029_16.h"

static void Boss_EnemyScriptMode(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

#include "overlays/boss/shared/Boss_RunMode.h"

#include "overlays/boss/shared/Boss_InitEnemyScript.h"

#include "overlays/boss/shared/Boss_EnemyScriptMode.h"

MATCH static void Boss_DoNothing(void) {
}

MATCH static void Boss_DoNothing_800C18E0(void) {
}

MATCH static void Boss_DoNothing_800C18E8(void) {
}

#include "overlays/boss/shared/Boss_InstallBattleHooks.h"

MATCH static u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

MATCH static void Boss_ChooseBattleEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScenarioState.step = 0x1C;
        Battle_EndVictory();
        g_SndBGMId = 0x62;
    } else {
        Battle_EndDefeat();
    }
}

MATCH static void Boss_EndBattle(void) {
    func_800AC934(0);
}

Callback g_BossEnemyScriptModeHandlers[3] = {Boss_DoNothing, Boss_DoNothing_800C18E0, Boss_DoNothing_800C18E8};
