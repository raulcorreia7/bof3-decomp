/* boss029: one source file; the bytes show no boundary inside this image. */
#include "boss029_16.h"

MATCH void func_800C1804(void) {
    SYS_DISPATCH_TASK(D_800C19BC, 1, g_Self);
}

MATCH void func_800C1848(void) {
    Boss_StartEnemyScript(D_800C19A8, func_800C18A0, D_800C19B4);
}

MATCH void func_800C18A0(s32 mode) {
    D_800C19EC[(u8)mode]();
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

#include "overlays/boss/shared/Boss_InstallBattleHooks.h"

MATCH u8 Boss_RunBattleEvent(u32 mode) {
    return 0;
}

MATCH void Boss_ChooseBattleEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScenarioState.step = 0x1C;
        Battle_EndVictory();
        g_SndBGMId = 0x62;
    } else {
        Battle_EndDefeat();
    }
}

MATCH void Boss_EndBattle(void) {
    func_800AC934(0);
}
