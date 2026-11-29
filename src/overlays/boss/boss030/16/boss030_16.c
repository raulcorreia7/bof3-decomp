/* boss030: one source file; the bytes show no boundary inside this image. */
#include "boss030_16.h"

MATCH void func_800C1804(void) {
    SYS_DISPATCH_TASK(D_800C1ADC, 1, g_Self);
}

MATCH void func_800C1848(void) {
    Boss_StartEnemyScript(D_800C1AB4, func_800C18A0, D_800C1ACC);
}

MATCH void func_800C18A0(s32 mode) {
    D_800C1B0C[(u8)mode]();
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

MATCH void func_800C18F0(void) {
    SYS_DISPATCH_TASK(D_800C1B18, 1, g_Self);
}

MATCH void func_800C1934(void) {
    Boss_StartEnemyScript(D_800C1AC0, func_800C198C, D_800C1AD4);
}

MATCH void func_800C198C(s32 mode) {
    D_800C1B48[(u8)mode]();
}

MATCH void func_800C19C4(void) {
}

/* func_800C19CC */
MATCH void Boss_DoNothing_800C19CC(void) {
}

/* func_800C19D4 */
MATCH void Boss_DoNothing_800C19D4(void) {
}

#include "overlays/boss/shared/Boss_InstallBattleHooks.h"

MATCH u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

MATCH void Boss_ChooseBattleEnding(void) {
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

#include "overlays/boss/shared/Boss_EndBattle2.h"
