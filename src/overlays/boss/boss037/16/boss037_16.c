/* boss037: one source file; the bytes show no boundary inside this image. */
#include "boss037_16.h"

static void func_800C18AC(s32 mode);
static u8   Boss_RunBattleEvent(u32 mode);
static void Boss_ChooseBattleEnding(void);
static void Boss_EndBattle(void);

#include "overlays/boss/shared/Boss_RunMode.h"

#include "overlays/boss/shared/Boss_InitEnemy.h"

MATCH static void func_800C18AC(s32 mode) {
    D_800C19D4[(u8)mode]();
}

MATCH static void Boss_DoNothing(void) {
}

MATCH static void Boss_DoNothing_800C18EC(void) {
}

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
